#include "Node.h"
#include "Network.h"

void Node::sendRREP(RREQPacket rreq) {
    RREPPacket rrep;
    rrep.destinationID = rreq.destinationID;
    rrep.originatorID = rreq.originatorID;
    rrep.lifetime = 3000;

    if (this->id == rreq.destinationID) {
        this->seqNum++;
        if (this->seqNum < rreq.destinationSeqNum) {
            this->seqNum = rreq.destinationSeqNum;
        }
        rrep.destinationSeqNum = this->seqNum;
        rrep.hopCount = 0;
        cout << "   [Node " << this->id << "] Destination generated RREP (Seq: "
             << rrep.destinationSeqNum << ", Hops: 0)\n";
    } else {
        if (!routingTable.hasValidRoute(rreq.destinationID)) return;
        RouteEntry forwardRoute = routingTable.getRoute(rreq.destinationID);
        rrep.destinationSeqNum = forwardRoute.destSeqNum;
        rrep.hopCount = forwardRoute.hopCount;
        cout << "   [Node " << this->id << "] Intermediate node generated RREP for "
             << rreq.destinationID << " (Seq: " << rrep.destinationSeqNum
             << ", Hops: " << rrep.hopCount << ")\n";
    }

    if (!routingTable.hasValidRoute(rreq.originatorID)) {
        cout << "   [ERROR] Node " << this->id << " has no reverse route to " << rreq.originatorID << "\n";
        return;
    }

    RouteEntry reverseRoute = routingTable.getRoute(rreq.originatorID);
    rrep.printRREP();

    if (network != nullptr) {
        network->enqueueUnicast(this->id, reverseRoute.nextHopID, rrep);
    }
}