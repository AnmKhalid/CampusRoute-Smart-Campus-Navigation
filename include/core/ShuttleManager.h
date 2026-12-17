#pragma once
#include "dsa/CircularLinkedList.h"
#include <vector>

namespace campusroute {
class ShuttleManager {
    dsa::CircularLinkedList<int> stops_;
public:
    void setStops(const std::vector<int>& stopIds){for(int id:stopIds)stops_.append(id);}
    bool nextStop(int& id){return stops_.next(id);}
    std::vector<int> route()const{return stops_.values();}
    std::size_t size()const noexcept{return stops_.size();}
};
} // namespace campusroute
