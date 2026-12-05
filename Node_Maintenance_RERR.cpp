#include "Node.h"
#include "Network.h"

void Node::receiveRERR(RERRPacket rerr, string senderID) {
    cout << "   [Node " << this->id << "] Received RERR from " << senderID
         << " about unreachable destination: " << rerr.unreachableDestID << "\n";

    if (routingTable.hasValidRoute(rerr.unreachableDestID)) {
        RouteEntry currentRoute = routingTable.getRoute(rerr.unreachableDestID);

        if (currentRoute.nextHopID == senderID) {
            routingTable.invalidateRoute(rerr.unreachableDestID);
            cout << "   [Node " << this->id << "] Invalidated route to " << rerr.unreachableDestID
                 << " (was via " << senderID << "). Route Recovery needed!\n";

            RERRPacket forwardRerr = rerr;
            forwardRerr.senderID = this->id;

            for (const string& neighborID : neighbors) {
                if (neighborID != senderID && network != nullptr) {
                    network->enqueueUnicast(this->id, neighborID, forwardRerr);
                }
            }
            return;
        }
    }

    cout << "   [Node " << this->id << "] Ignored RERR (no active route to "
         << rerr.unreachableDestID << " via " << senderID << ").\n";
}