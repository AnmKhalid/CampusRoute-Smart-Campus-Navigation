#include "core/CampusRepository.h"
#include <fstream>
#include <sstream>
#include <filesystem>
#include <iomanip>

namespace campusroute {
namespace {
bool splitLocation(const std::string& line,Location& loc){
    std::stringstream ss(line);std::string id,x,y;
    if(!std::getline(ss,id,'|')||!std::getline(ss,loc.name,'|')||!std::getline(ss,loc.category,'|')||!std::getline(ss,x,'|')||!std::getline(ss,y,'|'))return false;
    try{loc.id=std::stoi(id);loc.x=std::stod(x);loc.y=std::stod(y);}catch(...){return false;}
    return true;
}
}

bool CampusRepository::load(const std::string& directory,CampusGraph& graph,std::string& error){
    namespace fs=std::filesystem;const fs::path base(directory);
    std::ifstream locations(base/"locations.txt");if(!locations){error="Could not open locations.txt in: "+directory;return false;}
    std::string line;int lineNo=0;
    while(std::getline(locations,line)){++lineNo;if(line.empty()||line[0]=='#')continue;Location loc;if(!splitLocation(line,loc)){error="Invalid location record at line "+std::to_string(lineNo);return false;}if(!graph.addLocation(loc)){error="Duplicate or invalid location at line "+std::to_string(lineNo);return false;}}
    std::ifstream paths(base/"paths.txt");if(!paths){error="Could not open paths.txt in: "+directory;return false;}
    lineNo=0;
    while(std::getline(paths,line)){++lineNo;if(line.empty()||line[0]=='#')continue;std::stringstream ss(line);std::string a,b,d;if(!std::getline(ss,a,'|')||!std::getline(ss,b,'|')||!std::getline(ss,d,'|')){error="Invalid path record at line "+std::to_string(lineNo);return false;}try{if(!graph.addPath(std::stoi(a),std::stoi(b),std::stod(d),true)){error="Invalid or duplicate path at line "+std::to_string(lineNo);return false;}}catch(...){error="Invalid path values at line "+std::to_string(lineNo);return false;}}
    return true;
}

bool CampusRepository::save(const std::string& directory,const CampusGraph& graph,std::string& error){
    namespace fs=std::filesystem;std::error_code ec;fs::create_directories(directory,ec);if(ec){error="Cannot create data directory: "+ec.message();return false;}
    std::ofstream locations(fs::path(directory)/"locations.txt");if(!locations){error="Cannot write locations.txt";return false;}
    locations<<"# id|name|category|x|y\n"<<std::fixed<<std::setprecision(1);
    for(const auto& l:graph.locations())locations<<l.id<<'|'<<l.name<<'|'<<l.category<<'|'<<l.x<<'|'<<l.y<<'\n';
    std::ofstream paths(fs::path(directory)/"paths.txt");if(!paths){error="Cannot write paths.txt";return false;}
    paths<<"# from_id|to_id|distance_meters (all paths are bidirectional)\n"<<std::fixed<<std::setprecision(1);
    graph.forEachPath([&](const Location& a,const Location& b,double d){paths<<a.id<<'|'<<b.id<<'|'<<d<<'\n';});
    return true;
}

} // namespace campusroute
