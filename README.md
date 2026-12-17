# CampusRoute — Smart Campus Navigation System

![Language](https://img.shields.io/badge/Language-C%2B%2B17-blue)
![GUI](https://img.shields.io/badge/GUI-Qt%206%20Widgets-41CD52)
![Build](https://img.shields.io/badge/Build-CMake%20%2B%20Ninja-064F8C)
![Platform](https://img.shields.io/badge/Platform-Windows-lightgrey)
![License](https://img.shields.io/badge/License-MIT-green)

**CampusRoute** is a desktop-based campus navigation application developed in **C++17** with a **Qt 6 Widgets** graphical user interface. Its main purpose is to help students, teachers, university staff, and visitors find routes between locations inside a campus.

The campus is modelled as a weighted graph: buildings and facilities are represented as vertices, while walkways between them are represented as weighted edges. Users can choose a starting point and destination, then compare three graph traversal/routing algorithms — **Dijkstra, Breadth-First Search (BFS), and Depth-First Search (DFS)**. The selected route is shown on a schematic campus map with route information.

Alongside navigation, CampusRoute includes a campus directory, location and pathway management, route history, a simulated emergency-priority manager, and a circular shuttle-stop simulation. These additional modules demonstrate how different data structures can be applied to practical campus-related tasks.

> **Project scope:** This is an educational DSA project. The included campus layout and distances are illustrative sample data, not surveyed campus measurements or GPS coordinates. Emergency handling and shuttle movement are simulations; the application does not contact emergency services, track real vehicles, or provide live GPS navigation.

---

## Table of Contents

- [Purpose and Target Users](#purpose-and-target-users)
- [Main Features](#main-features)
- [How the System Works](#how-the-system-works)
- [Technology Stack](#technology-stack)
- [Data Structures and Algorithms](#data-structures-and-algorithms)
- [Algorithm Comparison](#algorithm-comparison)
- [Project Architecture](#project-architecture)
- [Project Structure](#project-structure)
- [Screenshots](#screenshots)
- [Getting Started on Windows](#getting-started-on-windows)
- [Build and Run](#build-and-run)
- [Running the Core Tests](#running-the-core-tests)
- [Data Files and Persistence](#data-files-and-persistence)
- [Complexity Analysis](#complexity-analysis)
- [Limitations and Future Improvements](#limitations-and-future-improvements)
- [Academic Purpose](#academic-purpose)
- [License](#license)

---

## Purpose and Target Users

CampusRoute is designed for people who need to find or manage locations within a university campus.

| Target user | How CampusRoute helps |
|---|---|
| **Students** | Find a route from a known location to a classroom, laboratory, library, cafeteria, or other facility. |
| **New students** | Explore the campus layout and locate unfamiliar buildings. |
| **Visitors and guests** | Look up a campus facility and identify a route to it. |
| **Teachers and university staff** | Find routes between departments, offices, and shared facilities. |
| **Campus administration (demonstration module)** | Review simulated emergency requests in severity-priority order. |

The **primary goal is campus route finding**. The directory, location editor, pathway editor, and route-history features support that goal. Emergency and shuttle features are additional demonstrations of DSA concepts, not the main purpose of the application.

## Main Features

### 1. Campus Navigation and Route Finding

- Select a starting location and destination from the campus location list.
- Choose Dijkstra, BFS, or DFS to calculate a route.
- View the selected path highlighted on the schematic map.
- Review the route sequence, total pathway distance (where applicable), and number of visited locations.
- Use the undo-route feature to restore the previous route selection when available.

### 2. Interactive Campus Map

- Displays campus locations as labelled points using their stored schematic `x` and `y` positions.
- Displays pathway connections between locations.
- Highlights the route returned by the selected algorithm.
- Uses sample map coordinates for visualisation; these are not latitude/longitude values.

### 3. Location Management

- Add campus locations with a unique ID, name, category, and map position.
- View the current locations in a table.
- Delete a selected location; its associated pathways are removed from the graph as well.
- Save changes to the project's text data files.

### 4. Pathway Management

- Connect two existing campus locations by adding a pathway and its distance in metres.
- Remove a selected pathway.
- Pathways are currently treated as **bidirectional** in the application.
- The distance value is used as the edge weight by Dijkstra's algorithm.

### 5. Campus Directory

- Search for a campus location by its exact name.
- Display the matching location's ID, category, and schematic map position.
- Uses a custom hash-table index for name lookup. The current interface expects an exact name rather than a partial text search.

### 6. Emergency Priority Manager (Simulation)

This module demonstrates how a priority queue can be used when several requests need to be considered in urgency order.

1. Select the campus location where the simulated incident is reported.
2. Select a severity level from **1 (Routine)** to **5 (Critical)**.
3. Enter a short description and add the request.
4. The request is inserted into a custom max-priority binary heap.
5. Select **Dispatch highest-priority request** to remove and display the pending request with the highest severity.

Higher-severity requests are selected first. If two requests have the same severity, the earlier request is handled first. This is only an in-app queue simulation: it does **not** notify security, call an ambulance, assign responders, or contact an external service.

### 7. Shuttle Stop Simulation

- Uses a list of campus locations as shuttle stops.
- Select **Move to next shuttle stop** to advance the current stop.
- The stops are stored in a circular linked list. After the last stop, the next step returns to the first stop.

This feature demonstrates cyclic movement through a fixed sequence. It does not use GPS, show live vehicle locations, calculate arrival times, or manage real shuttle services.

### 8. Navigation History and Undo

- Stores route selections with a timestamp, chosen algorithm, route sequence, and distance.
- Displays previous navigation selections in the History tab.
- Uses a custom doubly linked list for route history.
- Uses a custom linked stack to support undoing the last route selection.

### 9. DSA Analytics

The DSA Analytics tab provides an in-application explanation of the data structures and algorithms demonstrated by the project and their expected time complexities.

---

## How the System Works

### Campus Network Model

CampusRoute represents the campus as a **weighted graph**:

- **Vertex (node):** a campus building or facility, such as Main Gate, Library, or Academic Block.
- **Edge:** a pathway connecting two locations.
- **Edge weight:** the illustrative pathway distance in metres.

For example, a user may request a route from `Main Gate` to `Library`. The application looks up both locations in the graph, runs the selected algorithm, and returns the route. The map widget then draws the route over the campus layout.

### Typical Navigation Workflow

1. Open the **Navigation** tab.
2. Select the **Start Location**.
3. Select the **Destination**.
4. Choose **Dijkstra**, **BFS**, or **DFS**.
5. Click **Find Route**.
6. Review the highlighted map path and the route details.

Choose **Dijkstra** when the goal is minimum total distance. Choose **BFS** to demonstrate a path with the fewest edges. Choose **DFS** to observe depth-first graph exploration; it does not promise the shortest route.

### How the Supporting Modules Fit In

The other tabs manage the data used by navigation or demonstrate related data-structure applications:

- **Locations** and **Pathways** let the user maintain the graph.
- **Directory** provides indexed lookup of a location by name.
- **History** records navigation activity and supports route undo.
- **Emergency** demonstrates severity-based request processing.
- **Shuttle** demonstrates a repeating sequence of stops.
- **DSA Analytics** summarises the underlying DSA concepts.

---

## Technology Stack

| Technology | Purpose |
|---|---|
| **C++17** | Main programming language used for the application, graph logic, custom data structures, and algorithms. |
| **Qt 6 Widgets** | Desktop graphical user interface: tabs, forms, buttons, tables, dialogs, and the campus map widget. |
| **CMake** | Project configuration and build management. |
| **Ninja** | Fast build-system generator used in the recommended Windows setup. |
| **GCC (MSYS2 UCRT64)** | C++ compiler used in the recommended Windows toolchain. |
| **Standard C++ Library** | Supporting utilities and containers where appropriate, alongside the custom DSA implementations. |
| **Text files** | Local storage for campus locations and pathway data. |

There is no web server, cloud database, external mapping API, or live GPS service in the current version. The application is a local desktop program.

---

## Data Structures and Algorithms

A major objective of CampusRoute is to implement core Data Structures and Algorithms and demonstrate their use in one integrated application.

| DSA concept | Where it is used | Why it is used |
|---|---|---|
| **Graph (adjacency list)** | Campus network | Represents campus locations and their connected pathways. |
| **Singly linked list** | Graph adjacency lists | Stores each location's neighbouring locations and edge weights. |
| **Queue** | BFS traversal | Processes vertices in first-in, first-out order. |
| **Recursion** | DFS and tree operations | Explores a graph path recursively and supports recursive tree logic. |
| **Binary min-heap** | Dijkstra's algorithm | Efficiently selects the unprocessed location with the smallest tentative distance. |
| **Priority queue / max-heap** | Emergency manager | Selects the request with the highest severity first. |
| **Circular linked list** | Shuttle module | Repeats the stop sequence by linking the last stop back to the first. |
| **Doubly linked list** | Navigation history | Maintains route-history entries with links in both directions. |
| **Linked stack** | Undo route | Supports last-in, first-out route undo behaviour. |
| **Binary search tree (BST)** | Location ID index | Supports lookup of locations by ID. |
| **Hash table** | Directory name index | Supports average constant-time exact-name lookup. |
| **Merge sort** | Sorting locations | Sorts location names for ordered display. |
| **File handling** | Campus repository | Loads and saves campus locations and pathway connections. |
| **Pointers and dynamic memory** | Custom linked structures | Create and release linked nodes dynamically. |

The custom data-structure implementations are available in `include/dsa/`.

## Algorithm Comparison

### Breadth-First Search (BFS)

BFS explores the graph level by level. It checks immediate neighbours before moving farther away and uses a FIFO queue to manage the exploration frontier.

- **What it demonstrates:** graph traversal and finding a path with the fewest pathway edges.
- **Important:** when pathways have different distances, the BFS route is not necessarily the shortest physical route.
- **Time complexity:** `O(V + E)` with an adjacency-list graph.

### Depth-First Search (DFS)

DFS follows one branch as far as possible and backtracks when it reaches a dead end. CampusRoute uses recursive DFS.

- **What it demonstrates:** depth-first graph exploration and reachability.
- **Important:** the first route found depends on neighbour order and is not guaranteed to be shortest.
- **Time complexity:** `O(V + E)` with an adjacency-list graph.

### Dijkstra's Shortest-Path Algorithm

Dijkstra maintains the best-known distance from the starting location. It repeatedly processes the unvisited location with the smallest tentative distance and relaxes the distances to its neighbours. CampusRoute uses a custom binary min-heap for this selection.

- **What it finds:** a route with the minimum total sum of pathway weights.
- **Requirement:** all edge weights must be non-negative.
- **Time complexity:** `O((V + E) log V)` with an adjacency list and binary heap.

---

## Project Architecture

The application is organised into three main layers:

```text
                 Qt 6 Widgets GUI
  Navigation | Locations | Pathways | Directory
  Emergency  | Shuttle   | History  | DSA Analytics
                         |
                         v
                 C++ Application Core
    CampusGraph | CampusRepository | EmergencyManager
                    ShuttleManager
                         |
                         v
               Custom DSA Implementations
 Graph | Linked Lists | Queue | Stack | Binary Heaps
       BST | Hash Table | Sorting Algorithms
                         |
                         v
                 Local Text Data Files
                 locations.txt / paths.txt
```

### Main Core Components

- **CampusGraph:** stores locations and weighted pathway connections, maintains indexes, and provides BFS, DFS, and Dijkstra route operations.
- **CampusRepository:** loads and saves campus network information from the `data/` directory.
- **EmergencyManager:** adds, prioritises, lists, and dispatches simulated emergency requests.
- **ShuttleManager:** advances through the circular sequence of shuttle stops.
- **CampusMapWidget:** draws the schematic campus network and highlights a selected route.
- **MainWindow:** builds the Qt interface and connects user actions to the core components.

---

## Project Structure

```text
CampusRoute/
├── CMakeLists.txt              # CMake build configuration
├── README.md                   # Project documentation
├── LICENSE                     # MIT License
├── APP_TEST_REPORT.md          # Build and test notes
├── data/
│   ├── locations.txt           # Campus location records
│   └── paths.txt               # Weighted pathway records
├── docs/
│   ├── ALGORITHMS.md           # BFS, DFS, and Dijkstra explanations
│   ├── ARCHITECTURE.md         # Architecture and design decisions
│   ├── BUILD_WINDOWS.md        # Windows build instructions
│   ├── DSA_MAPPING.md          # DSA-to-feature mapping
│   ├── PHASES.md               # Project phases
│   ├── TEST_PLAN.md            # Manual test plan
│   ├── USER_GUIDE.md           # How to use the application
│   └── VIVA_QA.md              # Viva preparation questions
├── include/
│   ├── core/                   # Graph, repository, emergency, shuttle headers
│   ├── dsa/                    # Custom data structure headers
│   └── gui/                    # Qt window and map widget headers
├── src/
│   ├── core/                   # Core application implementation
│   └── gui/                    # Qt GUI implementation
├── tests/
│   └── core_tests.cpp          # Core algorithm and data-structure tests
├── scripts/
│   ├── build_windows.ps1       # Windows build helper
│   └── test_core.ps1           # Core test helper
└── screenshots/                # Application screenshots
```

---

## Screenshots

The following screenshots show the main application modules. Images are stored in the repository's `screenshots/` folder.

### 1. Navigation — Route Finding

Select a starting point and destination, choose a routing algorithm, and view the resulting route on the campus map.

![CampusRoute Navigation](screenshots/01-Navigation.png)

### 2. Locations — Campus Location Management

View and manage campus buildings and facilities, including their IDs, categories, and schematic map coordinates.

![CampusRoute Locations](screenshots/02-Locations.png)

### 3. Pathways — Connections and Distances

Manage the weighted connections between campus locations. Distances are used as edge weights by Dijkstra's algorithm.

![CampusRoute Pathways](screenshots/03-Pathways.png)

### 4. Directory — Search by Name

Look up a campus location using its exact name.

![CampusRoute Directory](screenshots/04-Directory.png)

### 5. Emergency — Priority Queue Simulation

Create simulated emergency requests with severity levels and dispatch the highest-priority pending request.

![CampusRoute Emergency](screenshots/05-Emergency.png)

### 6. Shuttle — Circular Stop Sequence

Advance the shuttle through a repeating sequence of campus stops.

![CampusRoute Shuttle](screenshots/06-Shuttle.png)

### 7. Navigation History

Review previous route searches stored by the application.

![CampusRoute Navigation History](screenshots/07-Navigation-History.png)

---

## Getting Started on Windows

### Prerequisites

The recommended Windows setup uses:

- Windows 10 or Windows 11.
- **MSYS2 UCRT64** environment.
- GCC for the UCRT64 toolchain.
- Qt 6 Base / Widgets for the same UCRT64 toolchain.
- CMake 3.21 or later.
- Ninja.
- Git (optional, for cloning the repository).

Install the required packages from an **MSYS2 UCRT64** terminal. Do not use the plain MSYS terminal or mix Qt packages from a different compiler toolchain.

```bash
pacman -Syu
pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-qt6-base mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-ninja
```

### Clone the Repository

```bash
git clone https://github.com/AnmKhalid/CampusRoute-Smart-Campus-Navigation.git
cd CampusRoute-Smart-Campus-Navigation
```

If you have downloaded the project as a ZIP, extract it and open the folder that contains `CMakeLists.txt` in VS Code.

## Build and Run

Open an **MSYS2 UCRT64** terminal in the project root (the folder containing `CMakeLists.txt`) and run:

```bash
cmake -S . -B build -G Ninja -DCMAKE_PREFIX_PATH=/ucrt64
cmake --build build
./build/CampusRoute.exe
```

CMake builds the C++ core and the Qt 6 desktop application. The post-build step copies the sample `data/` folder next to the executable so the application can load the campus network.

For further Windows setup details, see [docs/BUILD_WINDOWS.md](docs/BUILD_WINDOWS.md).

## Running the Core Tests

The core algorithms can be built and tested without compiling the Qt GUI. From the project root, run:

```bash
cmake -S . -B build-core -G Ninja -DCAMPUSROUTE_BUILD_GUI=OFF -DCAMPUSROUTE_BUILD_TESTS=ON
cmake --build build-core
ctest --test-dir build-core --output-on-failure
```

The core test program covers graph and path operations, BFS/DFS/Dijkstra, directory lookup, sorting, emergency priority ordering, shuttle cycling, linked structures, BST operations, and data load/save behaviour. See `APP_TEST_REPORT.md` and `docs/TEST_PLAN.md` for the project's test notes and manual test plan.

---

## Data Files and Persistence

The application reads and writes two local text files in the `data/` directory.

### `data/locations.txt`

Each record uses this format:

```text
id|name|category|x|y
```

- `id`: unique numeric identifier for the location.
- `name`: campus building or facility name.
- `category`: location type, such as Academic, Library, Transport, or Facility.
- `x`, `y`: schematic drawing coordinates for the map widget.

### `data/paths.txt`

Each record uses this format:

```text
from_id|to_id|distance_meters
```

- `from_id`: ID of the first location.
- `to_id`: ID of the connected location.
- `distance_meters`: non-negative pathway distance used as the graph edge weight.

Pathways are loaded as bidirectional connections in this version. Use the application's save option after editing locations or pathways. Avoid using the pipe character (`|`) inside names or categories because it is the data-file delimiter.

---

## Complexity Analysis

Let `V` be the number of campus locations (vertices), `E` the number of pathways (edges), and `n` the number of items being sorted or stored in a supporting structure.

| Operation | Time complexity | Notes |
|---|---:|---|
| BFS | `O(V + E)` | Adjacency-list graph and linked queue. |
| DFS | `O(V + E)` | Adjacency-list graph and recursive traversal. |
| Dijkstra | `O((V + E) log V)` | Adjacency list and binary min-heap; non-negative weights. |
| Merge sort | `O(n log n)` | Sorting location names. |
| Linked queue enqueue/dequeue | `O(1)` | Linked implementation. |
| Binary heap insert/remove top | `O(log n)` | Heap reordering. |
| Hash-table lookup | Average `O(1)`, worst `O(n)` | Depends on collisions and bucket distribution. |
| Unbalanced BST lookup | Average `O(log n)`, worst `O(n)` | The tree is not self-balancing. |

These are theoretical complexity bounds for the implemented structures and algorithms, not performance guarantees for a production navigation service.

---

## Limitations and Future Improvements

Current limitations:

- The campus map uses illustrative schematic coordinates rather than real geographic/GPS coordinates.
- The sample pathway distances are for demonstration and have not been measured on a real campus.
- The current GUI models pathways as bidirectional.
- The directory performs exact-name lookup; partial/fuzzy search is not included.
- Emergency handling is a local priority-queue simulation and does not notify or dispatch real responders.
- The shuttle module cycles through stops but does not track an actual shuttle or calculate live arrival times.
- The hash table uses a fixed bucket count, and the BST is not self-balancing.
- The project is a local desktop application and does not currently include user accounts, a central database, or multi-user networking.

Possible future improvements:

- Replace schematic coordinates with a surveyed campus map or imported geospatial data.
- Add one-way pathways, accessible routes, stairs/elevator information, and route preferences.
- Add partial and typo-tolerant directory search.
- Store changes in a database and add user roles or multi-user access.
- Add real shuttle schedules and live vehicle integration, if supported by a real data source.
- Add a secure, formally integrated emergency workflow rather than a local simulation.
- Add more automated tests, including GUI interaction tests.

---

## Academic Purpose

CampusRoute was developed as a **Data Structures and Algorithms (DSA) portfolio project**. It brings several course concepts together in a single C++ application and demonstrates not only how the structures work individually, but also why a particular structure is useful for a particular operation.

The project focuses on applying graph algorithms to campus navigation while using linked lists, queues, stacks, heaps, trees, hash tables, sorting, recursion, pointers, and file handling in supporting modules.

## License

This project is released under the [MIT License](LICENSE).

---

**Repository:** [CampusRoute — Smart Campus Navigation System](https://github.com/AnmKhalid/CampusRoute-Smart-Campus-Navigation)
