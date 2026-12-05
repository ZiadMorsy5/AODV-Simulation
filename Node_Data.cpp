#include "Node.h"
#include "Network.h"

void Node::sendData(string destID, string payload) {
    if (this->id == destID) {
        cout << "[Node " << this->id << "] Message to self: \"" << payload << "\"\n";
        return;
    }

    if (routingTable.hasValidRoute(destID)) {
        RouteEntry route = routingTable.getRoute(destID);
        DataPacket pkt;
        pkt.sourceID = this->id;
        pkt.destinationID = destID;
        pkt.payload = payload;

        cout << "\n[Node " << this->id << "] Sending DATA to " << destID
             << " via Next Hop: " << route.nextHopID << "\n";
        pkt.printData();

        if (network != nullptr) {
            network->enqueueUnicast(this->id, route.nextHopID, pkt);
        }
    } else {
        cout << "\n[Node " << this->id << "] No valid route to " << destID
             << ". Starting Route Discovery first...\n";
        initiateRouteDiscovery(destID, false);
    }
}

void Node::receiveData(DataPacket data) {
    cout << "   [Node " << this->id << "] Received DATA packet (From: "
         << data.sourceID << " -> To: " << data.destinationID << ")\n";

    if (this->id == data.destinationID) {
        cout << "   >>> [DELIVERED] Node " << this->id << " received message from "
             << data.sourceID << ": \"" << data.payload << "\" <<<\n";
    } else {
        if (routingTable.hasValidRoute(data.destinationID)) {
            RouteEntry route = routingTable.getRoute(data.destinationID);
            cout << "   [Node " << this->id << "] Forwarding DATA to " << data.destinationID
                 << " via Next Hop: " << route.nextHopID << "\n";

            if (network != nullptr) {
                network->enqueueUnicast(this->id, route.nextHopID, data);
            }
        } else {
            cout << "   [ERROR] Node " << this->id << " dropped DATA (No valid route to "
                 << data.destinationID << ")\n";
        }
    }
}