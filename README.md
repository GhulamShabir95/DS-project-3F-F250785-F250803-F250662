# MayDay-404 — Real-Time Console Aviation Simulator

**Course:** CL2001 – Data Structures (BCS-3F, Fall 2026)

**Institution:** National University of Computer and Emerging Sciences (FAST-NUCES), Faisalabad-Chiniot Campus

**Repository:** <https://github.com/GhulamShabir95/DS-project-3F-F250785-F250803-F250662>

## 1. Overview

**MayDay-404** is a single-player, menu-driven console Air Traffic Control (ATC) simulator set in the fictional island airspace of **BitLand**. As the Chief Routing Officer (CRO) for BlackBox Airlines, you manage routine arrivals, medical evacuations, low-fuel emergencies, hijackings, cyber intrusions, radar-silent missing aircraft, and hostile NullAir military incursions across a **30-tick crisis window** (15 simulated minutes at 30 seconds per tick).

Every core system in MayDay-404 is built **from scratch in C++ without Standard Template Library (STL) containers**, integrating 11 distinct modules and custom data structures into a cohesive real-time simulation engine.

## 2. Team Members & Module Allocation

| Team Member | Roll Number | Assigned Modules | Core Responsibilities |
| :--- | :--- | :--- | :--- |
| **Ghulam Shabir** | `25F-0785` | Modules 1, 2, 3, & 11 | Custom `word` string class, Aircraft & Crew Singly-Linked Registry, 101-Bucket Linear-Probing Hash Table, FIFO Landing Queue & Dual-Key Emergency Min-Heap, Doubly-Linked Command Log & LIFO Undo Stack, File I/O & Sorted Leaderboard |
| **Ahmad Mujtaba** | `25F-0803` | Modules 4, 5, & 7 | Lexicographical BST Flight Manifest & Prefix Search, Self-Balancing AVL Flight Index (LL/RR/LR/RL Rotations), Custom Circular Queue & Linked Stack, BFS Radar Sweep, DFS Sector Reachability & Missing Flight Localization |
| **M. Saad** | `25F-0662` | Modules 6, 8, 9, & 10 | Dual-Representation Weighted Airspace Graph (Adjacency List + 2D Matrix), Dijkstra's Shortest-Path Intercept Routing with Distance Min-Heap, Prim's Minimum Radar Coverage MST with Cut-Edge Verification, & Real-Time 30-Tick Game Engine |

## 3. Data Structures & Algorithms Implemented

| Module | Class(es) | Custom Data Structure / Algorithm | Purpose in MayDay-404 |
| :--- | :--- | :--- | :--- |
| **Foundation** | `word` | Dynamic `char*` buffer (`new[]` / `delete[]`) | STL-free string manipulation, slicing, trimming, and pipe parsing |
| **Module 1** | `registration`, `flighthash` | Singly-Linked List + Open-Addressed Hash Table (`size = 101`, linear probing, tombstones) | Primary memory ownership of active flights/crew and $O(1)$ callsign lookup |
| **Module 2** | `emergencylanding` | Linked FIFO Queue + Dynamic Array Binary Min-Heap | Routine landing queue and priority-based emergency dispatch (`urgency`, `arrivaltick`) |
| **Module 3** | `commandhistory` | Doubly-Linked List + Linked LIFO Stack | Reverse-chronological command audit log and single-turn state rollback (`Undo`) |
| **Module 4** | `bstflight` | Recursive Binary Search Tree | Alphabetical in-order flight manifest and callsign prefix filtering |
| **Module 5** | `avlflight` | Height-Balanced AVL Tree (`rotateleft`, `rotateright`) | Guarantees $O(\log n)$ search depth under sorted callsign arrivals |
| **Module 6** | `spacegraph` | Linked Adjacency List + Dynamic 2D Adjacency Matrix | Models 7 sectors, 4 runways, and 11 weighted corridors (seconds) |
| **Module 7** | `radarsweep`, `intqueue`, `intstack` | Breadth-First Search (BFS) & Depth-First Search (DFS) | Level-order radar sweeps, 2-hop checks, reachability, and missing flight search |
| **Module 8** | `routefinder`, `distanceheap` | Dijkstra's Shortest Path + Custom Distance Min-Heap | Computes fastest corridor sequence and total travel time to target runways |
| **Module 9** | `radarmst` | Prim's Minimum Spanning Tree + Cut-Edge Connectivity Check | Finds minimum-cost radar coverage (`450 s`) and proves disconnection on edge removal |
| **Module 10** | `gameengine` | Integrated State Machine & Tick Loop | Executes flight hops, fuel burn, cascading crisis timers, and credibility scoring |
| **Module 11** | `leaderboard` | File Stream Parsers + Multi-Criteria Insertion Sort | Loads external `.txt` configs and persists ranked `WIN`/`LOSE` session records |

## 4. Repository Structure

```text
DS-project-3F-F250785-F250803-F250662/
├── Source.cpp          # Complete STL-free C++ source code (Modules 1–11)
├── rules.txt           # Simulation rules (max_ticks, start_credibility, actions_per_turn)
├── airspace.txt        # Sectors, emergency/normal runways, and weighted corridors
├── crew.txt            # Pilot, co-pilot, and cabin crew assignments
├── flights.txt         # Initial active aircraft spawned at Tick 0
├── scenario.txt        # Scheduled mid-game emergencies, missing flights, and war events
├── gamemenu.txt        # Interactive 24-command CRO console menu
├── about.txt           # Simulation summary and team credits
├── leaderboard.txt     # Persistent CRO score history (auto-created/updated on game end)
└── README.md           # Project documentation, build instructions, and known limitations
```

## 5. Build & Run Instructions

### Prerequisites

* A C++ compiler supporting C++11 or later (`g++` via MinGW/GCC, Clang, or **Microsoft Visual Studio C++**).
* All `.txt` configuration files (`rules.txt`, `airspace.txt`, `crew.txt`, `flights.txt`, `scenario.txt`, `gamemenu.txt`, `about.txt`) placed in the **same working directory** as the compiled executable.

### Option A: Compile & Run via Command Line (`g++`)

```bash
# Clone the repository
git clone https://github.com/GhulamShabir95/DS-project-3F-F250785-F250803-F250662.git
cd DS-project-3F-F250785-F250803-F250662

# Compile Source.cpp
g++ -std=c++11 -O2 Source.cpp -o mayday

# Run the simulator
./mayday        # On Linux/macOS
mayday.exe      # On Windows
```

### Option B: Compile & Run in Microsoft Visual Studio

1. Create a new **Empty C++ Project** in Visual Studio and add `Source.cpp` to **Source Files**.
2. Copy all `.txt` files into the project's working directory (the folder containing the `.vcxproj` file, or verify under **Project Properties → Debugging → Working Directory**).
3. Build and run using **Ctrl + F5** (`Start Without Debugging`).

## 6. Gameplay Rules & Controls

* **Turn Budget:** Each turn represents **1 tick (30 simulated seconds)** and grants **2 tactical actions**. Inspection commands (`[13]`–`[16]`, `[22]`) are free and do not consume actions.
* **Credibility System:** Starts at **100** (capped at **200**).
  * **Gains:** Safe Landing (`+2`), Cyber Countered (`+15`), Hijack Countered (`+20`), Missing Flight Located (`+20`), War Hostile Intercepted/Cleared (`+30`).
  * **Penalties:** Invalid Command/Input (`-5`, or `-10` when Control Tower is degraded), Emergency Landing on Non-Emergency Runway (`-10`), Failed Cyber (`-15`), Failed Hijack/Casualty (`-20`), Aircraft Crash (`-50`).
* **Victory Condition:** Survive all **30 ticks** with credibility above `0` and zero crashes, successful hijacks, cyber breaches, or war failures.
* **Defeat Conditions:** Any aircraft crash, unresolved hijack, cyber breach, war failure, Restricted Zone breach by a missing flight, or credibility reaching `0`.

## 7. Known Limitations

1. **Fixed Capacity Bounds in Static Graph & Hash Tables:** `spacegraph` allocates a fixed maximum of `30` vertices, `flighthash` uses a fixed prime table of `101` buckets without dynamic rehashing, and `route` caps reconstructed paths at `50` hops.
2. **Single-Turn Undo Stack Scope:** The LIFO recovery stack in `commandhistory` is cleared when advancing the simulation clock (`End Turn`), restricting command rollbacks to the current active turn and excluding irreversible actions such as aircraft registration or completed landings.
3. **Discrete Hop Movement & Uniform Fuel Consumption:** Aircraft advance one graph edge per tick regardless of corridor length in seconds, and fuel decrements uniformly by `1` unit per tick across all aircraft classes.
4. **Synchronous Console Input:** Standard `cin` input blocks execution until the CRO enters a command, meaning simulated time progresses in discrete turn steps rather than an asynchronous background wall-clock timer.
