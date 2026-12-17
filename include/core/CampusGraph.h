#pragma once
#include "core/Location.h"
#include "dsa/SinglyLinkedList.h"
#include "dsa/LinkedQueue.h"
#include "dsa/LinkedStack.h"
#include "dsa/BinaryHeap.h"
#include "dsa/BinarySearchTree.h"
#include "dsa/HashTable.h"
#include "dsa/SortAlgorithms.h"
#include <vector>
#include <string>
#include <functional>

namespace campusroute {

class CampusGraph {
    struct IndexedEdge { int destinationIndex; double distance; };
    std::vector<Location> locations_;
    std::vector<dsa::SinglyLinkedList<IndexedEdge>> adjacency_;
    dsa::BinarySearchTree<int, Location> locationTree_;
    dsa::HashTable<std::string, int> nameIndex_;

    int indexOf(int id) const;
    RouteResult reconstruct(int startIndex,int endIndex,const std::vector<int>& parent,
                            int visited,const std::string& algorithm,const std::string& note) const;
    bool dfsVisit(int current,int target,std::vector<bool>& visited,std::vector<int>& parent,int& count) const;

public:
    bool addLocation(const Location& location);
    bool addPath(int fromId,int toId,double distanceMeters,bool bidirectional=true);
    bool removePath(int fromId,int toId);
    bool removeLocation(int id);
    const Location* findLocation(int id) const;
    const Location* findLocationByName(const std::string& name) const;
    std::vector<Location> locations() const { return locations_; }
    std::vector<Location> locationsSortedByName() const;
    std::size_t edgeCount() const;
    std::size_t locationCount() const noexcept { return locations_.size(); }
    bool hasLocation(int id) const { return indexOf(id)>=0; }
    RouteResult breadthFirstSearch(int startId,int endId) const;
    RouteResult depthFirstSearch(int startId,int endId) const;
    RouteResult dijkstra(int startId,int endId) const;
    void forEachPath(const std::function<void(const Location&,const Location&,double)>& fn) const;
};

} // namespace campusroute
