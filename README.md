# CampusRoute – Smart Campus Navigation & Emergency Response System

CampusRoute is a C++17 desktop application project that demonstrates core Data Structures and Algorithms through a campus navigation scenario. Its Qt Widgets interface lets a user explore a schematic campus network, compare route algorithms, maintain locations and pathways, search a directory, simulate emergency dispatch, and step through a circular shuttle route.

> **Educational project.** The included campus map coordinates and pathway distances are illustrative sample data, not surveyed NUST campus measurements. Emergency dispatch is only a simulation and does not contact real services.

## Highlights

- Interactive schematic campus map with highlighted routes.
- Route algorithms: Breadth-First Search (BFS), Depth-First Search (DFS), and Dijkstra's shortest-path algorithm.
- Weighted, bidirectional campus graph stored as a custom adjacency list.
- Location and pathway management with text-file persistence.
- Exact-name directory search using a custom hash table and ID index using a binary search tree.
- Emergency request dispatch using a custom priority binary heap.
- Shuttle stop cycle using a circular linked list.
- Doubly linked navigation history and linked-stack route undo.
- Location sorting using an implemented merge sort.
- DSA mapping, architecture, user guide, test plan, and Windows build instructions.

## Technology

- C++17
- Qt 6 Widgets (desktop GUI)
- CMake 3.21+
- GCC / MSYS2 UCRT64 recommended on Windows

## Screens / Modules

### Navigation
Choose a start and destination, then run Dijkstra, BFS, or DFS. The map highlights the selected route and the side panel displays route details, distance and visited-vertex count.

### Locations and Pathways
Add and delete campus locations, add or remove bidirectional weighted pathways, and save the network to the `data` folder.

### Directory
Search an exact location name using a custom hash table.

### Emergency
Create simulated requests with severity 1–5. The max-priority heap dispatches the highest severity first; ties are served in arrival order.

### Shuttle
Advance through a circular linked list of shuttle stops. After the final stop, the sequence returns to the first.

### History and DSA Analytics
Review recent route choices and inspect the data structures and asymptotic complexity used in the project.

## Data Structures and Algorithms

| Course topic | CampusRoute implementation |
|---|---|
| Pointers / dynamic memory | Custom linked nodes allocated with `new` and released in destructors |
| Singly linked list | Graph adjacency lists |
| Doubly linked list | Navigation history |
| Circular linked list | Shuttle stop cycle |
| Stack | Undo last selected route |
| Queue | BFS frontier |
| Priority queue / binary heap | Emergency dispatch |
| Recursion | DFS and tree traversal |
| Sorting | Merge sort for location names |
| Searching | BST ID index and hash-based exact-name lookup |
| Graph | Weighted adjacency-list campus network |

## Route Algorithm Differences

- **BFS** finds a path with the fewest edges in an unweighted sense. It does not necessarily minimize total distance when edge weights differ.
- **DFS** explores deeply and backtracks. The found route is not guaranteed to be shortest.
- **Dijkstra** finds the minimum total distance when all edge weights are non-negative. CampusRoute uses a custom binary min-heap.

## Project Structure

```text
CampusRoute/
├── CMakeLists.txt
├── README.md
├── LICENSE
├── include/
│   ├── core/
│   ├── dsa/
│   └── gui/
├── src/
│   ├── core/
│   └── gui/
├── data/
│   ├── locations.txt
│   └── paths.txt
├── docs/
├── tests/
└── .gitignore
```

## Build on Windows

See [docs/BUILD_WINDOWS.md](docs/BUILD_WINDOWS.md) for the detailed MSYS2 UCRT64 + Qt 6 instructions.

Quick build commands from an MSYS2 UCRT64 terminal:

```bash
cmake -S . -B build -G Ninja -DCMAKE_PREFIX_PATH=/ucrt64
cmake --build build
./build/CampusRoute.exe
```

To build and run core tests without Qt:

```bash
cmake -S . -B build-core -G Ninja -DCAMPUSROUTE_BUILD_GUI=OFF -DCAMPUSROUTE_BUILD_TESTS=ON
cmake --build build-core
ctest --test-dir build-core --output-on-failure
```

## Data Format

`data/locations.txt`:

```text
id|name|category|x|y
```

`data/paths.txt`:

```text
from_id|to_id|distance_meters
```

Pathways are loaded as bidirectional edges. `x` and `y` are schematic map positions for drawing, not GPS coordinates. Keep the `|` delimiter out of names and categories.

## Complexity Notes

Let V represent campus locations (vertices) and E represent pathways (edges).

| Operation | Complexity |
|---|---:|
| BFS | O(V + E) |
| DFS | O(V + E) |
| Dijkstra with binary heap | O((V + E) log V) |
| Merge sort | O(n log n) |
| Linked queue enqueue / dequeue | O(1) |
| Binary heap insert / remove top | O(log n) |
| Hash lookup | Average O(1), worst O(n) |
| Unbalanced BST lookup | Average O(log n), worst O(n) |

## Limitations and Future Work

- The map is schematic; GPS/geospatial routing and real campus surveying are not included.
- The graph uses bidirectional paths in the current GUI.
- The hash table uses fixed bucket count and separate chaining; automatic rehashing is not implemented.
- The BST is not self-balancing.
- Emergency response and shuttle scheduling are demonstrations only.
- Future work could include one-way paths, accessibility-aware routing, landmarks, map import, persistent emergency records, unit tests for GUI interactions, and a self-balancing tree.

## Academic Context

Created as a student portfolio project to demonstrate the implementation and application of fundamental DSA concepts in C++. This is a separate C++ project and should not be confused with the earlier Java Swing Inventory Management System OEL.
