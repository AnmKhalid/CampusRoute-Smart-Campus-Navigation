# CampusRoute – DSA Viva Preparation

## Project overview

**Q: What is CampusRoute?**  
A: A C++17 campus-navigation and emergency-response simulation. It represents campus locations as graph vertices and walking paths as weighted edges. A Qt Widgets GUI lets a user explore routes and supporting modules.

**Q: Why did you choose a graph?**  
A: A campus is naturally a network. Buildings are vertices and walkways are edges. A graph models multiple possible paths between locations.

**Q: What is an adjacency list?**  
A: A representation where each vertex stores a list of its neighbouring vertices. It is suitable for sparse graphs because it stores existing connections rather than a full V by V matrix.

## Algorithms

**Q: How are BFS and DFS different?**  
A: BFS explores level by level using a queue. DFS explores deeply and backtracks, using recursion in this project.

**Q: Does BFS find the shortest route?**  
A: It finds the path with the fewest edges in an unweighted graph. It does not necessarily minimize distance when edge weights differ.

**Q: Why use Dijkstra?**  
A: Campus paths have different distances. Dijkstra finds the route with minimum total non-negative edge weight.

**Q: Why use a min-heap in Dijkstra?**  
A: It efficiently retrieves the unsettled vertex with the smallest tentative distance.

## Data structures

**Q: Why an adjacency list instead of an adjacency matrix?**  
A: The campus graph is expected to be sparse. An adjacency list stores only actual connections and supports O(V + E) BFS/DFS traversal.

**Q: Where is a linked queue used?**  
A: In BFS, because the earliest discovered vertex should be processed first (FIFO).

**Q: Where is a priority queue used?**  
A: Emergency requests are placed in a max-priority heap so higher-severity requests are dispatched first. Dijkstra uses a min-heap for distances.

**Q: What does the hash table do?**  
A: It maps a normalized location name to its ID for exact-name directory lookup.

**Q: What does the BST do?**  
A: It indexes locations by numeric ID and supports search in average O(log n) time for reasonably balanced data, but this unbalanced implementation can degrade to O(n).

## Limitations

**Q: Is this a real NUST map?**  
A: No. The included positions and distances are schematic sample data. They must be replaced with verified campus data before real-world use.

**Q: Does emergency dispatch contact an ambulance or security team?**  
A: No. It is only a local demonstration of priority-queue scheduling.
