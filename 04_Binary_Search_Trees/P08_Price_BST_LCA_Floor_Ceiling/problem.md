# P08 – Price BST: LCA, Floor, Ceiling, Range Sum

| | |
|---|---|
| **Topic** | Binary Search Trees |
| **Data structure** | BST |
| **Language** | C (C99) |
| **Source code** | [`solution.c`](solution.c) |
| **Test cases** | [`tests/`](tests/) – 3 test cases (`tcN.in` input, `tcN.out` expected output) |

## Problem Statement
A shop keeps the prices of its products in a binary search tree. Answer these queries: the *lowest common ancestor* (LCA) of two prices, the *floor* of a value (the largest price ≤ x), the *ceiling* of a value (the smallest price ≥ x) and the *range sum* (sum and count of all prices between `lo` and `hi`).

## Input Format
- First line: `n`, then `n` prices (duplicates are ignored).
- Then `Q`, followed by `Q` commands: `LCA a b`, `FLOOR x`, `CEIL x`, `RANGESUM lo hi`.

## Output Format
- One line per query, e.g. `LCA 20 80: 50`, `FLOOR 10: none`, `RANGESUM 30 70: sum = 250 (5 prices)`.

## Constraints and Assumptions
All prices are integers. LCA needs both prices to be present in the tree.

## Algorithm
1. **LCA**: start at the root; if both keys are smaller go left, if both are larger go right; the first node where the keys split (or equal the node) is the LCA.
2. **Floor**: walk down; if a node's key ≤ x remember it and go right, else go left. **Ceiling** is the mirror image.
3. **Range sum**: recursive inorder walk that skips the left subtree when `key ≤ lo` and the right subtree when `key ≥ hi`, so only the necessary part of the tree is visited.

## Explanation of the Program
- Floor and ceiling are single root-to-leaf walks, so no sorting is needed.
- The pruning in `rangeSum` is what gives O(h + k) instead of O(n).

## Sample Input (`tests/tc1.in`)
```text
7
50 30 70 20 40 60 80
9
LCA 20 40
LCA 20 80
LCA 60 80
LCA 20 99
FLOOR 45
FLOOR 10
CEIL 45
CEIL 85
RANGESUM 30 70
```

## Sample Output (`tests/tc1.out`)
```text
LCA 20 40: 30
LCA 20 80: 50
LCA 60 80: 70
LCA 20 99: 99 not present in the tree
FLOOR 45: 40
FLOOR 10: none
CEIL 45: 50
CEIL 85: none
RANGESUM 30 70: sum = 250 (5 prices)
```

## Test Cases
| Test | What it checks |
|------|----------------|
| tc1 | 7 prices: LCA of different pairs, missing key, floor, ceiling, range sum |
| tc2 | 10 larger prices: exact matches, missing floor/ceiling, empty range |
| tc3 | Duplicate prices collapse into one node |

## Complexity Analysis
| | |
|---|---|
| **Time** | LCA, floor, ceiling O(h); range sum O(h + k) |
| **Space** | O(n) |

## How to Run
```bash
gcc -Wall -Wextra -std=c99 -o solution solution.c
./solution < tests/tc1.in
```
