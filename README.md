<div id="top" align="center">

<!-- Animated Cyber Wave Banner -->
<img width="100%" src="https://capsule-render.vercel.app/api?type=waving&color=0:0B1120,45:1D4ED8,100:06B6D4&height=230&section=header&text=AODV%20Simulation&fontSize=54&fontColor=F8FAFC&animation=fadeIn&fontAlignY=36&desc=Ad%20hoc%20On-Demand%20Distance%20Vector%20Routing%20Protocol&descAlignY=58&descSize=16&descColor=BAE6FD" alt="AODV Simulation Banner"/>

<!-- Animated Typing Subtitle -->
<a href="https://github.com/ZiadMorsy5/AODV-Simulation">
  <img src="https://readme-typing-svg.demolab.com?font=Fira+Code&weight=600&size=18&duration=3200&pause=1000&color=38BDF8&center=true&vCenter=true&width=720&lines=Pure+C%2B%2B+Network+Layer+Simulator+%E2%80%A2+Zero+Dependencies;RREQ+%E2%86%92+RREP+%E2%86%92+DATA+%E2%86%92+RERR+Auto-Healing+Lifecycle;Programming+for+Cybersecurity+%E2%80%A2+16-Member+Engineering+Team" alt="Typing SVG" />
</a>

<br/><br/>

<!-- Shield Badges -->
[![Language](https://img.shields.io/badge/C%2B%2B-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)](https://isocpp.org/)
[![Protocol](https://img.shields.io/badge/AODV-RFC%203561-0EA5E9?style=for-the-badge&logo=cisco&logoColor=white)](https://datatracker.ietf.org/doc/html/rfc3561)
[![Course](https://img.shields.io/badge/Programming%20for%20Cybersecurity-0F172A?style=for-the-badge&logo=hackthebox&logoColor=38BDF8)](https://github.com/ZiadMorsy5/AODV-Simulation)
[![STL Only](https://img.shields.io/badge/Dependencies-STL%20Only-10B981?style=for-the-badge&logo=cmake&logoColor=white)](#-quick-start)
[![Contributors](https://img.shields.io/badge/Team-16%20Members-F59E0B?style=for-the-badge&logo=github&logoColor=white)](#-project-team)

<br/>

<!-- Quick Navigation Bar -->
<h4>
  <a href="#-overview">Overview</a> •
  <a href="#-protocol-lifecycle">Protocol Flow</a> •
  <a href="#-network-topology">Topology</a> •
  <a href="#%EF%B8%8F-system-architecture">Architecture</a> •
  <a href="#-module-breakdown">Modules</a> •
  <a href="#-quick-start">Quick Start</a> •
  <a href="#-project-team">Team</a>
</h4>

</div>

---

## ⚡ Overview

> [!IMPORTANT]
> **AODV (Ad hoc On-Demand Distance Vector)** is a reactive routing protocol designed for wireless ad hoc networks (MANETs). Instead of maintaining full routing tables for every node continuously, routes are discovered **strictly on demand**, kept loop-free via **Destination Sequence Numbers**, and repaired automatically upon link failure.

Built from scratch in **Pure C++** for **Programming for Cybersecurity**, this simulator models every packet exchange step-by-step using a deterministic FIFO event queue — making it ideal for tracing routing table updates, control-plane overhead, and network resilience under link failures.

<br/>

<table>
  <tr>
    <td width="50%" valign="top">
      <h3>🔍 On-Demand Discovery (RREQ)</h3>
      Broadcast flooding across wireless neighbors with <code>(OriginatorID, RequestID)</code> duplicate suppression, automatic <b>Reverse Route</b> creation, and <b>D-Flag</b> (Destination-Only) control.
    </td>
    <td width="50%" valign="top">
      <h3>↩️ Unicast Reply (RREP)</h3>
      Loop-free reply generation from either the target destination or a fresh intermediate node, building valid <b>Forward Routes</b> hop-by-hop back to the originator.
    </td>
  </tr>
  <tr>
    <td width="50%" valign="top">
      <h3>📦 Hop-by-Hop Delivery (DATA)</h3>
      Forwards application payloads along active routes in the routing table, automatically triggering route discovery whenever a valid path is missing.
    </td>
    <td width="50%" valign="top">
      <h3>🛡️ Self-Healing Links (RERR)</h3>
      Handles both <b>Immediate</b> and <b>Silent Link Failures</b>, invalidates broken next-hop entries, propagates <code>RERR</code> upstream, and recovers via backup paths.
    </td>
  </tr>
</table>

---

## 🔄 Protocol Lifecycle

Below is the end-to-end packet exchange simulated by the engine — from initial discovery to link break recovery:

```mermaid
sequenceDiagram
    autonumber
    participant A as Node A (Origin)
    participant B as Node B
    participant C as Node C
    participant F as Node F (Dest)
    participant DE as Backup Path (D → E)

    rect rgb(15, 23, 42)
        Note over A,F: Phase 1 — Route Discovery & Data Delivery
        A->>B: RREQ (Broadcast)
        B->>C: RREQ (Hop+1, Reverse Route ← A)
        C->>F: RREQ (Hop+1, Reverse Route ← B)
        F-->>C: RREP (Unicast, DestSeq++)
        C-->>B: RREP (Forward Route → F)
        B-->>A: RREP (Forward Route → F)
        A->>F: DATA ("Hello F") via A → B → C → F
    end

    rect rgb(69, 10, 10)
        Note over B,C: Phase 2 — Link Break & Route Maintenance
        B--xC: ❌ Link B — C Disconnected
        B-->>A: RERR (Unreachable: F, Invalidate Route)
    end

    rect rgb(6, 78, 59)
        Note over A,DE: Phase 3 — Automatic Backup Recovery
        A->>DE: New RREQ (Broadcast)
        DE->>F: Forward RREQ → Return RREP
        A->>F: DATA Resumed via A → D → E → F ✅
    end
```

---

## 🌐 Network Topology

The built-in interactive demo runs on a **6-node symmetric diamond topology** engineered to test primary routing, link failure (`B ✕ C`), and seamless rerouting through the backup branch (`A → D → E → F`):

```text
                       ┌───────────────────────────┐
                       │    PRIMARY PATH (3 Hops)  │
                       └───────────────────────────┘
                           [ B ] ═══════════ [ C ]
                          ╱         ✕             ╲
                         ╱    (Link Failure Test)  ╲
                [ A ] ══╝                           ╚══ [ F ]
              (Origin)   ╲                         ╱   (Dest)
                          ╲                       ╱
                           [ D ] ═══════════ [ E ]
                       ┌───────────────────────────┐
                       │    BACKUP PATH (3 Hops)   │
                       └───────────────────────────┘
```

<details>
<summary><b>🖥️ Click to Preview Sample Console Execution Output</b></summary>

```text
--- Running Simulation Step-by-Step ---

[Step 1] A ---> B (RREQ)
   [RREQ Packet] Orig: A | ReqID: 1 | Dest: F | OrigSeq: 1 | DestSeq: 0 | Hops: 0 | D-Flag: False
[Step 2] A ---> D (RREQ)
   [RREQ Packet] Orig: A | ReqID: 1 | Dest: F | OrigSeq: 1 | DestSeq: 0 | Hops: 0 | D-Flag: False
...
[Step 8] F ---> C (RREP)
   [RREP Packet] Dest: F | DestSeq: 1 | Orig: A | Hops: 0 | Lifetime: 3000ms
...
+-------------------------------------------------------------+
| Routing Table for Node: A                                   |
+------------+------------+----------+----------+-------------+
| Dest       | Next Hop   | Hops     | Seq#     | Status      |
+------------+------------+----------+----------+-------------+
| F          | B          | 3        | 1        | Valid       |
+------------+------------+----------+----------+-------------+

[NETWORK] Link between B and C disconnected.
[NETWORK ERROR] Node B failed to forward DATA to C (Link Broken)!
[RERR Packet] Unreachable Dest: F | DestSeq: 2 | Reported By: B
```

</details>

---

## 🏗️ System Architecture

The project follows a **4-layer decoupled architecture** where core infrastructure (`Team 1`) exposes clean interfaces consumed independently by the protocol modules (`Teams 2, 3, 4`):

```mermaid
flowchart TD
    Main["🖥️ main.cpp<br/>Interactive Menu & 6-Stage Demo"]:::ui
    Net["🌐 Network (.h / .cpp)<br/>Topology Manager & FIFO Event Queue"]:::core
    Node["📡 Node (.h / .cpp)<br/>State, Neighbors & Seen RREQ Cache"]:::core
    RT["📋 RoutingTable (.h / .cpp)<br/>Freshness Rules & Route Invalidation"]:::core
    Pkt["✉️ Packet.h<br/>RREQ • RREP • RERR • DATA • QueuedMessage"]:::core

    Main --> Net
    Net --> Node
    Node --> RT
    Node --> Pkt

    subgraph Protocol["⚙️ Decoupled AODV Protocol Modules"]
        direction LR
        T2["🟦 Team 2: Discovery<br/>RREQ Init • Receive • Forward"]:::t2
        T3["🟨 Team 3: Reply & Data<br/>RREP Send • Receive • DATA"]:::t3
        T4["🟥 Team 4: Maintenance<br/>Link Failure • RERR Propagation"]:::t4
    end

    Node -.-> Protocol

    classDef ui fill:#0F172A,stroke:#38BDF8,stroke-width:2px,color:#F8FAFC;
    classDef core fill:#1E293B,stroke:#60A5FA,stroke-width:2px,color:#E2E8F0;
    classDef t2 fill:#064E3B,stroke:#34D399,stroke-width:2px,color:#ECFDF5;
    classDef t3 fill:#451A03,stroke:#FBBF24,stroke-width:2px,color:#FFFBEB;
    classDef t4 fill:#450A0A,stroke:#F87171,stroke-width:2px,color:#FEF2F2;
```

---

## 📂 Module Breakdown

| Layer | File(s) | Core Responsibility | Owner |
| :--- | :--- | :--- | :---: |
| **Packets** | `Packet.h` | Defines `DataPacket`, `RREQPacket`, `RREPPacket`, `RERRPacket`, and `QueuedMessage` | 🟦 Team 1 |
| **Routing Table** | `RoutingTable.h`, `RoutingTable.cpp` | Manages route entries, sequence-number freshness comparison, and next-hop invalidation | 🟦 Team 1 |
| **Node Core** | `Node.h`, `Node.cpp` | Stores node ID, sequence counters, direct neighbors, and `(OrigID, ReqID)` cache | 🟦 Team 1 |
| **Event Engine** | `Network.h`, `Network.cpp` | Manages topology links, broadcast/unicast queueing, and step-by-step execution | 🟦 Team 1 |
| **RREQ Init** | `Node_RREQ_Init.cpp` | Increments sequence/request counters and broadcasts new `RREQ` packets | 🟩 Team 2 |
| **RREQ Receive** | `Node_RREQ_Receive.cpp` | Drops duplicates, builds reverse routes, and evaluates destination/freshness checks | 🟩 Team 2 |
| **RREQ Forward** | `Node_RREQ_Forward.cpp` | Increments `hopCount` and rebroadcasts `RREQ` to direct neighbors | 🟩 Team 2 |
| **RREP Send** | `Node_RREP_Send.cpp` | Generates unicast `RREP` packets from destinations or fresh intermediate nodes | 🟨 Team 3 |
| **RREP Receive** | `Node_RREP_Receive.cpp` | Updates forward routes and relays `RREP` back along the reverse path | 🟨 Team 3 |
| **Data Engine** | `Node_Data.cpp` | Sends, forwards, and delivers `DATA` payloads hop-by-hop | 🟨 Team 3 |
| **Link Failure** | `Node_Maintenance_Fail.cpp` | Detects broken links, invalidates affected routes, and broadcasts `RERR` alerts | 🟥 Team 4 |
| **RERR Handler** | `Node_Maintenance_RERR.cpp` | Processes incoming `RERR` packets and propagates route invalidation upstream | 🟥 Team 4 |
| **Console App** | `main.cpp` | Interactive CLI simulator & full automated 6-stage protocol demonstration | 🟥 Team 4 |

<details>
<summary><b>📘 Click to View AODV Freshness & Routing Table Update Rules</b></summary>

A candidate route replaces an existing table entry if **any** of the following holds:
1. **No Existing Route:** The destination is not yet in the routing table.
2. **Invalid Old Route:** The stored route is marked `Invalid` and the new route is `Valid`.
3. **Fresher Sequence Number:** `newEntry.destSeqNum > currentEntry.destSeqNum`.
4. **Shorter Path (Tie-Breaker):** `newEntry.destSeqNum == currentEntry.destSeqNum` **and** `newEntry.hopCount < currentEntry.hopCount`.

</details>

---

## 🚀 Quick Start

> [!TIP]
> No external libraries or build tools are required — any standard `g++` compiler (MinGW on Windows, GCC on Linux, Clang on macOS) compiles the entire simulator in a single command.

### 1. Clone the Repository
```bash
git clone [https://github.com/ZiadMorsy5/AODV-Simulation.git](https://github.com/ZiadMorsy5/AODV-Simulation.git)
cd AODV-Simulation
```

### 2. Compile & Run Full Simulator

**Windows (PowerShell):**
```powershell
g++ -std=c++17 *.cpp -o aodv_sim.exe
.\aodv_sim.exe
```

**Linux / macOS / Git Bash:**
```bash
g++ -std=c++17 *.cpp -o aodv_sim && ./aodv_sim
```

### 3. Unit-Test an Individual Module
```powershell
g++ -std=c++17 RoutingTable.cpp Node.cpp Network.cpp YourModule.cpp test_yourmodule.cpp -o test.exe
.\test.exe
```

---

## 👥 Project Team

<div align="center">
  <b>🎯 Project Coordinator & Overall Team Lead</b><br/>
  <a href="https://github.com/ZiadMorsy5">
    <img src="https://img.shields.io/badge/Ziad%20Morsy-Project%20Lead%20%26%20Coordinator-0EA5E9?style=for-the-badge&logo=github&logoColor=white" alt="Ziad Morsy"/>
  </a>
</div>

<br/>

<table>
  <tr>
    <td width="50%" valign="top">
      <h3>🟦 Team 1 — Core & Network Engine</h3>
      <b>⭐ Group Leader (LG):</b> Nader Sabry<br/>
      • Noureddine<br/>
      • Hagar Hassan<br/>
      • Menna
    </td>
    <td width="50%" valign="top">
      <h3>🟩 Team 2 — Route Discovery (RREQ)</h3>
      <b>⭐ Group Leader (LG):</b> Nourhan Reda<br/>
      • Khaled Abdelgalil<br/>
      • Mariam Abdelaal<br/>
      • Malak Ahmed
    </td>
  </tr>
  <tr>
    <td width="50%" valign="top">
      <h3>🟨 Team 3 — Reply & Data (RREP / DATA)</h3>
      <b>⭐ Group Leader (LG):</b> Mostafa Ali<br/>
      • Amr Ali<br/>
      • Ziad Ahmed<br/>
      • Khaled Mohamed
    </td>
    <td width="50%" valign="top">
      <h3>🟥 Team 4 — Maintenance & Integration</h3>
      <b>⭐ Group Leader (LG):</b> Ziad Morsy<br/>
      • Seif Ahmed<br/>
      • Ziad Tarek<br/>
      • Mamdouh Khaled
    </td>
  </tr>
</table>

---

## 📚 Academic Deliverables

- **Modular C++ Codebase:** Clean separation of headers and implementations across all AODV packet types.
- **Algorithms & Flowcharts:** Step-by-step protocol logic paired with Mermaid flowcharts for every module.
- **Technical Documentation:** Complete report backed by unit-test verification and console execution logs.
- **Walkthrough Presentation:** Full architectural breakdown and live simulation demonstration.

---

<div align="center">

<a href="#top">⬆️ Back to Top</a>

<img width="100%" src="https://capsule-render.vercel.app/api?type=waving&color=0:06B6D4,55:1D4ED8,100:0B1120&height=110&section=footer" alt="Footer Wave"/>

</div>
