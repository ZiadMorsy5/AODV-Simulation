#include "Network.h"

Network::~Network() {
    clearNetwork();
}

void Network::clearNetwork() {
    for (auto& pair : nodes) {
        delete pair.second;
    }
    nodes.clear();
    while (!messageQueue.empty()) {
        messageQueue.pop();
    }
}

void Network::addNode(string id) {
    if (nodes.find(id) == nodes.end()) {
        Node* newNode = new Node(id);
        newNode->setNetwork(this);
        nodes[id] = newNode;
    }
}

Node* Network::getNode(string id) {
    if (nodes.find(id) != nodes.end()) {
        return nodes[id];
    }
    return nullptr;
}

void Network::addLink(string id1, string id2) {
    Node* n1 = getNode(id1);
    Node* n2 = getNode(id2);
    if (n1 != nullptr && n2 != nullptr) {
        n1->addNeighbor(id2);
        n2->addNeighbor(id1);
    }
}

void Network::removeLink(string id1, string id2) {
    Node* n1 = getNode(id1);
    Node* n2 = getNode(id2);
    if (n1 != nullptr && n2 != nullptr) {
        n1->removeNeighbor(id2);
        n2->removeNeighbor(id1);
        cout << "[NETWORK] Link between " << id1 << " and " << id2 << " disconnected.\n";
    }
}

void Network::breakLinkAndNotify(string id1, string id2) {
    removeLink(id1, id2);
    Node* n1 = getNode(id1);
    Node* n2 = getNode(id2);
    if (n1 != nullptr) n1->handleLinkFailure(id2);
    if (n2 != nullptr) n2->handleLinkFailure(id1);
}

void Network::enqueueBroadcast(string fromID, RREQPacket rreq) {
    Node* sender = getNode(fromID);
    if (sender == nullptr) return;

    for (const string& neighborID : sender->neighbors) {
        QueuedMessage msg;
        msg.fromNodeID = fromID;
        msg.toNodeID = neighborID;
        msg.packetType = "RREQ";
        msg.rreq = rreq;
        messageQueue.push(msg);
    }
}

void Network::enqueueUnicast(string fromID, string toID, RREPPacket rrep) {
    Node* sender = getNode(fromID);
    if (sender == nullptr) return;

    if (sender->isNeighbor(toID)) {
        QueuedMessage msg;
        msg.fromNodeID = fromID;
        msg.toNodeID = toID;
        msg.packetType = "RREP";
        msg.rrep = rrep;
        messageQueue.push(msg);
    } else {
        cout << "[NETWORK ERROR] Node " << fromID << " cannot send RREP to " << toID << " (Link Broken)!\n";
        sender->handleLinkFailure(toID);
    }
}

void Network::enqueueUnicast(string fromID, string toID, DataPacket data) {
    Node* sender = getNode(fromID);
    if (sender == nullptr) return;

    if (sender->isNeighbor(toID)) {
        QueuedMessage msg;
        msg.fromNodeID = fromID;
        msg.toNodeID = toID;
        msg.packetType = "DATA";
        msg.data = data;
        messageQueue.push(msg);
    } else {
        cout << "[NETWORK ERROR] Node " << fromID << " failed to forward DATA to " << toID << " (Link Broken)!\n";
        sender->handleLinkFailure(toID);
    }
}

void Network::enqueueUnicast(string fromID, string toID, RERRPacket rerr) {
    Node* sender = getNode(fromID);
    if (sender == nullptr) return;

    if (sender->isNeighbor(toID)) {
        QueuedMessage msg;
        msg.fromNodeID = fromID;
        msg.toNodeID = toID;
        msg.packetType = "RERR";
        msg.rerr = rerr;
        messageQueue.push(msg);
    }
}

void Network::runSimulation() {
    cout << "\n--- Running Simulation Step-by-Step ---\n";
    int step = 1;
    while (!messageQueue.empty()) {
        QueuedMessage msg = messageQueue.front();
        messageQueue.pop();

        Node* receiver = getNode(msg.toNodeID);
        if (receiver == nullptr) continue;

        cout << "\n[Step " << step++ << "] " << msg.fromNodeID << " ---> " << msg.toNodeID
             << " (" << msg.packetType << ")\n";

        if (msg.packetType == "RREQ") {
            receiver->receiveRREQ(msg.rreq, msg.fromNodeID);
        } else if (msg.packetType == "RREP") {
            receiver->receiveRREP(msg.rrep, msg.fromNodeID);
        } else if (msg.packetType == "DATA") {
            receiver->receiveData(msg.data);
        } else if (msg.packetType == "RERR") {
            receiver->receiveRERR(msg.rerr, msg.fromNodeID);
        }
    }
    cout << "--- Simulation Queue Empty ---\n";
}

void Network::printAllRoutingTables() {
    for (auto& pair : nodes) {
        pair.second->printNodeInfo();
    }
}