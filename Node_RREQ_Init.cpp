#include "Node.h"
#include "Network.h"

void Node::initiateRouteDiscovery(string destID, bool dFlag) {
    cout << "\n[Node " << this->id << "] Initiating Route Discovery for Destination: " << destID << "\n";

    this->seqNum++;
    this->rreqCounter++;
    this->markRREQSeen(this->id, this->rreqCounter);

    int lastKnownDestSeq = 0;
    if (routingTable.hasRoute(destID)) {
        lastKnownDestSeq = routingTable.getRoute(destID).destSeqNum;
    }

    RREQPacket rreq;
    rreq.originatorID = this->id;
    rreq.requestID = this->rreqCounter;
    rreq.destinationID = destID;
    rreq.originatorSeqNum = this->seqNum;
    rreq.destinationSeqNum = lastKnownDestSeq;
    rreq.hopCount = 0;
    rreq.dFlag = dFlag;

    rreq.printRREQ();

    if (network != nullptr) {
        network->enqueueBroadcast(this->id, rreq);
    }
}