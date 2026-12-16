#include "Node.h"
#include "Network.h"

// إعلان الدالة المساعدة الموجودة في Node_RREQ_Forward.cpp
void floodRREQToNeighbors(Node* currentNode, RREQPacket rreq, string senderID);

void Node::receiveRREQ(RREQPacket rreq, string senderID) {
    cout << "   [Node " << this->id << "] Received RREQ from " << senderID
         << " (Looking for: " << rreq.destinationID << ")\n";

    // 1. فحص التكرار (Duplicate Check)
    if (hasSeenRREQ(rreq.originatorID, rreq.requestID)) {
        cout << "   [Node " << this->id << "] Duplicate RREQ (Orig: " << rreq.originatorID
             << ", ReqID: " << rreq.requestID << ") -> DROPPED.\n";
        return;
    }
    markRREQSeen(rreq.originatorID, rreq.requestID);

    // 2. زيادة عدد القفزات
    rreq.hopCount++;

    // 3. تسجيل المسار العكسي (Reverse Route) للمصدر
    RouteEntry revRoute;
    revRoute.destinationID = rreq.originatorID;
    revRoute.nextHopID = senderID;
    revRoute.hopCount = rreq.hopCount;
    revRoute.destSeqNum = rreq.originatorSeqNum;
    revRoute.isValid = true;
    revRoute.lifetime = 3000;

    routingTable.addOrUpdateRoute(revRoute);
    cout << "   [Node " << this->id << "] Recorded Reverse Route to " << rreq.originatorID
         << " via " << senderID << " (Hops: " << rreq.hopCount << ")\n";

    // 4. قرار الرد أو إعادة النشر
    if (this->id == rreq.destinationID) {
        cout << "   [Node " << this->id << "] Destination reached! Preparing RREP...\n";
        sendRREP(rreq);
    } else if (routingTable.hasValidRoute(rreq.destinationID) && !rreq.dFlag &&
               routingTable.getRoute(rreq.destinationID).destSeqNum >= rreq.destinationSeqNum) {
        cout << "   [Node " << this->id << "] Intermediate node has fresh route! Preparing RREP...\n";
        sendRREP(rreq);
    } else {
        floodRREQToNeighbors(this, rreq, senderID);
    }
}