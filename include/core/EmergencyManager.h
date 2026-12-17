#pragma once
#include "dsa/BinaryHeap.h"
#include <string>
#include <vector>

namespace campusroute {

struct EmergencyRequest {
    int id{};
    int locationId{};
    int severity{}; // 1=low, 5=critical
    std::string description;
};

struct EmergencyPriority {
    bool operator()(const EmergencyRequest& a,const EmergencyRequest& b) const {
        if(a.severity!=b.severity)return a.severity<b.severity; // lower priority first
        return a.id>b.id; // earlier request first when severity is equal
    }
};

class EmergencyManager {
    dsa::BinaryHeap<EmergencyRequest,EmergencyPriority> heap_;
    int nextId_{1};
public:
    int addRequest(int locationId,int severity,const std::string& description);
    bool dispatchNext(EmergencyRequest& request);
    std::vector<EmergencyRequest> pending() const;
    std::size_t pendingCount() const noexcept{return heap_.size();}
};

} // namespace campusroute
