#pragma once
#include "core/CampusGraph.h"
#include <string>

namespace campusroute {

class CampusRepository {
public:
    static bool load(const std::string& directory,CampusGraph& graph,std::string& error);
    static bool save(const std::string& directory,const CampusGraph& graph,std::string& error);
};

} // namespace campusroute
