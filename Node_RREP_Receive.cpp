#include "Node.h"
#include "Network.h"

void Node::receiveRREP(RREPPacket rrep, string senderID) {
    cout << "   [Node " << this->id << "] Received RREP from " << senderID
         << " (For Dest: " << rrep.destinationID << ", Back to Orig: " << rrep.originatorID << ")\n";

    // 1. زيادة عدد القفزات
    rrep.hopCount++;

    // 2. تسجيل أو تحديث المسار الأمامي (Forward Route)
    RouteEntry forwardRoute;
    forwardRoute.destinationID = rrep.destinationID;
    forwardRoute.nextHopID = senderID;
    forwardRoute.hopCount = rrep.hopCount;
    forwardRoute.destSeqNum = rrep.destinationSeqNum;
    forwardRoute.isValid = true;
    forwardRoute.lifetime = rrep.lifetime;

    routingTable.addOrUpdateRoute(forwardRoute);
    cout << "   [Node " << this->id << "] Updated Forward Route to " << rrep.destinationID
         << " via " << senderID << " (Hops: " << rrep.hopCount << ")\n";

    // 3. التحقق هل وصلنا للمصدر الأصلي أم نمرره عبر المسار العكسي
    if (this->id == rrep.originatorID) {
        cout << "   [SUCCESS] Source Node " << this->id << " established route to "
             << rrep.destinationID << "!\n";
        routingTable.printTable(this->id);
    } else {
        if (!routingTable.hasValidRoute(rrep.originatorID)) {
            cout << "   [ERROR] Node " << this->id << " cannot forward RREP (No reverse route to "
                 << rrep.originatorID << ")\n";
            return;
        }
        RouteEntry reverseRoute = routingTable.getRoute(rrep.originatorID);
        cout << "   [Node " << this->id << "] Forwarding RREP toward " << rrep.originatorID
             << " via " << reverseRoute.nextHopID << "\n";

        if (network != nullptr) {
            network->enqueueUnicast(this->id, reverseRoute.nextHopID, rrep);
        }
    }
}