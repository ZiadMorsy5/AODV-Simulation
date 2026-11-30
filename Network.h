#ifndef NETWORK_H
#define NETWORK_H

#include <iostream>
#include <string>
#include <map>
#include <queue>
#include "Packet.h"
#include "Node.h"

using namespace std;

class Network {
public:
    map<string, Node*> nodes;
    queue<QueuedMessage> messageQueue;

    ~Network();
    void clearNetwork();
    void addNode(string id);
    Node* getNode(string id);
    void addLink(string id1, string id2);
    void removeLink(string id1, string id2);
    void breakLinkAndNotify(string id1, string id2);

    void enqueueBroadcast(string fromID, RREQPacket rreq);
    void enqueueUnicast(string fromID, string toID, RREPPacket rrep);
    void enqueueUnicast(string fromID, string toID, DataPacket data);
    void enqueueUnicast(string fromID, string toID, RERRPacket rerr);

    void runSimulation();
    void printAllRoutingTables();
};

#endif