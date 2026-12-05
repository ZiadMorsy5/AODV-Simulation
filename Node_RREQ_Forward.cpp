#include "Node.h"
#include "Network.h"

void floodRREQToNeighbors(Node* currentNode, RREQPacket rreq, string senderID) {
    if (currentNode == nullptr || currentNode->network == nullptr) return;

    if (currentNode->neighbors.empty()) {
        cout << "   [Node " << currentNode->id << "] No neighbors to flood RREQ.\n";
        return;
    }

    cout << "   [Node " << currentNode->id << "] Flooding RREQ for Dest: " << rreq.destinationID
         << " (HopCount = " << rreq.hopCount << ") to neighbors...\n";

    currentNode->network->enqueueBroadcast(currentNode->id, rreq);
}