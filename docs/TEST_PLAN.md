# Test Plan

The automated core test executable covers:

1. Add locations and reject duplicate IDs.
2. Add weighted pathways.
3. BFS returns a path with a valid predecessor chain.
4. DFS finds a reachable destination.
5. Dijkstra selects a lower total-distance alternative in a sample graph.
6. Exact-name hash lookup works (case normalized).
7. Merge sort orders locations by name.
8. Emergency heap dispatches greater severity first.
9. Circular shuttle returns to the first stop after the last.
10. Doubly linked list can remove the last item.
11. Stack follows LIFO order.
12. BST insertion, lookup and deletion.
13. Hash table key lookup.

Manual GUI checks:
- Start/end selectors populate from sample locations.
- Route selection highlights the selected path on the map.
- Adding a location refreshes the selectors and table.
- Adding/removing a pathway refreshes the network.
- Save and restart preserve locations and pathways.
- Emergency requests dispatch in priority order.
- Shuttle stop cycles repeat.

The GUI should be tested on the target Windows machine after building with the matching Qt 6 / MSYS2 UCRT64 toolchain.
