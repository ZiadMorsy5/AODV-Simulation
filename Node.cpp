#include "Node.h"

Node::Node(string nodeID) {
    id = nodeID;
    seqNum = 0;
    rreqCounter = 0;
    network = nullptr;
}

void Node::setNetwork(Network* net) {
    network = net;
}

void Node::addNeighbor(string neighborID) {
    if (neighborID == id) return;
    if (!isNeighbor(neighborID)) {
        neighbors.push_back(neighborID);
    }
}

void Node::removeNeighbor(string neighborID) {
    neighbors.erase(remove(neighbors.begin(), neighbors.end(), neighborID), neighbors.end());
}

bool Node::isNeighbor(string nodeID) {
    for (const string& n : neighbors) {
        if (n == nodeID) return true;
    }
    return false;
}

bool Node::hasSeenRREQ(string originatorID, int requestID) {
    return seenRREQs.find({originatorID, requestID}) != seenRREQs.end();
}

void Node::markRREQSeen(string originatorID, int requestID) {
    seenRREQs.insert({originatorID, requestID});
}

void Node::printNodeInfo() {
    cout << "\n========================================\n";
    cout << "Node ID: " << id << " | Own SeqNum: " << seqNum << "\n";
    cout << "Direct Neighbors: ";
    if (neighbors.empty()) {
        cout << "None";
    } else {
        for (size_t i = 0; i < neighbors.size(); ++i) {
            cout << neighbors[i] << (i + 1 < neighbors.size() ? ", " : "");
        }
    }
    cout << "\n";
    routingTable.printTable(id);
}