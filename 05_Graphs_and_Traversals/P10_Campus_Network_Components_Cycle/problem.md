# P10 – Campus Network Components and Cycle

| | |
|---|---|
| **Topic** | Graphs and Traversals |
| **Data structure** | Adjacency list, DFS |
| **Language** | C (C99) |
| **Source code** | [`solution.c`](solution.c) |
| **Test cases** | [`tests/`](tests/) – 3 test cases (`tcN.in` input, `tcN.out` expected output) |

## Problem Statement
The campus computer network is made of `n` machines connected by cables. Find how many separate (connected) groups of machines exist, list the machines of every group in the order they are visited by depth-first search, and say whether the network contains a cycle. If it does, print one such cycle.

## Input Format
- First line: `n m` (machines numbered 1..n, number of cables).
- Next `m` lines: `u v` (a cable between machines u and v).

## Output Format
- Each component with its machines in DFS order, the number of components, and `Cycle detected: a -> b -> ... -> a` or `Cycle detected: NO (the network is a forest)`.
- A self-loop or a repeated cable is reported as ignored.

## Constraints and Assumptions
1 ≤ n ≤ 50. Self-loops and duplicate cables are ignored.

## Algorithm
1. Build an adjacency list (a linked list of neighbours for every machine); every cable is added in both directions.
2. For every machine not yet visited, start a DFS: that DFS is one component.
3. During DFS remember each machine's parent. If a machine sees an already visited neighbour that is **not** its parent, that edge is a back edge and closes a cycle.
4. To print the cycle, climb from the current machine to the ancestor along `parent[]` and close the loop.

## Explanation of the Program
- `dfs()` prints the machine when it is first visited, which gives the DFS order of the component.
- Only the first cycle found is printed, which is enough to prove that a cycle exists.
- Isolated machines form components of their own (component 4 in test 1).

## Sample Input (`tests/tc1.in`)
```text
9 6
1 2
2 3
4 5
5 6
6 4
7 8
```

## Sample Output (`tests/tc1.out`)
```text
Connected components (DFS order):
  Component 1: 1 2 3
  Component 2: 4 5 6
  Component 3: 7 8
  Component 4: 9
Number of connected components: 4
Cycle detected: 6 -> 5 -> 4 -> 6
```

## Test Cases
| Test | What it checks |
|------|----------------|
| tc1 | 9 nodes: a tree, a triangle, a pair and an isolated node |
| tc2 | Forest with a duplicate edge and a self-loop that must be ignored |
| tc3 | Connected network containing a 4-cycle and a chord |

## Complexity Analysis
| | |
|---|---|
| **Time** | O(V + E) for the traversal (each cable is also checked for duplicates in O(degree) while reading) |
| **Space** | O(V + E) |

## How to Run
```bash
gcc -Wall -Wextra -std=c99 -o solution solution.c
./solution < tests/tc1.in
```
