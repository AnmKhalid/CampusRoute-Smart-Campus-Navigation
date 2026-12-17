# Route Algorithms: Beginner-Friendly Explanation

## 1. Breadth-First Search (BFS)

BFS explores a graph level by level. It visits all immediate neighbours before moving farther away. CampusRoute uses a custom linked queue (FIFO) to hold vertices waiting to be explored.

- Best use here: show a route with the fewest number of pathway segments when each segment is treated equally.
- Complexity with an adjacency list: O(V + E).
- Important: when pathways have different lengths, BFS does not guarantee minimum physical distance.

## 2. Depth-First Search (DFS)

DFS follows one path as far as it can, then backtracks. CampusRoute demonstrates recursive DFS.

- Best use here: demonstrate graph traversal and reachability.
- Complexity with an adjacency list: O(V + E).
- Important: the first path found depends on neighbour insertion order and is not necessarily shortest.

## 3. Dijkstra's Shortest-Path Algorithm

Dijkstra tracks the best known distance from the starting vertex. It repeatedly takes the unprocessed vertex with the smallest tentative distance from a custom binary min-heap, then relaxes its outgoing edges.

- Best use here: select the route with the minimum sum of pathway distances.
- Complexity with a binary heap and adjacency list: O((V + E) log V).
- Requirement: all edge weights must be non-negative.

## Example

Suppose Library to Science Block has two alternatives:

- Library -> Admin -> Science Block = 180 m + 260 m = 440 m.
- Library -> Cafeteria -> Science Block = 150 m + 190 m = 340 m.

BFS may select either path if both have two edges. Dijkstra selects the 340 m path because its total weight is smaller.
