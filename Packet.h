#ifndef PACKET_H
#define PACKET_H

#include <iostream>
#include <string>

using namespace std;

// 1. حزمة البيانات الفعلية (DATA Packet)
struct DataPacket {
    string sourceID = "";
    string destinationID = "";
    string payload = "";

    void printData() const {
        cout << "   [DATA Packet] From: " << sourceID
             << " | To: " << destinationID
             << " | Message: \"" << payload << "\"" << endl;
    }
};

// 2. رسالة طلب اكتشاف مسار (RREQ Packet - الحقول السبعة الرسمية)
struct RREQPacket {
    string originatorID = "";
    int requestID = 0;
    string destinationID = "";
    int originatorSeqNum = 0;
    int destinationSeqNum = 0;
    int hopCount = 0;
    bool dFlag = false; // Destination-Only Flag

    void printRREQ() const {
        cout << "   [RREQ Packet] Orig: " << originatorID
             << " | ReqID: " << requestID
             << " | Dest: " << destinationID
             << " | OrigSeq: " << originatorSeqNum
             << " | DestSeq: " << destinationSeqNum
             << " | Hops: " << hopCount
             << " | D-Flag: " << (dFlag ? "True" : "False") << endl;
    }
};

// 3. رسالة الرد على طلب المسار (RREP Packet - بدون حقل Next Hop بداخله)
struct RREPPacket {
    string destinationID = "";
    int destinationSeqNum = 0;
    string originatorID = "";
    int hopCount = 0;
    int lifetime = 3000;

    void printRREP() const {
        cout << "   [RREP Packet] Dest: " << destinationID
             << " | DestSeq: " << destinationSeqNum
             << " | Orig: " << originatorID
             << " | Hops: " << hopCount
             << " | Lifetime: " << lifetime << "ms" << endl;
    }
};

// 4. رسالة الإبلاغ عن انقطاع رابط (RERR Packet)
struct RERRPacket {
    string unreachableDestID = "";
    int unreachableDestSeqNum = 0;
    string senderID = "";

    void printRERR() const {
        cout << "   [RERR Packet] Unreachable Dest: " << unreachableDestID
             << " | DestSeq: " << unreachableDestSeqNum
             << " | Reported By: " << senderID << endl;
    }
};

// 5. غلاف موحد لنقل أي رسالة داخل طابور الشبكة
struct QueuedMessage {
    string fromNodeID = "";
    string toNodeID = "";
    string packetType = ""; // "RREQ", "RREP", "RERR", "DATA"

    RREQPacket rreq;
    RREPPacket rrep;
    RERRPacket rerr;
    DataPacket data;
};

#endif