#include "core/EmergencyManager.h"
#include <algorithm>

namespace campusroute {
int EmergencyManager::addRequest(int locationId,int severity,const std::string& description){
    EmergencyRequest r{nextId_++,locationId,std::max(1,std::min(5,severity)),description};heap_.push(r);return r.id;
}
bool EmergencyManager::dispatchNext(EmergencyRequest& request){return heap_.pop(request);}
std::vector<EmergencyRequest> EmergencyManager::pending() const{
    auto result=heap_.raw();std::sort(result.begin(),result.end(),[](const EmergencyRequest& a,const EmergencyRequest& b){if(a.severity!=b.severity)return a.severity>b.severity;return a.id<b.id;});return result;
}
} // namespace campusroute
