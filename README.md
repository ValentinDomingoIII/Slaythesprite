GDDASGO S20A MC02
Members:
- Lance Aldrin B. Asumen
- Valentin C. Domingo III
- Carlito R. Amador

Program description:
This project replicates the map traversal mechanics of Slay the Spire (without the deckbuilder aspect). It generates a random 8×12 grid map with nodes of five types (Enemy 40%, Mystery 25%, Treasure 15%, Rest 15%, Merchant 5%). The first row contains only Enemy nodes and the last row contains only Rest nodes. Edges are directed downward, max 2 columns apart, and cannot intersect. The program prints an adjacency list, adjacency matrix, and node type table. It then implements both Depth-First Search (DFS) and Breadth-First Search (BFS) algorithms to find four path types: most treasure nodes, most mystery nodes, safest route (fewest enemies), and most dangerous route (most enemies), with comparative runtimes for each algorithm.

How to run program:
1. Open `ConsoleApplication1.slnx` in Visual Studio.
2. Build the solution (Build → Build Solution or Ctrl+Shift+B).
3. Run without debugging (Ctrl + F5 or Debug → Start Without Debugging).
4. A console window will open displaying the map, adjacency list, adjacency matrix, and all pathfinding results with runtimes.

Expected output:
- "Map is valid!" (or regeneration messages if invalid maps are generated)
- Row-by-row node list: Node ID, column, type (0=Enemy, 1=Mystery, 2=Treasure, 3=Rest, 4=Merchant), and connections
- ADJACENCY LIST section: each node ID followed by connected node IDs
- ADJACENCY MATRIX section: N×N grid of 0s and 1s representing edges
- DFS results: four routes (most treasure, most mystery, safest, most dangerous) with path, stats, and individual runtimes in ms
- BFS results: four routes (most treasure, most mystery, safest, most dangerous) with path, stats, and individual runtimes in ms
- Program exits with code 0
