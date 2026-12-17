<div id="top" align="center">
 
<!-- Custom Animated Cyber Hero Banner -->
<a href="#_"><img src="./assets/hero-banner.svg" alt="AODV Simulation Animated Banner" width="100%"/></a>

<br/>

<!-- Animated Typing Tagline -->
<a href="#_"><img src="https://readme-typing-svg.demolab.com?font=Fira+Code&weight=600&size=17&duration=3000&pause=900&color=38BDF8&center=true&vCenter=true&width=760&lines=Zero+External+Dependencies+%E2%80%A2+Pure+Standard+C%2B%2B;RREQ+%E2%86%92+RREP+%E2%86%92+DATA+%E2%86%92+RERR+Self-Healing+Routing+Engine;White+Wolf+Team+%E2%80%A2+Programming+for+Cybersecurity" alt="Typing SVG" /></a>

<br/><br/>

<!-- Primary Interactive Simulator CTA -->
<a href="https://ziadmorsy5.github.io/AODV-Simulation/" target="_blank">
  <img src="https://img.shields.io/badge/%F0%9F%9A%80%20LAUNCH%20INTERACTIVE%20SIMULATOR-LIVE%20WEB%20DEMO-0EA5E9?style=for-the-badge&logo=vercel&logoColor=white" alt="Launch Live Interactive Simulator"/>
</a>

<br/><br/>

<!-- Core Badges -->
[![Language](https://img.shields.io/badge/C%2B%2B-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)](https://isocpp.org/)
[![Protocol](https://img.shields.io/badge/AODV-RFC%203561-0EA5E9?style=for-the-badge&logo=cisco&logoColor=white)](https://datatracker.ietf.org/doc/html/rfc3561)
[![Course](https://img.shields.io/badge/Programming%20for%20Cybersecurity-0F172A?style=for-the-badge&logo=hackthebox&logoColor=38BDF8)](https://github.com/ZiadMorsy5/AODV-Simulation)
[![STL Only](https://img.shields.io/badge/Dependencies-STL%20Only-10B981?style=for-the-badge&logo=cmake&logoColor=white)](#-quick-start)
[![Team](https://img.shields.io/badge/Team-White%20Wolf-F59E0B?style=for-the-badge&logo=github&logoColor=white)](#-project-team)
[![License: MIT](https://img.shields.io/badge/License-MIT-A855F7?style=for-the-badge&logo=opensourceinitiative&logoColor=white)](./LICENSE)

<br/>

<!-- Quick Navigation -->
<h4>
  <a href="#-live-protocol-simulation">Live Visualizer</a> •
  <a href="#-console-execution-preview">Terminal</a> •
  <a href="#-overview">Overview</a> •
  <a href="#-protocol-lifecycle">Protocol Flow</a> •
  <a href="#%EF%B8%8F-system-architecture">Architecture</a> •
  <a href="#-module-breakdown">Modules</a> •
  <a href="#-quick-start">Quick Start</a> •
  <a href="#-project-team">Team</a>
</h4>

</div>

<a href="#_"><img src="./assets/divider.svg" width="100%" alt="divider"/></a>

## 🌐 Live Protocol Simulation

Watch the **6-node diamond ad hoc topology** cycle through primary delivery (`A → B → C → F`), link failure detection (`B ✕ C` + `RERR`), and automatic backup rerouting (`A → D → E → F`) — or **[try breaking the link yourself in the Live Interactive Web Simulator ↗](https://ziadmorsy5.github.io/AODV-Simulation/)**:

<div align="center">
  <a href="#_"><img src="./assets/topology-animated.svg" alt="Live Animated AODV Topology" width="100%"/></a>
</div>

<a href="#_"><img src="./assets/divider.svg" width="100%" alt="divider"/></a>

## 🖥️ Console Execution Preview

Live playback of compiling and executing the C++ simulation engine step-by-step:

<div align="center">
  <a href="#_"><img src="./assets/terminal-animated.svg" alt="Animated AODV Console Terminal" width="100%"/></a>
</div>

<a href="#_"><img src="./assets/divider.svg" width="100%" alt="divider"/></a>

## ⚡ Overview

> [!IMPORTANT]
> **AODV (Ad hoc On-Demand Distance Vector)** is a reactive routing protocol for wireless ad hoc networks (MANETs). Routes are discovered **strictly on demand**, kept loop-free via **Destination Sequence Numbers**, and healed automatically upon link failure.

Built from scratch in **Pure C++** for **Programming for Cybersecurity**, this simulator executes packet exchanges hop-by-hop via a deterministic FIFO queue — enabling full inspection of routing tables, control packets, and link-failure recovery.

<div align="center">
  <a href="#_"><img src="./assets/features-animated.svg" alt="AODV Core Capabilities" width="100%"/></a>
</div>

<a href="#_"><img src="./assets/divider.svg" width="100%" alt="divider"/></a>

## 🔄 Protocol Lifecycle

<div align="center">
  <a href="#_"><img src="./assets/lifecycle-animated.svg" alt="Animated AODV Protocol Lifecycle" width="100%"/></a>
</div>

<a href="#_"><img src="./assets/divider.svg" width="100%" alt="divider"/></a>

## 🏗️ System Architecture

<div align="center">
  <a href="#_"><img src="./assets/architecture-animated.svg" alt="AODV System Architecture" width="100%"/></a>
</div>

<a href="#_"><img src="./assets/divider.svg" width="100%" alt="divider"/></a>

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

<a href="#_"><img src="./assets/divider.svg" width="100%" alt="divider"/></a>

## 🚀 Quick Start

> [!TIP]
> No external libraries or build tools are required — any standard `g++` compiler compiles the entire simulator in a single command.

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

<a href="#_"><img src="./assets/divider.svg" width="100%" alt="divider"/></a>

## 👥 Project Team

<div align="center">
  <a href="#_"><img src="./assets/team-animated.svg" alt="AODV Project Team" width="100%"/></a>
</div>

<br/>

<div align="center">
  <a href="https://github.com/ZiadMorsy5" target="_blank" rel="noopener noreferrer">
    <img src="https://img.shields.io/badge/Ziad%20Morsy-Lead%20%26%20Coordinator-0EA5E9?style=for-the-badge&logo=github&logoColor=white" alt="Ziad Morsy GitHub"/>
  </a>
</div>

<br/>

<div align="center">

### 🔗 Team GitHub Profiles

<p>
  <b>🟦 Team 1 — Core &amp; Network Engine</b><br/>
  <a href="#_" target="_blank" rel="noopener noreferrer"><img src="https://img.shields.io/badge/Nader%20Sabry-LG-0EA5E9?style=flat-square&logo=github&logoColor=white" alt="Nader Sabry"/></a>
  <a href="#_" target="_blank" rel="noopener noreferrer"><img src="https://img.shields.io/badge/Noureddine-Core-0F172A?style=flat-square&logo=github&logoColor=38BDF8" alt="Noureddine"/></a>
  <a href="https://github.com/hagar-17" target="_blank" rel="noopener noreferrer"><img src="https://img.shields.io/badge/Hagar%20Hassan-Core-0F172A?style=flat-square&logo=github&logoColor=38BDF8" alt="Hagar Hassan"/></a>
  <a href="https://github.com/mennaharbyy1-byte" target="_blank" rel="noopener noreferrer"><img src="https://img.shields.io/badge/Menna-Core-0F172A?style=flat-square&logo=github&logoColor=38BDF8" alt="Menna"/></a>
</p>

<p>
  <b>🟩 Team 2 — Route Discovery (RREQ)</b><br/>
  <a href="https://github.com/nourhan919" target="_blank" rel="noopener noreferrer"><img src="https://img.shields.io/badge/Nourhan%20Reda-LG-10B981?style=flat-square&logo=github&logoColor=white" alt="Nourhan Reda"/></a>
  <a href="https://github.com/khaled42x" target="_blank" rel="noopener noreferrer"><img src="https://img.shields.io/badge/Khaled%20Abdelgalil-RREQ-0F172A?style=flat-square&logo=github&logoColor=34D399" alt="Khaled Abdelgalil"/></a>
  <a href="#_" target="_blank" rel="noopener noreferrer"><img src="https://img.shields.io/badge/Mariam%20Abdelaal-RREQ-0F172A?style=flat-square&logo=github&logoColor=34D399" alt="Mariam Abdelaal"/></a>
  <a href="#_" target="_blank" rel="noopener noreferrer"><img src="https://img.shields.io/badge/Malak%20Ahmed-RREQ-0F172A?style=flat-square&logo=github&logoColor=34D399" alt="Malak Ahmed"/></a>
</p>

<p>
  <b>🟨 Team 3 — Reply &amp; Data (RREP / DATA)</b><br/>
  <a href="#_" target="_blank" rel="noopener noreferrer"><img src="https://img.shields.io/badge/Mostafa%20Ali-LG-F59E0B?style=flat-square&logo=github&logoColor=white" alt="Mostafa Ali"/></a>
  <a href="#_" target="_blank" rel="noopener noreferrer"><img src="https://img.shields.io/badge/Amr%20Ali-RREP%2FDATA-0F172A?style=flat-square&logo=github&logoColor=FBBF24" alt="Amr Ali"/></a>
  <a href="https://github.com/zyiadelkomando-del" target="_blank" rel="noopener noreferrer"><img src="https://img.shields.io/badge/Ziad%20Ahmed-RREP%2FDATA-0F172A?style=flat-square&logo=github&logoColor=FBBF24" alt="Ziad Ahmed"/></a>
  <a href="#_" target="_blank" rel="noopener noreferrer"><img src="https://img.shields.io/badge/Khaled%20Mohamed-RREP%2FDATA-0F172A?style=flat-square&logo=github&logoColor=FBBF24" alt="Khaled Mohamed"/></a>
</p>

<p>
  <b>🟥 Team 4 — Maintenance &amp; Integration</b><br/>
  <a href="https://github.com/ZiadMorsy5" target="_blank" rel="noopener noreferrer"><img src="https://img.shields.io/badge/Ziad%20Morsy-LG%20%26%20Lead-EF4444?style=flat-square&logo=github&logoColor=white" alt="Ziad Morsy"/></a>
  <a href="#_" target="_blank" rel="noopener noreferrer"><img src="https://img.shields.io/badge/Seif%20Ahmed-RERR-0F172A?style=flat-square&logo=github&logoColor=F87171" alt="Seif Ahmed"/></a>
  <a href="https://github.com/ZOKSHTAREK" target="_blank" rel="noopener noreferrer"><img src="https://img.shields.io/badge/Ziad%20Tarek-RERR-0F172A?style=flat-square&logo=github&logoColor=F87171" alt="Ziad Tarek"/></a>
  <a href="#_" target="_blank" rel="noopener noreferrer"><img src="https://img.shields.io/badge/Mamdouh%20Khaled-CLI-0F172A?style=flat-square&logo=github&logoColor=F87171" alt="Mamdouh Khaled"/></a>
</p>

</div>

<a href="#_"><img src="./assets/divider.svg" width="100%" alt="divider"/></a>

## 📚 Academic Deliverables

- **Modular C++ Codebase:** Clean separation of headers and implementations across all AODV packet types.
- **Algorithms & Flowcharts:** Step-by-step protocol logic paired with Mermaid flowcharts for every module.
- **Technical Documentation:** Complete report backed by unit-test verification and console execution logs.
- **Walkthrough Presentation:** Full architectural breakdown and live simulation demonstration.

<br/>

<div align="center">

<a href="#top">
  <img src="https://img.shields.io/badge/%E2%AC%86%EF%B8%8F%20Back%20to%20Top-0F172A?style=for-the-badge&logo=githubactions&logoColor=38BDF8" alt="Back to Top"/>
</a>

<br/><br/>

<a href="#_"><img src="./assets/footer-animated.svg" alt="AODV Footer" width="100%"/></a>

</div>
