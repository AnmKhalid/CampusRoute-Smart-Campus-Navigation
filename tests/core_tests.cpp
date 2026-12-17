#include "core/CampusGraph.h"
#include "core/CampusRepository.h"
#include "core/EmergencyManager.h"
#include "core/ShuttleManager.h"
#include "dsa/DoublyLinkedList.h"
#include "dsa/LinkedStack.h"
#include "dsa/SortAlgorithms.h"
#include "dsa/BinarySearchTree.h"
#include "dsa/HashTable.h"
#include <cassert>
#include <iostream>
#include <vector>
#include <filesystem>
#include <string>

using namespace campusroute;
int main(){
    CampusGraph g;
    assert(g.addLocation({1,"Gate","Entrance",0,0}));
    assert(g.addLocation({2,"Library","Library",1,0}));
    assert(g.addLocation({3,"CS Block","Academic",2,0}));
    assert(g.addLocation({4,"Cafeteria","Facility",1,1}));
    assert(!g.addLocation({1,"Duplicate","Academic",0,0}));
    assert(g.addPath(1,2,100));assert(g.addPath(2,3,100));assert(g.addPath(1,4,80));assert(g.addPath(4,3,80));
    auto bfs=g.breadthFirstSearch(1,3);assert(bfs.found);assert(bfs.locationIds.size()==3);
    auto dfs=g.depthFirstSearch(1,3);assert(dfs.found);
    auto dij=g.dijkstra(1,3);assert(dij.found);assert(dij.distanceMeters==160.0);
    assert(g.findLocationByName("library")!=nullptr);
    auto sorted=g.locationsSortedByName();assert(sorted.front().name=="Cafeteria");
    EmergencyManager em;em.addRequest(1,2,"low");em.addRequest(2,5,"critical");EmergencyRequest r;assert(em.dispatchNext(r));assert(r.severity==5);
    ShuttleManager sm;sm.setStops({1,2,3});int id=0;assert(sm.nextStop(id)&&id==1);assert(sm.nextStop(id)&&id==2);assert(sm.nextStop(id)&&id==3);assert(sm.nextStop(id)&&id==1);
    dsa::DoublyLinkedList<int> dl;dl.push_back(4);dl.push_back(5);int last=0;assert(dl.pop_back(last)&&last==5);
    dsa::LinkedStack<int> st;st.push(8);int v=0;assert(st.pop(v)&&v==8);
    dsa::BinarySearchTree<int,std::string> bst;bst.insert(2,"two");bst.insert(1,"one");assert(bst.find(1)&&*bst.find(1)=="one");assert(bst.erase(2));
    dsa::HashTable<std::string,int> ht;ht.insertOrAssign("Gate",1);assert(ht.find("Gate")&&*ht.find("Gate")==1);
    std::vector<int> values{8,3,6,1};dsa::mergeSort(values);assert((values==std::vector<int>{1,3,6,8}));
    CampusGraph deletionGraph;
    assert(deletionGraph.addLocation({10,"A","Test",0,0}));
    assert(deletionGraph.addLocation({20,"B","Test",1,0}));
    assert(deletionGraph.addLocation({30,"C","Test",2,0}));
    assert(deletionGraph.addPath(10,20,10));
    assert(deletionGraph.addPath(20,30,10));
    assert(deletionGraph.removeLocation(20));
    assert(deletionGraph.locationCount()==2);
    assert(deletionGraph.edgeCount()==0);
    assert(deletionGraph.findLocation(20)==nullptr);
    assert(deletionGraph.findLocationByName("B")==nullptr);
#ifdef CAMPUSROUTE_DATA_DIR
    CampusGraph sample;
    std::string loadError;
    assert(CampusRepository::load(CAMPUSROUTE_DATA_DIR,sample,loadError));
    assert(sample.locationCount()==10);
    assert(sample.edgeCount()==14);
    auto campusRoute=sample.dijkstra(1,5);
    assert(campusRoute.found && campusRoute.distanceMeters>0.0);
    const auto tempDir=std::filesystem::temp_directory_path()/"campusroute_core_test_data";
    std::string saveError;
    assert(CampusRepository::save(tempDir.string(),sample,saveError));
    CampusGraph reloaded;
    assert(CampusRepository::load(tempDir.string(),reloaded,loadError));
    assert(reloaded.locationCount()==sample.locationCount());
    assert(reloaded.edgeCount()==sample.edgeCount());
    std::filesystem::remove_all(tempDir);
#endif
    std::cout<<"All CampusRoute core tests passed.\n";
}
