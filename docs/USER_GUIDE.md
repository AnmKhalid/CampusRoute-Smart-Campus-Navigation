# CampusRoute User Guide

## Navigation
1. Choose a start location and destination.
2. Select Dijkstra for minimum total distance, BFS for fewest pathway edges, or DFS to observe depth-first exploration.
3. Click **Find route**. The selected path is highlighted on the schematic campus map.
4. Route details show distance, visited-vertex count and an explanation.
5. Use **Undo last route** to restore the previously selected path where available.

## Locations
- Use **Add location** to enter a positive unique ID, unique name, category and schematic map coordinates.
- Select a row and use **Delete selected** to remove a location and its pathways.
- Use **Save data** to persist locations and paths.

## Pathways
- Use **Add pathway** to connect two existing locations with a positive distance in metres.
- Pathways are bidirectional in this demonstration.
- Select a row and delete it to remove the connection in both directions.

## Directory
Search for an exact building/location name. The custom hash table is used for average constant-time lookup.

## Emergency
- Choose a location, severity from 1 (routine) to 5 (critical), and a short description.
- Add the request to the queue.
- Dispatch selects the highest severity first. Equal severity requests are served in arrival order.
- This is a simulation only; it does not contact real emergency services.

## Shuttle
Click **Move to next shuttle stop**. Stops are held in a circular linked list, so the sequence repeats after the last stop.

## Data files
The app loads `data/locations.txt` and `data/paths.txt` next to the executable. Use **Save data** after changing the campus network. Keep the delimiter `|` out of names and categories.
