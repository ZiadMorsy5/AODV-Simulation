#ifndef NODE_H
#define NODE_H

#include <iostream>
#include <string>
#include <vector>
#include <set>
#include <utility>
#include <algorithm>
#include "Packet.h"
#include "RoutingTable.h"

using namespace std;

class Network; // Forward Declaration

class Node {
public:
    string id;
    int seqNum;
    int rreqCounter;
    vector<string> neighbors;
    RoutingTable routingTable;
    set<pair<string, int>> seenRREQs;
    Network* network;

    // دوال الأساس (Team 1)
    Node(string nodeID = "");
    void setNetwork(Network* net);
    void addNeighbor(string neighborID);
    void removeNeighbor(string neighborID);
    bool isNeighbor(string nodeID);
    bool hasSeenRREQ(string originatorID, int requestID);
    void markRREQSeen(string originatorID, int requestID);
    void printNodeInfo();

    // دوال اكتشاف المسار (Team 2)
    void initiateRouteDiscovery(string destID, bool dFlag = false);
    void receiveRREQ(RREQPacket rreq, string senderID);

    // دوال الرد ونقل البيانات (Team 3)
    void sendRREP(RREQPacket rreq);
    void receiveRREP(RREPPacket rrep, string senderID);
    void sendData(string destID, string payload);
    void receiveData(DataPacket data);

    // دوال صيانة المسارات (Team 4)
    void handleLinkFailure(string brokenNeighborID);
    void receiveRERR(RERRPacket rerr, string senderID);
};

#endif