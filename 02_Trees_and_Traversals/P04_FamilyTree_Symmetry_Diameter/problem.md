# P04 – Family-Tree Symmetry, Diameter and Level Sums

| | |
|---|---|
| **Topic** | Trees and Traversals |
| **Data structure** | Binary tree |
| **Language** | C (C99) |
| **Source code** | [`solution.c`](solution.c) |
| **Test cases** | [`tests/`](tests/) – 3 test cases (`tcN.in` input, `tcN.out` expected output) |

## Problem Statement
A family tree is stored as a binary tree where every member has a value (for example an age or a generation code). For the tree, find: (1) whether it is mirror-symmetric, that is, the left subtree is the mirror image of the right subtree with equal values, (2) the diameter, i.e. the number of edges on the longest path between any two members, (3) the height, and (4) the sum of the values on every level, together with the level having the largest sum.

## Input Format
- First line: `n` members.
- Next `n` lines: `value leftIndex rightIndex`, where the indexes are 1-based line numbers (`0` = no child). Line 1 is the root.

## Output Format
- Number of members, leaves, height (edges), `Mirror symmetric : YES/NO`, diameter (edges), the sum of each level and the level with the maximum sum.

## Constraints and Assumptions
1 ≤ n ≤ 50. Height of an empty tree is −1, so a single node has height 0 and diameter 0.

## Algorithm
1. `height(node)` = 1 + max(height of children). While computing it, the longest path *through* a node is `leftHeight + rightHeight + 2` edges; the maximum over all nodes is the diameter.
2. `mirror(a, b)`: both empty → true; one empty → false; otherwise values must match and `mirror(a.left, b.right)` and `mirror(a.right, b.left)` must hold. The tree is symmetric if `mirror(root.left, root.right)` is true.
3. Level sums: BFS from the root, adding each node's value to the sum of its level.
4. The level with the largest sum is found by one scan of the sums.

## Explanation of the Program
- Computing the diameter inside `height()` avoids a second traversal, so everything is done in one pass over the tree.
- The diameter does **not** have to pass through the root; test case 2 shows a tree where the longest path lies inside the left subtree.
- Symmetry compares *values*, not just the shape.

## Sample Input (`tests/tc1.in`)
```text
7
1 2 3
2 4 5
2 6 7
3 0 0
4 0 0
4 0 0
3 0 0
```

## Sample Output (`tests/tc1.out`)
```text
Nodes (family members) : 7
Leaf nodes             : 4
Height (edges)         : 2
Mirror symmetric       : YES
Diameter (edges)       : 4
Level sums:
  Level 0: 1
  Level 1: 4
  Level 2: 14
Level with maximum sum : 2 (sum = 14)
```

## Test Cases
| Test | What it checks |
|------|----------------|
| tc1 | Perfectly mirror-symmetric tree of 7 nodes |
| tc2 | Asymmetric 9-node tree whose longest path does not pass through the root |
| tc3 | Single node (symmetric by definition) |

## Complexity Analysis
| | |
|---|---|
| **Time** | O(n) |
| **Space** | O(n) (recursion depth and the BFS queue) |

## How to Run
```bash
gcc -Wall -Wextra -std=c99 -o solution solution.c
./solution < tests/tc1.in
```
