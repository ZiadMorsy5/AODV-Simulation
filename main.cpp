#include <iostream>
#include <string>
#include <limits>
#include "Packet.h"
#include "RoutingTable.h"
#include "Node.h"
#include "Network.h"

using namespace std;

void waitForEnter() {
    cout << "\n>> Press ENTER to continue to the next stage...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

void setupNotebookTopology(Network& net) {
    net.clearNetwork();
    // إنشاء الأجهزة الستة من شبكة الكراسة
    net.addNode("A");
    net.addNode("B");
    net.addNode("C");
    net.addNode("D");
    net.addNode("E");
    net.addNode("F");

    // المسار العلوي: A - B - C - F
    net.addLink("A", "B");
    net.addLink("B", "C");
    net.addLink("C", "F");

    // المسار السفلي: A - D - E - F
    net.addLink("A", "D");
    net.addLink("D", "E");
    net.addLink("E", "F");
}

void transmitMessageWithDiscovery(Network& net, string srcID, string destID, string msg) {
    Node* src = net.getNode(srcID);
    Node* dest = net.getNode(destID);

    if (src == nullptr || dest == nullptr) {
        cout << "[ERROR] Invalid Source or Destination ID!\n";
        return;
    }

    // إذا لم يكن هناك مسار صالح، نبدأ Route Discovery أولاً
    if (!src->routingTable.hasValidRoute(destID)) {
        src->sendData(destID, msg); // سيطلق RREQ تلقائيًا
        net.runSimulation();        // إتمام رحلة RREQ و RREP
    }

    // الآن بعد اكتشاف المسار، نرسل البيانات الفعلية
    if (src->routingTable.hasValidRoute(destID)) {
        src->sendData(destID, msg);
        net.runSimulation();
    } else {
        cout << "[FAILED] Could not establish a route from " << srcID << " to " << destID << ".\n";
    }
}

void runFullSixStageDemo(Network& net) {
    setupNotebookTopology(net);

    cout << "\n======================================================\n";
    cout << "  STAGE 1: Initial State (All Routing Tables Empty)\n";
    cout << "======================================================\n";
    net.printAllRoutingTables();
    waitForEnter();

    cout << "\n======================================================\n";
    cout << "  STAGE 2 & 3: Route Discovery (RREQ Flooding & RREP)\n";
    cout << "======================================================\n";
    net.getNode("A")->initiateRouteDiscovery("F", false);
    net.runSimulation();
    waitForEnter();

    cout << "\n======================================================\n";
    cout << "  STAGE 4: Data Transmission (A sends \"Hello\" to F)\n";
    cout << "======================================================\n";
    net.getNode("A")->sendData("F", "Hello");
    net.runSimulation();
    waitForEnter();

    cout << "\n======================================================\n";
    cout << "  STAGE 5: Link Failure (B - C Breaks) & RERR Alert\n";
    cout << "======================================================\n";
    net.breakLinkAndNotify("B", "C");
    net.runSimulation();
    net.getNode("A")->routingTable.printTable("A");
    net.getNode("B")->routingTable.printTable("B");
    waitForEnter();

    cout << "\n======================================================\n";
    cout << "  STAGE 6: Route Recovery (Alternative Path A-D-E-F)\n";
    cout << "======================================================\n";
    transmitMessageWithDiscovery(net, "A", "F", "Hello Again via Backup Route!");
    net.getNode("A")->routingTable.printTable("A");
}

int main() {
    Network net;
    setupNotebookTopology(net);

    int choice = -1;
    while (choice != 0) {
        cout << "\n======================================================\n";
        cout << "     CST301 - AODV Routing Protocol Simulation\n";
        cout << "======================================================\n";
        cout << "[1] Run Full 6-Stage Notebook Demo (A-B-C-D-E-F)\n";
        cout << "[2] Print All Routing Tables\n";
        cout << "[3] Send DATA Packet (Auto Route Discovery)\n";
        cout << "[4] Break Link & Notify Immediately (RERR)\n";
        cout << "[5] Silent Link Break (Detected on Data Send)\n";
        cout << "[6] Add New Node or Link\n";
        cout << "[7] Reset Default Network Topology\n";
        cout << "[0] Exit\n";
        cout << "Choose an option: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        if (choice == 1) {
            runFullSixStageDemo(net);
        } else if (choice == 2) {
            net.printAllRoutingTables();
        } else if (choice == 3) {
            string src, dest, msg;
            cout << "Enter Source Node ID: ";
            cin >> src;
            cout << "Enter Destination Node ID: ";
            cin >> dest;
            cout << "Enter Message Payload: ";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            getline(cin, msg);
            transmitMessageWithDiscovery(net, src, dest, msg);
        } else if (choice == 4) {
            string n1, n2;
            cout << "Enter First Node ID: ";
            cin >> n1;
            cout << "Enter Second Node ID: ";
            cin >> n2;
            net.breakLinkAndNotify(n1, n2);
            net.runSimulation();
        } else if (choice == 5) {
            string n1, n2;
            cout << "Enter First Node ID: ";
            cin >> n1;
            cout << "Enter Second Node ID: ";
            cin >> n2;
            net.removeLink(n1, n2);
        } else if (choice == 6) {
            int sub;
            cout << "1. Add Node | 2. Add Link: ";
            cin >> sub;
            if (sub == 1) {
                string id;
                cout << "Enter New Node ID: ";
                cin >> id;
                net.addNode(id);
                cout << "Node " << id << " added.\n";
            } else if (sub == 2) {
                string n1, n2;
                cout << "Enter First Node ID: ";
                cin >> n1;
                cout << "Enter Second Node ID: ";
                cin >> n2;
                net.addLink(n1, n2);
                cout << "Link " << n1 << "-" << n2 << " added.\n";
            }
        } else if (choice == 7) {
            setupNotebookTopology(net);
            cout << "Network reset to default 6-node topology.\n";
        }
    }

    cout << "Exiting AODV Simulation. Goodbye!\n";
    return 0;
}