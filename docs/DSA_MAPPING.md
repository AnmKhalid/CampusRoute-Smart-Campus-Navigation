# DSA Concepts Demonstrated

| DSA topic | Where it is used | Role |
|---|---|---|
| Pointers / dynamic memory | All custom linked structures | Nodes are allocated and released dynamically |
| Singly linked list | Graph adjacency lists | Store each vertex's neighbours |
| Doubly linked list | Route history | Move through and remove the last history entry |
| Circular linked list | Shuttle stops | Continue from final stop to first stop |
| Queue | BFS | FIFO frontier |
| Stack | Undo route | LIFO history of route selections |
| Recursion | DFS and BST traversal | Recursive exploration |
| Binary heap | Dijkstra | Efficient minimum-distance extraction |
| Priority queue | Emergency dispatcher | Highest severity first |
| Sorting | Directory display | Merge sort by location name |
| Searching | Location ID/name indexes | BST and hash table lookup |
| Graph | Campus map | Vertices, weighted edges, BFS, DFS and Dijkstra |
| File handling | CampusRepository | Load and save locations and paths |

## Complexity summary

Let V be vertices and E be edges.

| Operation | Time complexity | Notes |
|---|---:|---|
| BFS | O(V + E) | Adjacency-list graph |
| DFS | O(V + E) | Adjacency-list graph |
| Dijkstra | O((V + E) log V) | Binary min-heap, non-negative weights |
| Merge sort | O(n log n) | n locations |
| Queue enqueue/dequeue | O(1) | Linked queue |
| Heap push/pop | O(log n) | Binary heap |
| Hash lookup | Average O(1), worst O(n) | Chaining / bucket lookup in this implementation |
| BST lookup | Average O(log n), worst O(n) | This BST is not self-balancing |

These are theoretical bounds; the project is a student learning application, not a production routing service.
