#ifdef _WIN32
  #define WIN32_LEAN_AND_MEAN
  #include <winsock2.h>
  #include <ws2tcpip.h>
  #include <windows.h>
  #pragma comment(lib, "ws2_32.lib")
  using SocketHandle = SOCKET;
  #define INVALID_SOCK INVALID_SOCKET
  #define CLOSE_SOCK closesocket
#else
  #include <sys/socket.h>
  #include <sys/time.h>
  #include <netinet/in.h>
  #include <unistd.h>
  #include <arpa/inet.h>
  #include <thread>
  #include <mutex>
  using SocketHandle = int;
  #define INVALID_SOCK (-1)
  #define CLOSE_SOCK close
#endif

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <cstring>
#include <cstdlib>

#include "Packet.h"
#include "RoutingTable.h"
#include "Node.h"
#include "Network.h"

struct SimpleLock {
#ifdef _WIN32
    CRITICAL_SECTION cs;
    SimpleLock() { InitializeCriticalSection(&cs); }
    ~SimpleLock() { DeleteCriticalSection(&cs); }
    void lock() { EnterCriticalSection(&cs); }
    void unlock() { LeaveCriticalSection(&cs); }
#else
    std::mutex mtx;
    void lock() { mtx.lock(); }
    void unlock() { mtx.unlock(); }
#endif
};

struct ScopedLock {
    SimpleLock& l;
    explicit ScopedLock(SimpleLock& lockRef) : l(lockRef) { l.lock(); }
    ~ScopedLock() { l.unlock(); }
};

class CoutCapture {
    std::ostringstream buffer;
    std::streambuf* oldBuf;
public:
    CoutCapture() : oldBuf(std::cout.rdbuf(buffer.rdbuf())) {}
    ~CoutCapture() { std::cout.rdbuf(oldBuf); }
    std::string str() const { return buffer.str(); }
};

static std::string jsonEscape(const std::string& s) {
    std::string out;
    out.reserve(s.size() + 16);
    for (unsigned char c : s) {
        switch (c) {
            case '\"': out += "\\\""; break;
            case '\\': out += "\\\\"; break;
            case '\b': out += "\\b"; break;
            case '\f': out += "\\f"; break;
            case '\n': out += "\\n"; break;
            case '\r': out += "\\r"; break;
            case '\t': out += "\\t"; break;
            default:
                if (c < 0x20) {
                    char buf[8];
                    snprintf(buf, sizeof(buf), "\\u%04x", c);
                    out += buf;
                } else {
                    out += static_cast<char>(c);
                }
        }
    }
    return out;
}

static std::string urlDecode(const std::string& str) {
    std::string res;
    res.reserve(str.size());
    for (size_t i = 0; i < str.size(); ++i) {
        if (str[i] == '%' && i + 2 < str.size()) {
            int val = 0;
            std::istringstream iss(str.substr(i + 1, 2));
            if (iss >> std::hex >> val) {
                res += static_cast<char>(val);
                i += 2;
            } else {
                res += str[i];
            }
        } else if (str[i] == '+') {
            res += ' ';
        } else {
            res += str[i];
        }
    }
    return res;
}

static std::map<std::string, std::string> parseFormBody(const std::string& body) {
    std::map<std::string, std::string> params;
    std::istringstream iss(body);
    std::string pair;
    while (std::getline(iss, pair, '&')) {
        size_t eq = pair.find('=');
        if (eq != std::string::npos) {
            std::string k = urlDecode(pair.substr(0, eq));
            std::string v = urlDecode(pair.substr(eq + 1));
            params[k] = v;
        }
    }
    return params;
}

static std::string getMimeType(const std::string& path) {
    size_t dot = path.rfind('.');
    if (dot == std::string::npos) return "application/octet-stream";
    std::string ext = path.substr(dot);
    std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);
    if (ext == ".html" || ext == ".htm") return "text/html; charset=utf-8";
    if (ext == ".css") return "text/css; charset=utf-8";
    if (ext == ".js") return "application/javascript; charset=utf-8";
    if (ext == ".json") return "application/json; charset=utf-8";
    if (ext == ".png") return "image/png";
    if (ext == ".jpg" || ext == ".jpeg") return "image/jpeg";
    if (ext == ".webp") return "image/webp";
    if (ext == ".gif") return "image/gif";
    if (ext == ".ico") return "image/x-icon";
    if (ext == ".svg") return "image/svg+xml";
    if (ext == ".mp3") return "audio/mpeg";
    if (ext == ".wav") return "audio/wav";
    if (ext == ".ogg") return "audio/ogg";
    if (ext == ".m4a") return "audio/mp4";
    return "application/octet-stream";
}

static bool isSafeRelativePath(const std::string& relPath) {
    if (relPath.empty()) return false;
    if (relPath.find("..") != std::string::npos) return false;
    if (relPath.find('\\') != std::string::npos) return false;
    if (relPath[0] == '/' || relPath.find(':') != std::string::npos) return false;
    return true;
}

static void setupDefaultTopology(Network& net) {
    net.clearNetwork();
    net.addNode("A");
    net.addNode("B");
    net.addNode("C");
    net.addNode("D");
    net.addNode("E");
    net.addNode("F");

    net.addLink("A", "B");
    net.addLink("B", "C");
    net.addLink("C", "F");

    net.addLink("A", "D");
    net.addLink("D", "E");
    net.addLink("E", "F");
}

static std::string serializeNetworkState(const Network& net) {
    std::ostringstream oss;
    oss << "{\"nodes\":[";
    bool firstNode = true;
    for (const auto& kv : net.nodes) {
        Node* n = kv.second;
        if (!firstNode) oss << ",";
        firstNode = false;
        oss << "{\"id\":\"" << jsonEscape(n->id) << "\","
            << "\"seqNum\":" << n->seqNum << ","
            << "\"rreqCounter\":" << n->rreqCounter << ","
            << "\"neighbors\":[";
        for (size_t i = 0; i < n->neighbors.size(); ++i) {
            if (i > 0) oss << ",";
            oss << "\"" << jsonEscape(n->neighbors[i]) << "\"";
        }
        oss << "],\"routes\":[";
        bool firstRoute = true;
        for (const auto& rkv : n->routingTable.entries) {
            const RouteEntry& r = rkv.second;
            if (!firstRoute) oss << ",";
            firstRoute = false;
            oss << "{\"dest\":\"" << jsonEscape(r.destinationID) << "\","
                << "\"nextHop\":\"" << jsonEscape(r.nextHopID) << "\","
                << "\"hops\":" << r.hopCount << ","
                << "\"seq\":" << r.destSeqNum << ","
                << "\"valid\":" << (r.isValid ? "true" : "false") << ","
                << "\"lifetime\":" << r.lifetime << "}";
        }
        oss << "]}";
    }
    oss << "],\"links\":[";
    bool firstLink = true;
    for (const auto& kv : net.nodes) {
        Node* n = kv.second;
        for (const std::string& nb : n->neighbors) {
            if (n->id < nb) {
                if (!firstLink) oss << ",";
                firstLink = false;
                oss << "{\"u\":\"" << jsonEscape(n->id) << "\",\"v\":\"" << jsonEscape(nb) << "\"}";
            }
        }
    }
    oss << "]}";
    return oss.str();
}

struct SimStepEvent {
    int step;
    std::string from;
    std::string to;
    std::string type;
    std::string summary;
    std::string preLog;
    std::string log;
    std::string outcome; // "ok", "dup_drop", "ignored", "dropped_data", "delivered"
    bool dropped;
    bool delivered;
    std::string stateJson;
};

static std::string describePacket(const QueuedMessage& msg) {
    std::ostringstream oss;
    if (msg.packetType == "RREQ") {
        oss << "RREQ #" << msg.rreq.requestID << " (" << msg.rreq.originatorID
            << " -> " << msg.rreq.destinationID << ", Hops:" << msg.rreq.hopCount
            << (msg.rreq.dFlag ? ", D-Flag" : "") << ")";
    } else if (msg.packetType == "RREP") {
        oss << "RREP for " << msg.rrep.destinationID << " (Seq:" << msg.rrep.destinationSeqNum
            << ", Hops:" << msg.rrep.hopCount << ")";
    } else if (msg.packetType == "DATA") {
        oss << "DATA \"" << msg.data.payload << "\" (" << msg.data.sourceID
            << " -> " << msg.data.destinationID << ")";
    } else if (msg.packetType == "RERR") {
        oss << "RERR Unreachable: " << msg.rerr.unreachableDestID
            << " (Seq:" << msg.rerr.unreachableDestSeqNum << ")";
    }
    return oss.str();
}

static void drainQueueWithTrace(Network& net, std::vector<SimStepEvent>& events) {
    int safetyLimit = 300;
    while (!net.messageQueue.empty() && safetyLimit-- > 0) {
        QueuedMessage msg = net.messageQueue.front();
        net.messageQueue.pop();

        Node* receiver = net.getNode(msg.toNodeID);
        if (receiver == nullptr) continue;

        std::string stepLog;
        {
            CoutCapture cap;
            if (msg.packetType == "RREQ") {
                receiver->receiveRREQ(msg.rreq, msg.fromNodeID);
            } else if (msg.packetType == "RREP") {
                receiver->receiveRREP(msg.rrep, msg.fromNodeID);
            } else if (msg.packetType == "DATA") {
                receiver->receiveData(msg.data);
            } else if (msg.packetType == "RERR") {
                receiver->receiveRERR(msg.rerr, msg.fromNodeID);
            }
            stepLog = cap.str();
        }

        SimStepEvent ev;
        ev.step = static_cast<int>(events.size()) + 1;
        ev.from = msg.fromNodeID;
        ev.to = msg.toNodeID;
        ev.type = msg.packetType;
        ev.summary = describePacket(msg);
        ev.preLog = "";
        ev.log = stepLog;

        if (stepLog.find("[DELIVERED]") != std::string::npos) {
            ev.outcome = "delivered";
        } else if (stepLog.find("Duplicate RREQ") != std::string::npos || stepLog.find("DROPPED") != std::string::npos) {
            ev.outcome = "dup_drop";
        } else if (stepLog.find("Ignored RERR") != std::string::npos) {
            ev.outcome = "ignored";
        } else if (stepLog.find("dropped DATA") != std::string::npos) {
            ev.outcome = "dropped_data";
        } else {
            ev.outcome = "ok";
        }

        ev.dropped = (ev.outcome == "dup_drop" || ev.outcome == "ignored" || ev.outcome == "dropped_data");
        ev.delivered = (ev.outcome == "delivered");
        ev.stateJson = serializeNetworkState(net);
        events.push_back(ev);
    }
}

static std::string buildResponseJson(bool ok, const std::string& message,
                                     const std::string& initLog,
                                     const std::vector<SimStepEvent>& events,
                                     const Network& net) {
    std::ostringstream oss;
    oss << "{\"ok\":" << (ok ? "true" : "false") << ","
        << "\"message\":\"" << jsonEscape(message) << "\","
        << "\"initLog\":\"" << jsonEscape(initLog) << "\","
        << "\"events\":[";
    for (size_t i = 0; i < events.size(); ++i) {
        if (i > 0) oss << ",";
        const auto& e = events[i];
        oss << "{\"step\":" << e.step << ","
            << "\"from\":\"" << jsonEscape(e.from) << "\","
            << "\"to\":\"" << jsonEscape(e.to) << "\","
            << "\"type\":\"" << jsonEscape(e.type) << "\","
            << "\"summary\":\"" << jsonEscape(e.summary) << "\","
            << "\"preLog\":\"" << jsonEscape(e.preLog) << "\","
            << "\"log\":\"" << jsonEscape(e.log) << "\","
            << "\"outcome\":\"" << jsonEscape(e.outcome) << "\","
            << "\"dropped\":" << (e.dropped ? "true" : "false") << ","
            << "\"delivered\":" << (e.delivered ? "true" : "false") << ","
            << "\"state\":" << e.stateJson << "}";
    }
    oss << "],\"state\":" << serializeNetworkState(net) << "}";
    return oss.str();
}

static bool readFileBinary(const std::string& path, std::string& outData) {
    std::ifstream f(path, std::ios::binary);
    if (!f) return false;
    std::ostringstream ss;
    ss << f.rdbuf();
    outData = ss.str();
    return true;
}

static void sendRaw(SocketHandle client, const std::string& resp) {
    size_t sent = 0;
    while (sent < resp.size()) {
        int n = ::send(client, resp.data() + sent, static_cast<int>(resp.size() - sent), 0);
        if (n <= 0) break;
        sent += static_cast<size_t>(n);
    }
}

static void sendHttpResponse(SocketHandle client, const std::string& status,
                             const std::string& contentType, const std::string& body,
                             const std::string& extraHeaders = "") {
    std::ostringstream oss;
    oss << "HTTP/1.1 " << status << "\r\n"
        << "Content-Type: " << contentType << "\r\n"
        << "Content-Length: " << body.size() << "\r\n"
        << "Accept-Ranges: bytes\r\n"
        << "Cache-Control: no-store, no-cache, must-revalidate\r\n"
        << "Access-Control-Allow-Origin: *\r\n"
        << "Access-Control-Allow-Methods: GET, POST, OPTIONS\r\n"
        << "Access-Control-Allow-Headers: Content-Type, Range\r\n"
        << extraHeaders
        << "Connection: close\r\n\r\n"
        << body;
    sendRaw(client, oss.str());
}

static void sendStaticAsset(SocketHandle client, const std::string& relPath, const std::string& headersLower) {
    if (!isSafeRelativePath(relPath)) {
        sendHttpResponse(client, "403 Forbidden", "text/plain", "Forbidden path");
        return;
    }

    std::string data;
    if (!readFileBinary(relPath, data)) {
        sendHttpResponse(client, "404 Not Found", "text/plain", "Asset not found: " + relPath);
        return;
    }

    std::string mime = getMimeType(relPath);

    // Support HTTP Range header so audio/video SFX replay smoothly in Chrome & Edge
    size_t rangePos = headersLower.find("range: bytes=");
    if (rangePos != std::string::npos && !data.empty()) {
        size_t lineEnd = headersLower.find("\r\n", rangePos);
        std::string spec = headersLower.substr(rangePos + 13, lineEnd - (rangePos + 13));
        size_t dash = spec.find('-');
        if (dash != std::string::npos) {
            size_t total = data.size();
            size_t start = static_cast<size_t>(std::strtoull(spec.substr(0, dash).c_str(), nullptr, 10));
            size_t end = total - 1;
            std::string endStr = spec.substr(dash + 1);
            if (!endStr.empty()) {
                size_t parsedEnd = static_cast<size_t>(std::strtoull(endStr.c_str(), nullptr, 10));
                if (parsedEnd < total) end = parsedEnd;
            }
            if (start < total && start <= end) {
                std::string chunk = data.substr(start, end - start + 1);
                std::ostringstream extra;
                extra << "Content-Range: bytes " << start << "-" << end << "/" << total << "\r\n";
                sendHttpResponse(client, "206 Partial Content", mime, chunk, extra.str());
                return;
            }
        }
    }

    sendHttpResponse(client, "200 OK", mime, data);
}

static void setSocketTimeout(SocketHandle sock, int timeoutMs) {
#ifdef _WIN32
    DWORD tv = static_cast<DWORD>(timeoutMs);
    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, reinterpret_cast<const char*>(&tv), sizeof(tv));
    setsockopt(sock, SOL_SOCKET, SO_SNDTIMEO, reinterpret_cast<const char*>(&tv), sizeof(tv));
#else
    struct timeval tv;
    tv.tv_sec = timeoutMs / 1000;
    tv.tv_usec = (timeoutMs % 1000) * 1000;
    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, reinterpret_cast<const char*>(&tv), sizeof(tv));
    setsockopt(sock, SOL_SOCKET, SO_SNDTIMEO, reinterpret_cast<const char*>(&tv), sizeof(tv));
#endif
}

static std::string readHttpRequest(SocketHandle client) {
    setSocketTimeout(client, 2000);
    std::string data;
    char buf[4096];
    size_t contentLength = 0;
    size_t headerEnd = std::string::npos;

    while (true) {
        int n = ::recv(client, buf, sizeof(buf), 0);
        if (n <= 0) break;
        data.append(buf, static_cast<size_t>(n));
        if (headerEnd == std::string::npos) {
            headerEnd = data.find("\r\n\r\n");
            if (headerEnd != std::string::npos) {
                std::string headers = data.substr(0, headerEnd);
                std::string lower = headers;
                std::transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
                size_t clPos = lower.find("content-length:");
                if (clPos != std::string::npos) {
                    size_t lineEnd = lower.find("\r\n", clPos);
                    std::string val = lower.substr(clPos + 15, lineEnd - (clPos + 15));
                    contentLength = static_cast<size_t>(std::atoi(val.c_str()));
                }
            }
        }
        if (headerEnd != std::string::npos) {
            size_t bodyRead = data.size() - (headerEnd + 4);
            if (bodyRead >= contentLength) break;
        }
    }
    return data;
}

struct ServerContext {
    Network net;
    SimpleLock lock;
};

struct ClientTask {
    SocketHandle client;
    ServerContext* ctx;
};

static void handleClientConnection(SocketHandle client, ServerContext* ctx) {
    std::string req = readHttpRequest(client);
    if (req.empty()) {
        CLOSE_SOCK(client);
        return;
    }

    size_t headerEnd = req.find("\r\n\r\n");
    std::string headersRaw = (headerEnd != std::string::npos) ? req.substr(0, headerEnd) : req;
    std::string headersLower = headersRaw;
    std::transform(headersLower.begin(), headersLower.end(), headersLower.begin(), ::tolower);

    size_t firstLineEnd = req.find("\r\n");
    std::string firstLine = (firstLineEnd != std::string::npos) ? req.substr(0, firstLineEnd) : req;
    std::istringstream lineStream(firstLine);
    std::string method, path;
    lineStream >> method >> path;

    size_t qPos = path.find('?');
    if (qPos != std::string::npos) path = path.substr(0, qPos);
    path = urlDecode(path);

    std::string body = (headerEnd != std::string::npos) ? req.substr(headerEnd + 4) : "";
    auto params = parseFormBody(body);

    if (method == "OPTIONS") {
        sendHttpResponse(client, "204 No Content", "text/plain", "");
        CLOSE_SOCK(client);
        return;
    }

    // Serve Main UI HTML
    if (method == "GET" && (path == "/" || path == "/gui.html" || path == "/index.html")) {
        std::string html;
        if (!readFileBinary("gui.html", html) &&
            !readFileBinary("gui-v7.html", html) &&
            !readFileBinary("index.html", html)) {
            sendHttpResponse(client, "404 Not Found", "text/plain",
                             "gui.html not found in the same folder as aodv_gui.exe");
        } else {
            sendHttpResponse(client, "200 OK", "text/html; charset=utf-8", html);
        }
        CLOSE_SOCK(client);
        return;
    }

    // Serve Local Static Media Files (logo.png, sounds/*.mp3, assets/*, etc.)
    if (method == "GET" && path.rfind("/api/", 0) != 0) {
        std::string relPath = (!path.empty() && path[0] == '/') ? path.substr(1) : path;
        sendStaticAsset(client, relPath, headersLower);
        CLOSE_SOCK(client);
        return;
    }

    std::string responseBody;
    std::string responseStatus = "200 OK";
    {
        ScopedLock guard(ctx->lock);
        Network& net = ctx->net;

        if (method == "GET" && path == "/api/state") {
            std::vector<SimStepEvent> emptyEvents;
            responseBody = buildResponseJson(true, "State loaded", "", emptyEvents, net);
        } else if (method == "POST" && path == "/api/reset") {
            setupDefaultTopology(net);
            std::vector<SimStepEvent> emptyEvents;
            responseBody = buildResponseJson(true, "Topology reset to default 6-node diamond (A-B-C-F / A-D-E-F).",
                                             "[SYSTEM] Network reset to default 6-node topology.\n", emptyEvents, net);
        } else if (method == "POST" && path == "/api/discover") {
            std::string src = params["src"];
            std::string dest = params["dest"];
            bool dFlag = (params["dFlag"] == "1" || params["dFlag"] == "true");
            Node* srcNode = net.getNode(src);
            Node* destNode = net.getNode(dest);
            std::vector<SimStepEvent> events;

            if (!srcNode || !destNode || src == dest) {
                responseBody = buildResponseJson(false, "Choose two different valid nodes for SRC and DEST.", "", events, net);
            } else {
                std::string initLog;
                {
                    CoutCapture cap;
                    srcNode->initiateRouteDiscovery(dest, dFlag);
                    initLog = cap.str();
                }
                drainQueueWithTrace(net, events);
                bool found = srcNode->routingTable.hasValidRoute(dest);
                std::string msg = found
                    ? ("Route established from " + src + " to " + dest + " via " + srcNode->routingTable.getRoute(dest).nextHopID)
                    : ("No reachable path found from " + src + " to " + dest);
                responseBody = buildResponseJson(found, msg, initLog, events, net);
            }
        } else if (method == "POST" && path == "/api/send_data") {
            std::string src = params["src"];
            std::string dest = params["dest"];
            std::string payload = params.count("payload") && !params["payload"].empty() ? params["payload"] : "Hello";
            bool dFlag = (params["dFlag"] == "1" || params["dFlag"] == "true");
            Node* srcNode = net.getNode(src);
            Node* destNode = net.getNode(dest);
            std::vector<SimStepEvent> events;

            if (!srcNode || !destNode) {
                responseBody = buildResponseJson(false, "Invalid Source or Destination node.", "", events, net);
            } else {
                std::string initLog;
                bool didDiscovery = false;

                if (src != dest && !srcNode->routingTable.hasValidRoute(dest)) {
                    didDiscovery = true;
                    {
                        CoutCapture cap;
                        std::cout << "[Node " << src << "] No valid route to " << dest
                                  << ". Starting Route Discovery first...\n";
                        srcNode->initiateRouteDiscovery(dest, dFlag);
                        initLog = cap.str();
                    }
                    drainQueueWithTrace(net, events);
                }

                if (src == dest || srcNode->routingTable.hasValidRoute(dest)) {
                    size_t dataStartIdx = events.size();
                    std::string dataInitLog;
                    {
                        CoutCapture cap;
                        srcNode->sendData(dest, payload);
                        dataInitLog = cap.str();
                    }
                    drainQueueWithTrace(net, events);

                    if (didDiscovery && events.size() > dataStartIdx) {
                        events[dataStartIdx].preLog = dataInitLog;
                    } else {
                        initLog += dataInitLog;
                    }
                }

                bool delivered = (src == dest);
                for (const auto& e : events) {
                    if (e.delivered) delivered = true;
                }
                std::string msg = delivered
                    ? ("DATA \"" + payload + "\" delivered from " + src + " to " + dest + "!")
                    : ("DATA failed or triggered Link Failure (RERR) — check routing tables & logs.");
                responseBody = buildResponseJson(delivered, msg, initLog, events, net);
            }
        } else if (method == "POST" && path == "/api/break_link") {
            std::string n1 = params["n1"];
            std::string n2 = params["n2"];
            bool silent = (params["silent"] == "1" || params["silent"] == "true");
            std::vector<SimStepEvent> events;
            std::string initLog;
            {
                CoutCapture cap;
                if (silent) {
                    net.removeLink(n1, n2);
                    std::cout << "[SILENT BREAK] Link " << n1 << "-" << n2
                              << " cut silently (no RERR until DATA transmission).\n";
                } else {
                    net.breakLinkAndNotify(n1, n2);
                }
                initLog = cap.str();
            }
            if (!silent) {
                drainQueueWithTrace(net, events);
            }
            std::string msg = silent
                ? ("Silent break on link " + n1 + "-" + n2 + " (tables untouched until next DATA send).")
                : ("Link " + n1 + "-" + n2 + " broken & RERR propagated across active routes.");
            responseBody = buildResponseJson(true, msg, initLog, events, net);
        } else if (method == "POST" && path == "/api/add_link") {
            std::string n1 = params["n1"];
            std::string n2 = params["n2"];
            std::vector<SimStepEvent> events;
            Node* node1 = net.getNode(n1);
            Node* node2 = net.getNode(n2);
            if (!node1 || !node2 || n1 == n2) {
                responseBody = buildResponseJson(false, "Cannot connect: pick two different existing nodes.", "", events, net);
            } else if (node1->isNeighbor(n2)) {
                responseBody = buildResponseJson(false, "Link " + n1 + "-" + n2 + " already exists.", "", events, net);
            } else {
                net.addLink(n1, n2);
                responseBody = buildResponseJson(true, "Link " + n1 + "-" + n2 + " connected.",
                                                 "[NETWORK] Link " + n1 + " <-> " + n2 + " established.\n", events, net);
            }
        } else if (method == "POST" && path == "/api/add_node") {
            std::string id = params["id"];
            std::vector<SimStepEvent> events;
            if (id.empty() || id.size() > 8) {
                responseBody = buildResponseJson(false, "Node ID must be 1-8 characters.", "", events, net);
            } else if (net.getNode(id) != nullptr) {
                responseBody = buildResponseJson(false, "Node " + id + " already exists.", "", events, net);
            } else {
                net.addNode(id);
                responseBody = buildResponseJson(true, "Node " + id + " added to network.",
                                                 "[NETWORK] Node " + id + " spawned.\n", events, net);
            }
        } else {
            responseStatus = "404 Not Found";
            responseBody = "{\"ok\":false,\"message\":\"Endpoint not found\"}";
        }
    }

    sendHttpResponse(client, responseStatus, "application/json; charset=utf-8", responseBody);
    CLOSE_SOCK(client);
}

#ifdef _WIN32
static DWORD WINAPI clientThreadEntry(LPVOID param) {
    ClientTask* task = static_cast<ClientTask*>(param);
    handleClientConnection(task->client, task->ctx);
    delete task;
    return 0;
}
#endif

int main() {
#ifdef _WIN32
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        std::cerr << "[ERROR] WSAStartup failed.\n";
        return 1;
    }
#endif

    ServerContext ctx;
    setupDefaultTopology(ctx.net);

    const int PORT = 8080;
    SocketHandle serverSock = ::socket(AF_INET, SOCK_STREAM, 0);
    if (serverSock == INVALID_SOCK) {
        std::cerr << "[ERROR] Failed to create socket.\n";
        return 1;
    }

    int opt = 1;
    setsockopt(serverSock, SOL_SOCKET, SO_REUSEADDR, reinterpret_cast<const char*>(&opt), sizeof(opt));

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(PORT);

    if (::bind(serverSock, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) < 0) {
        std::cerr << "[ERROR] Port " << PORT << " is already in use. Close any previous aodv_gui.exe instance.\n";
        CLOSE_SOCK(serverSock);
        return 1;
    }

    if (::listen(serverSock, 32) < 0) {
        std::cerr << "[ERROR] Failed to listen on port " << PORT << ".\n";
        CLOSE_SOCK(serverSock);
        return 1;
    }

    std::cout << "==========================================================\n";
    std::cout << "   AODV C++17 Live Web Engine - White Wolf Team (CST301)\n";
    std::cout << "==========================================================\n";
    std::cout << "  Server running at: http://localhost:" << PORT << "\n";
    std::cout << "  Serving UI file:   gui.html (+ local logos & sounds)\n";
    std::cout << "  Keep this window open while using the browser UI.\n";
    std::cout << "  Press Ctrl+C to stop.\n";
    std::cout << "==========================================================\n";

    while (true) {
        SocketHandle client = ::accept(serverSock, nullptr, nullptr);
        if (client == INVALID_SOCK) continue;

#ifdef _WIN32
        ClientTask* task = new ClientTask{client, &ctx};
        HANDLE hThread = CreateThread(nullptr, 0, clientThreadEntry, task, 0, nullptr);
        if (hThread != nullptr) {
            CloseHandle(hThread);
        } else {
            handleClientConnection(client, &ctx);
            delete task;
        }
#else
        std::thread([client, &ctx]() {
            handleClientConnection(client, &ctx);
        }).detach();
#endif
    }

    CLOSE_SOCK(serverSock);
#ifdef _WIN32
    WSACleanup();
#endif
    return 0;
}
