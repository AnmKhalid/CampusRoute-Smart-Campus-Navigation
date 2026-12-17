#include "core/CampusGraph.h"
#include <algorithm>
#include <limits>
#include <cctype>
#include <functional>
#include <cmath>
#include <new>

namespace campusroute {
namespace {
std::string normalized(std::string value){
    std::transform(value.begin(),value.end(),value.begin(),[](unsigned char c){return static_cast<char>(std::tolower(c));});
    return value;
}
}

int CampusGraph::indexOf(int id) const {
    for(std::size_t i=0;i<locations_.size();++i) if(locations_[i].id==id) return static_cast<int>(i);
    return -1;
}

bool CampusGraph::addLocation(const Location& location) {
    if(location.id<=0 || location.name.empty() || location.category.empty() || indexOf(location.id)>=0) return false;
    if(findLocationByName(location.name)) return false;
    locations_.push_back(location);
    adjacency_.emplace_back();
    locationTree_.insert(location.id,location);
    nameIndex_.insertOrAssign(normalized(location.name),location.id);
    return true;
}

bool CampusGraph::addPath(int fromId,int toId,double distanceMeters,bool bidirectional) {
    const int from=indexOf(fromId), to=indexOf(toId);
    if(from<0||to<0||from==to||distanceMeters<=0.0) return false;
    bool exists=false;
    adjacency_[static_cast<std::size_t>(from)].for_each([&](const IndexedEdge& e){if(e.destinationIndex==to)exists=true;});
    if(exists) return false;
    adjacency_[static_cast<std::size_t>(from)].push_back({to,distanceMeters});
    if(bidirectional) adjacency_[static_cast<std::size_t>(to)].push_back({from,distanceMeters});
    return true;
}

bool CampusGraph::removePath(int fromId,int toId) {
    const int from=indexOf(fromId),to=indexOf(toId); if(from<0||to<0)return false;
    auto removeByIndex=[](const IndexedEdge& e,int target){return e.destinationIndex==target;};
    const bool a=adjacency_[static_cast<std::size_t>(from)].remove_first_if(removeByIndex,to);
    const bool b=adjacency_[static_cast<std::size_t>(to)].remove_first_if(removeByIndex,from);
    return a||b;
}

bool CampusGraph::removeLocation(int id) {
    const int index=indexOf(id); if(index<0)return false;
    // Remove every edge that points at the deleted vertex.
    for(auto& list:adjacency_){
        while(list.remove_first_if([](const IndexedEdge& e,int target){return e.destinationIndex==target;},index)){}
    }
    // Rebuild adjacency indices after compacting the location vector.
    std::vector<std::vector<IndexedEdge>> old(adjacency_.size());
    for(std::size_t i=0;i<adjacency_.size();++i) adjacency_[i].for_each([&](const IndexedEdge& e){old[i].push_back(e);});
    std::vector<Location> newLocations; newLocations.reserve(locations_.size()-1);
    for(std::size_t i=0;i<locations_.size();++i) if(static_cast<int>(i)!=index)newLocations.push_back(locations_[i]);
    std::vector<dsa::SinglyLinkedList<IndexedEdge>> newAdj; newAdj.reserve(newLocations.size());
    for(std::size_t i=0;i<newLocations.size();++i)newAdj.emplace_back();
    for(std::size_t oldFrom=0;oldFrom<old.size();++oldFrom){
        if(static_cast<int>(oldFrom)==index)continue;
        const int newFrom=static_cast<int>(oldFrom)-(static_cast<int>(oldFrom)>index?1:0);
        for(const auto& e:old[oldFrom]) if(e.destinationIndex!=index){
            const int newTo=e.destinationIndex-(e.destinationIndex>index?1:0);
            newAdj[static_cast<std::size_t>(newFrom)].push_back({newTo,e.distance});
        }
    }
    locations_=std::move(newLocations); adjacency_=std::move(newAdj);
    // Rebuild the searchable indexes after compacting the vertex arrays.
    locationTree_.clear();
    nameIndex_.clear();
    for(const auto& loc:locations_){locationTree_.insert(loc.id,loc);nameIndex_.insertOrAssign(normalized(loc.name),loc.id);}
    return true;
}

const Location* CampusGraph::findLocation(int id) const { return locationTree_.find(id); }
const Location* CampusGraph::findLocationByName(const std::string& name) const {
    const int* id=nameIndex_.find(normalized(name)); return id?findLocation(*id):nullptr;
}

std::vector<Location> CampusGraph::locationsSortedByName() const {
    auto result=locations_;
    dsa::mergeSort(result,[](const Location& a,const Location& b){return normalized(a.name)<normalized(b.name);});
    return result;
}

std::size_t CampusGraph::edgeCount() const {
    std::size_t directed=0; for(const auto& list:adjacency_)directed+=list.size(); return directed/2;
}

RouteResult CampusGraph::reconstruct(int startIndex,int endIndex,const std::vector<int>& parent,
                                      int visited,const std::string& algorithm,const std::string& note) const {
    RouteResult result; result.algorithm=algorithm;result.visitedCount=visited;result.explanation=note;
    if(startIndex<0||endIndex<0||static_cast<std::size_t>(endIndex)>=parent.size())return result;
    if(startIndex!=endIndex&&parent[static_cast<std::size_t>(endIndex)]==-1)return result;
    std::vector<int> reversed; int cursor=endIndex;
    while(cursor!=-1){reversed.push_back(locations_[static_cast<std::size_t>(cursor)].id);if(cursor==startIndex)break;cursor=parent[static_cast<std::size_t>(cursor)];}
    if(reversed.empty()||reversed.back()!=locations_[static_cast<std::size_t>(startIndex)].id)return result;
    std::reverse(reversed.begin(),reversed.end());result.locationIds=std::move(reversed);result.found=true;
    for(std::size_t i=1;i<result.locationIds.size();++i){
        const int a=indexOf(result.locationIds[i-1]),b=indexOf(result.locationIds[i]);
        adjacency_[static_cast<std::size_t>(a)].for_each([&](const IndexedEdge& e){if(e.destinationIndex==b)result.distanceMeters+=e.distance;});
    }
    return result;
}

RouteResult CampusGraph::breadthFirstSearch(int startId,int endId) const {
    const int start=indexOf(startId),target=indexOf(endId); RouteResult fail;fail.algorithm="BFS";
    if(start<0||target<0){fail.explanation="Start or destination location does not exist.";return fail;}
    std::vector<bool> visited(locations_.size(),false);std::vector<int> parent(locations_.size(),-1);
    dsa::LinkedQueue<int> queue;queue.enqueue(start);visited[static_cast<std::size_t>(start)]=true;int count=0;
    while(!queue.empty()){
        int current=-1;queue.dequeue(current);++count;if(current==target)break;
        adjacency_[static_cast<std::size_t>(current)].for_each([&](const IndexedEdge& e){
            if(!visited[static_cast<std::size_t>(e.destinationIndex)]){visited[static_cast<std::size_t>(e.destinationIndex)]=true;parent[static_cast<std::size_t>(e.destinationIndex)]=current;queue.enqueue(e.destinationIndex);}
        });
    }
    return reconstruct(start,target,parent,count,"BFS","Finds a route with the fewest edges (not necessarily the shortest distance). Uses a custom linked queue.");
}

bool CampusGraph::dfsVisit(int current,int target,std::vector<bool>& visited,std::vector<int>& parent,int& count) const {
    visited[static_cast<std::size_t>(current)]=true;++count;if(current==target)return true;
    bool found=false;
    adjacency_[static_cast<std::size_t>(current)].for_each([&](const IndexedEdge& e){
        if(!found&&!visited[static_cast<std::size_t>(e.destinationIndex)]){parent[static_cast<std::size_t>(e.destinationIndex)]=current;found=dfsVisit(e.destinationIndex,target,visited,parent,count);}
    });
    return found;
}

RouteResult CampusGraph::depthFirstSearch(int startId,int endId) const {
    const int start=indexOf(startId),target=indexOf(endId);RouteResult fail;fail.algorithm="DFS";
    if(start<0||target<0){fail.explanation="Start or destination location does not exist.";return fail;}
    std::vector<bool> visited(locations_.size(),false);std::vector<int> parent(locations_.size(),-1);int count=0;
    dfsVisit(start,target,visited,parent,count);
    return reconstruct(start,target,parent,count,"DFS","Explores deeply and backtracks using recursion. The returned path is not guaranteed to be shortest.");
}

RouteResult CampusGraph::dijkstra(int startId,int endId) const {
    const int start=indexOf(startId),target=indexOf(endId);RouteResult fail;fail.algorithm="Dijkstra";
    if(start<0||target<0){fail.explanation="Start or destination location does not exist.";return fail;}
    const double INF=std::numeric_limits<double>::infinity();
    std::vector<double> dist(locations_.size(),INF);std::vector<int> parent(locations_.size(),-1);std::vector<bool> settled(locations_.size(),false);
    dsa::MinHeapIntDouble heap;dist[static_cast<std::size_t>(start)]=0.0;heap.push({0.0,start});int count=0;
    while(!heap.empty()){
        std::pair<double,int> item;heap.pop(item);const double d=item.first;const int u=item.second;
        if(settled[static_cast<std::size_t>(u)]) continue;
        settled[static_cast<std::size_t>(u)]=true;
        ++count;
        if(u==target)break;
        adjacency_[static_cast<std::size_t>(u)].for_each([&](const IndexedEdge& e){
            const double candidate=d+e.distance;
            if(candidate<dist[static_cast<std::size_t>(e.destinationIndex)]){dist[static_cast<std::size_t>(e.destinationIndex)]=candidate;parent[static_cast<std::size_t>(e.destinationIndex)]=u;heap.push({candidate,e.destinationIndex});}
        });
    }
    if(!std::isfinite(dist[static_cast<std::size_t>(target)])){fail.explanation="No connected route exists between these locations.";return fail;}
    auto result=reconstruct(start,target,parent,count,"Dijkstra","Finds the minimum total distance using a custom binary min-heap.");
    result.distanceMeters=dist[static_cast<std::size_t>(target)];return result;
}

void CampusGraph::forEachPath(const std::function<void(const Location&,const Location&,double)>& fn) const {
    for(std::size_t from=0;from<adjacency_.size();++from){
        adjacency_[from].for_each([&](const IndexedEdge& e){
            if(static_cast<int>(from)<e.destinationIndex)fn(locations_[from],locations_[static_cast<std::size_t>(e.destinationIndex)],e.distance);
        });
    }
}

} // namespace campusroute
