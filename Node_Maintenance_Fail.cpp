#include "Node.h"
#include "Network.h"

void Node::handleLinkFailure(string brokenNeighborID) {
    cout << "\n[ALERT] Node " << this->id << " detected Link Failure with neighbor "
         << brokenNeighborID << "!\n";

    // 1. حصر المسارات الصالحة التي كانت تمر عبر الجار المنقطع
    vector<RouteEntry> affectedRoutes;
    for (const auto& pair : routingTable.entries) {
        if (pair.second.isValid && pair.second.nextHopID == brokenNeighborID) {
            affectedRoutes.push_back(pair.second);
        }
    }

    // 2. إبطال المسارات المتأثرة في جدول التوجيه
    routingTable.invalidateRoutesUsingNextHop(brokenNeighborID);

    if (affectedRoutes.empty()) {
        cout << "   [Node " << this->id << "] No active routes were using neighbor "
             << brokenNeighborID << ".\n";
        return;
    }

    // 3. إنشاء وإرسال رسالة RERR لكل وجهة تضررت
    for (const RouteEntry& route : affectedRoutes) {
        cout << "   [Node " << this->id << "] Marked route to " << route.destinationID << " as INVALID.\n";

        RERRPacket rerr;
        rerr.unreachableDestID = route.destinationID;
        rerr.unreachableDestSeqNum = route.destSeqNum + 1;
        rerr.senderID = this->id;
        rerr.printRERR();

        for (const string& neighborID : neighbors) {
            if (neighborID != brokenNeighborID && network != nullptr) {
                network->enqueueUnicast(this->id, neighborID, rerr);
            }
        }
    }
}