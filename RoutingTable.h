#ifndef ROUTING_TABLE_H
#define ROUTING_TABLE_H

#include <iostream>
#include <string>
#include <map>
#include <iomanip>

using namespace std;

// صف واحد في جدول التوجيه (يمثل وجهة مستقلة)
struct RouteEntry {
    string destinationID = "";
    string nextHopID = "";
    int hopCount = 0;
    int destSeqNum = 0;
    bool isValid = false;
    int lifetime = 3000;
};

class RoutingTable {
public:
    map<string, RouteEntry> entries;

    void addOrUpdateRoute(RouteEntry newEntry);
    bool hasValidRoute(string destID);
    bool hasRoute(string destID);
    RouteEntry getRoute(string destID);
    void invalidateRoute(string destID);
    void invalidateRoutesUsingNextHop(string brokenNeighborID);
    void printTable(string ownerNodeID);
};

#endif