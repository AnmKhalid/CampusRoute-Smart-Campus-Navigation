# CampusRoute Architecture

CampusRoute separates its algorithmic core from its Qt Widgets presentation layer.

```text
Qt Widgets GUI
  Navigation | Locations | Pathways | Directory | Emergency | Shuttle | History | DSA Analytics
        |
        v
C++ Core
  CampusGraph | CampusRepository | EmergencyManager | ShuttleManager
        |
        v
Custom DSA implementations
  Singly/Doubly/Circular Linked Lists | Queue | Stack | Binary Heap
  Binary Search Tree | Hash Table | Merge Sort
```

## Main design decisions

- The graph is represented as an adjacency list. Each vertex owns a custom singly linked list of weighted neighbour edges.
- BFS uses a linked FIFO queue and returns a path with the fewest edges.
- DFS uses recursion and returns the first path found according to adjacency insertion order. It is not guaranteed to be shortest.
- Dijkstra uses a custom binary min-heap and non-negative edge weights to find the minimum-distance path.
- A binary search tree indexes location IDs. A hash table indexes normalized location names for exact-name lookups.
- Emergency requests use a max-priority binary heap: higher severity is dispatched first; for equal severity, the earlier request is first.
- Shuttle stops are represented by a circular linked list.
- Navigation history uses a doubly linked list; the last-route undo structure uses a linked stack.
- Merge sort orders the displayed location list by name.

## Coordinate model

The map uses schematic x/y coordinates for visualization only. The supplied sample values are illustrative and are not surveyed NUST coordinates or real-world walking measurements. Distances are sample edge weights in metres.
