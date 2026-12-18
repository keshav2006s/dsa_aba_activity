# P07 – Library Book-ID Manager

| | |
|---|---|
| **Topic** | Binary Search Trees |
| **Data structure** | BST |
| **Language** | C (C99) |
| **Source code** | [`solution.c`](solution.c) |
| **Test cases** | [`tests/`](tests/) – 4 test cases (`tcN.in` input, `tcN.out` expected output) |

## Problem Statement
A library catalogue stores every book by its unique id in a binary search tree. Support these operations: add a book, search for a book, delete a book (leaf, one child and two children cases), find the smallest and the largest id, find the height, count the books and list all books in sorted order.

## Input Format
- Commands, one per line, until end of input:
- `INSERT id title`, `SEARCH id`, `DELETE id`, `MIN`, `MAX`, `HEIGHT`, `COUNT`, `INORDER` (titles have no spaces).

## Output Format
- One result line per command, for example `DELETE 40: removed (two children, replaced by inorder successor 45)`.

## Constraints and Assumptions
Ids are distinct integers; inserting an existing id is rejected.

## Algorithm
1. Insert/search: go left if the id is smaller, right if larger.
2. Delete: **leaf** → remove it; **one child** → replace the node by its child; **two children** → copy the inorder successor (smallest id in the right subtree) into the node and delete that successor from the right subtree.
3. Minimum = leftmost node, maximum = rightmost node.
4. Height (in levels) and count by recursion; inorder traversal prints the ids in sorted order.

## Explanation of the Program
- The `note` string records which deletion case was used so the output explains what the tree did.
- Test 2 deletes a leaf (20), a node with one child (30), a node with two children (40) and the root (50) to exercise every case.

## Sample Input (`tests/tc1.in`)
```text
INSERT 50 DataStructures
INSERT 30 Algorithms
INSERT 70 Networks
INSERT 20 Compilers
INSERT 40 Databases
INSERT 60 Graphics
INSERT 80 Security
INSERT 35 Linux
INSERT 30 DuplicateBook
SEARCH 40
SEARCH 99
MIN
MAX
HEIGHT
COUNT
INORDER
```

## Sample Output (`tests/tc1.out`)
```text
INSERT 50: added
INSERT 30: added
INSERT 70: added
INSERT 20: added
INSERT 40: added
INSERT 60: added
INSERT 80: added
INSERT 35: added
INSERT 30: rejected (ID already exists)
SEARCH 40: found "Databases"
SEARCH 99: not found
MIN: 20 (Compilers)
MAX: 80 (Security)
HEIGHT: 4 level(s)
COUNT: 8 book(s)
INORDER: 20:Compilers 30:Algorithms 35:Linux 40:Databases 50:DataStructures 60:Graphics 70:Networks 80:Security
```

## Test Cases
| Test | What it checks |
|------|----------------|
| tc1 | Insert, duplicate ID, search, min, max, height, count, inorder |
| tc2 | Deletion of a leaf, a node with one child, two children and the root |
| tc3 | Empty library, then a single book that is deleted |
| tc4 | Skewed library (IDs added in ascending order), then the root is deleted |

## Complexity Analysis
| | |
|---|---|
| **Time** | O(h) per operation (insert, search, delete, min, max); O(n) for height, count and inorder |
| **Space** | O(n) |

## How to Run
```bash
gcc -Wall -Wextra -std=c99 -o solution solution.c
./solution < tests/tc1.in
```
