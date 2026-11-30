<div align="center">

# 📡 AODV Routing Protocol Simulation (C++)

**Ad hoc On-Demand Distance Vector (AODV) Network Layer Simulator**  
*Built from scratch in Pure C++ with Step-by-Step Queue-Based Discrete Event Simulation*

[![Language](https://img.shields.io/badge/Language-C%2B%2B-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)](https://isocpp.org/)
[![Protocol](https://img.shields.io/badge/Protocol-AODV%20RFC%203561-3B82F6?style=for-the-badge)](https://datatracker.ietf.org/doc/html/rfc3561)
[![Course](https://img.shields.io/badge/Course-Programming%20for%20Cybersecurity-1E293B?style=for-the-badge)](https://github.com/ZiadMorsy5/AODV-Simulation)
[![Dependencies](https://img.shields.io/badge/Dependencies-None%20(STL%20Only)-22C55E?style=for-the-badge)](#)
[![Team](https://img.shields.io/badge/Team-16%20Contributors-F59E0B?style=for-the-badge)](#-project-team)

</div>

---

## 📖 Overview

This repository contains a modular, console-based C++ simulation of the **AODV (Ad hoc On-Demand Distance Vector)** routing protocol developed for **Programming for Cybersecurity**.

Unlike table-driven (proactive) protocols, AODV discovers routes **only on demand** using a `Request/Reply` cycle (`RREQ` / `RREP`), guarantees loop-free routing via **Destination Sequence Numbers**, and heals broken links dynamically using **Route Error (`RERR`)** propagation.

### ✨ Key Capabilities
- **Zero External Dependencies:** Written in pure standard C++ (`std::map`, `std::vector`, `std::set`, `std::queue`) — compiles cleanly on Windows, Linux, and macOS.
- **Step-by-Step Packet Engine:** Uses a FIFO `std::queue<QueuedMessage>` inside `Network` to simulate realistic hop-by-hop wireless broadcast and unicast delivery.
- **Full AODV Lifecycle:**
  - **Route Discovery (`RREQ`):** Broadcast flooding, duplicate packet suppression via `(OriginatorID, RequestID)` tracking, Reverse Route creation, and Destination-Only (`D-Flag`) support.
  - **Route Reply (`RREP`):** Unicast reply generation from both the **Destination Node** and fresh **Intermediate Nodes**, establishing Forward Routes along the return path.
  - **Data Forwarding (`DATA`):** Hop-by-hop unicast forwarding with automatic on-demand route discovery when no valid route exists.
  - **Route Maintenance (`RERR`):** Supports both **Immediate Link Break** and **Silent Link Break** detection, invalidating affected routes and triggering automatic recovery through backup paths.

---

## 🌐 Default Simulation Topology

The interactive demo simulates a 6-node diamond ad hoc topology to demonstrate primary path discovery, link failure (`B ✕ C`), and automatic route recovery via the backup path (`A → D → E → F`):

```text
          [ B ] ═══════════ [ C ]
         ╱                       ╲
        ╱   (Primary: 3 Hops)     ╲
  [ A ]                             [ F ]
        ╲   (Backup: 3 Hops)      ╱
         ╲                       ╱
          [ D ] ═══════════ [ E ]
```

---

## 🏗️ System Architecture

The codebase is architected into **4 decoupled layers**, enabling clean separation of concerns across core networking, route discovery, reply/data forwarding, and link maintenance:

```mermaid
flowchart TD
    Main["main.cpp<br/>Interactive Console & 6-Stage Demo"] --> Net["Network (.h / .cpp)<br/>Topology & FIFO Message Queue"]
    Net --> Node["Node (.h / .cpp)<br/>State, Neighbors & Seen RREQs"]
    Node --> RT["RoutingTable (.h / .cpp)<br/>Route Entries, Freshness & Invalidation"]
    Node --> Pkt["Packet.h<br/>RREQ, RREP, RERR, DATA & QueuedMessage"]

    subgraph Protocol["Modular AODV Protocol Implementations"]
        direction LR
        T2["Team 2: Route Discovery<br/>RREQ Init / Receive / Forward"]
        T3["Team 3: Reply & Data<br/>RREP Send / Receive / DATA"]
        T4["Team 4: Maintenance<br/>Link Failure & RERR"]
    end

    Node -.-> Protocol
```

---

## 📂 Project Structure & Modules

| Module | File(s) | Responsibility | Team |
| :--- | :--- | :--- | :---: |
| **Packets & Queue Wrapper** | `Packet.h` | Defines `DataPacket`, `RREQPacket`, `RREPPacket`, `RERRPacket`, and `QueuedMessage` | Team 1 |
| **Routing Table Logic** | `RoutingTable.h`, `RoutingTable.cpp` | Stores route entries, enforces sequence-number freshness, and invalidates broken routes | Team 1 |
| **Node Core & Neighbors** | `Node.h`, `Node.cpp` | Manages node state, direct neighbors, sequence numbers, and duplicate RREQ tracking | Team 1 |
| **Network & Event Queue** | `Network.h`, `Network.cpp` | Builds topology, queues broadcast/unicast messages, and runs step-by-step simulation | Team 1 |
| **RREQ Initiation** | `Node_RREQ_Init.cpp` | Creates and broadcasts new `RREQ` packets on demand | Team 2 |
| **RREQ Reception** | `Node_RREQ_Receive.cpp` | Drops duplicates, builds reverse routes, and checks destination/freshness rules | Team 2 |
| **RREQ Flooding** | `Node_RREQ_Forward.cpp` | Increments hop count and rebroadcasts `RREQ` across the network | Team 2 |
| **RREP Generation** | `Node_RREP_Send.cpp` | Generates unicast `RREP` packets from destinations or fresh intermediate nodes | Team 3 |
| **RREP Processing** | `Node_RREP_Receive.cpp` | Updates forward routes and relays `RREP` back toward the originator | Team
