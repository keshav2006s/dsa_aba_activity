# P09 – Metro Route Finder

| | |
|---|---|
| **Topic** | Graphs and Traversals |
| **Data structure** | Adjacency matrix, BFS |
| **Language** | C (C99) |
| **Source code** | [`solution.c`](solution.c) |
| **Test cases** | [`tests/`](tests/) – 4 test cases (`tcN.in` input, `tcN.out` expected output) |

## Problem Statement
A metro network has stations connected by two-way tracks. A passenger enters a start and a destination station. Print the adjacency matrix of the network and, for every trip, the route with the fewest hops (stops between stations) found with breadth-first search.

## Input Format
- First line: `n`, then the `n` station names.
- Then `m` followed by `m` lines `A B` (a track between stations A and B).
- Then `q` followed by `q` lines `source destination`.

## Output Format
- The station numbers and the adjacency matrix.
- For each trip: the route `A -> B -> C` and `Hops : h`, or `No route available`, or `Unknown station`.

## Constraints and Assumptions
1 ≤ n ≤ 20, station names have no spaces.

## Algorithm
1. Store the tracks in `adj[u][v] = adj[v][u] = 1`.
2. BFS from the source: mark the source visited, put it in a queue; for each station taken from the queue visit all unvisited neighbours (scan its row of the matrix), saving the station we came from in `parent[]`.
3. BFS reaches stations in order of increasing hops, so the first time the destination is reached the route is the shortest.
4. Print the route by following `parent[]` back from the destination (recursively, so it prints in forward order).

## Explanation of the Program
- `parent[]` is also the 'visited tree', which is why no second search is needed to print the route.
- Source = destination gives a route of 0 hops; stations in different parts of the network give `No route available`.

## Sample Input (`tests/tc1.in`)
```text
8
Majestic Cubbon_Park MG_Road Indiranagar Baiyappanahalli Vidhana_Soudha KR_Market Lalbagh
7
Majestic Vidhana_Soudha
Vidhana_Soudha Cubbon_Park
Cubbon_Park MG_Road
MG_Road Indiranagar
Indiranagar Baiyappanahalli
Majestic KR_Market
KR_Market Lalbagh
4
Majestic Baiyappanahalli
Lalbagh MG_Road
MG_Road MG_Road
Majestic Whitefield
```

## Sample Output (`tests/tc1.out`)
```text
Adjacency matrix (8 stations)
   0 = Majestic
   1 = Cubbon_Park
   2 = MG_Road
   3 = Indiranagar
   4 = Baiyappanahalli
   5 = Vidhana_Soudha
   6 = KR_Market
   7 = Lalbagh
      0  1  2  3  4  5  6  7 
   0  0  0  0  0  0  1  1  0 
   1  0  0  1  0  0  1  0  0 
   2  0  1  0  1  0  0  0  0 
   3  0  0  1  0  1  0  0  0 
   4  0  0  0  1  0  0  0  0 
   5  1  1  0  0  0  0  0  0 
   6  1  0  0  0  0  0  0  1 
   7  0  0  0  0  0  0  1  0 

Trip 1: Majestic to Baiyappanahalli
  Route: Majestic -> Vidhana_Soudha -> Cubbon_Park -> MG_Road -> Indiranagar -> Baiyappanahalli
  Hops : 5

Trip 2: Lalbagh to MG_Road
  Route: Lalbagh -> KR_Market -> Majestic -> Vidhana_Soudha -> Cubbon_Park -> MG_Road
  Hops : 5

Trip 3: MG_Road to MG_Road
  Route: MG_Road
  Hops : 0

Trip 4: Majestic to Whitefield
  Unknown station
```

## Test Cases
| Test | What it checks |
|------|----------------|
| tc1 | 8 metro stations: long routes, a trip to the same station, an unknown station |
| tc2 | Disconnected network: some stations cannot be reached |
| tc3 | Ring line with a shortcut: BFS chooses a shortest of several routes |
| tc4 | Straight line of 5 stations, travelling in both directions |

## Complexity Analysis
| | |
|---|---|
| **Time** | O(V²) per trip with an adjacency matrix |
| **Space** | O(V²) |

## How to Run
```bash
gcc -Wall -Wextra -std=c99 -o solution solution.c
./solution < tests/tc1.in
```
