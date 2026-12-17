#pragma once

#include <string>
#include <vector>

namespace campusroute {

struct Location {
    int id{};
    std::string name;
    std::string category;
    double x{}; // Schematic map coordinate, not a geographic coordinate.
    double y{};
};

struct Edge {
    int destinationId{};
    double distanceMeters{};
};

struct RouteResult {
    bool found{false};
    std::string algorithm;
    std::vector<int> locationIds;
    double distanceMeters{0.0};
    int visitedCount{0};
    std::string explanation;
};

} // namespace campusroute
