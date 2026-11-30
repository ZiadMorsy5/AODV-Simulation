#include "RoutingTable.h"

void RoutingTable::addOrUpdateRoute(RouteEntry newEntry) {
    // إذا كانت الوجهة غير موجودة مسبقًا، نضيفها مباشرة
    if (entries.find(newEntry.destinationID) == entries.end()) {
        entries[newEntry.destinationID] = newEntry;
        return;
    }

    RouteEntry& existing = entries[newEntry.destinationID];

    // تحديث المسار إذا كان القديم غير صالح، أو الجديد أحدث (Seq أعلى)، أو تساووا وكان الجديد أقصر (Hops أقل)
    if (!existing.isValid && newEntry.isValid) {
        entries[newEntry.destinationID] = newEntry;
    } else if (newEntry.destSeqNum > existing.destSeqNum) {
        entries[newEntry.destinationID] = newEntry;
    } else if (newEntry.destSeqNum == existing.destSeqNum && newEntry.hopCount < existing.hopCount) {
        entries[newEntry.destinationID] = newEntry;
    }
}

bool RoutingTable::hasValidRoute(string destID) {
    if (entries.find(destID) != entries.end()) {
        return entries[destID].isValid;
    }
    return false;
}

bool RoutingTable::hasRoute(string destID) {
    return entries.find(destID) != entries.end();
}

RouteEntry RoutingTable::getRoute(string destID) {
    if (entries.find(destID) != entries.end()) {
        return entries[destID];
    }
    return RouteEntry();
}

void RoutingTable::invalidateRoute(string destID) {
    if (entries.find(destID) != entries.end()) {
        entries[destID].isValid = false;
    }
}

void RoutingTable::invalidateRoutesUsingNextHop(string brokenNeighborID) {
    for (auto& pair : entries) {
        if (pair.second.nextHopID == brokenNeighborID && pair.second.isValid) {
            pair.second.isValid = false;
        }
    }
}

void RoutingTable::printTable(string ownerNodeID) {
    cout << "\n+-------------------------------------------------------------+\n";
    cout << "| Routing Table for Node: " << left << setw(36) << ownerNodeID << "|\n";
    cout << "+------------+------------+----------+----------+-------------+\n";
    cout << "| Dest       | Next Hop   | Hops     | Seq#     | Status      |\n";
    cout << "+------------+------------+----------+----------+-------------+\n";

    if (entries.empty()) {
        cout << "| (Empty Table - No routes recorded yet)                      |\n";
    } else {
        for (const auto& pair : entries) {
            const RouteEntry& r = pair.second;
            cout << "| " << left << setw(10) << r.destinationID
                 << " | " << left << setw(10) << r.nextHopID
                 << " | " << left << setw(8) << r.hopCount
                 << " | " << left << setw(8) << r.destSeqNum
                 << " | " << left << setw(11) << (r.isValid ? "Valid" : "Invalid") << " |\n";
        }
    }
    cout << "+------------+------------+----------+----------+-------------+\n";
}