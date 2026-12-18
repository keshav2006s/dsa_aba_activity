# P05 – Roll-Number Range Lister

| | |
|---|---|
| **Topic** | Threaded Binary Trees |
| **Data structure** | Right-threaded BST |
| **Language** | C (C99) |
| **Source code** | [`solution.c`](solution.c) |
| **Test cases** | [`tests/`](tests/) – 3 test cases (`tcN.in` input, `tcN.out` expected output) |

## Problem Statement
The exam section keeps the roll numbers of registered students in a binary search tree. Staff often ask: *"list all roll numbers from `lo` to `hi`"*. Using a right-threaded BST, where a node with no right child stores a thread to its inorder successor, print the full sorted list and answer several range queries without recursion and without a stack.

## Input Format
- First line: `n`, then `n` roll numbers in insertion order.
- Then `Q`, followed by `Q` lines `lo hi`.

## Output Format
- `Duplicate roll number x ignored` for repeated insertions.
- `Inorder (via threads): ...` the sorted roll numbers.
- For each query: `Query k: range [lo, hi] -> r1 r2 ...  (c roll numbers)` or `none`.

## Constraints and Assumptions
Roll numbers are distinct positive integers; duplicates are ignored.

## Algorithm
1. Insert like a normal BST, but keep `rthread = 1` for a node whose right pointer is a thread.
2. New left child: its right thread points to the parent. New right child: it inherits the parent's old right pointer (the parent's thread) and the parent's `rthread` becomes 0.
3. `successor(p)`: if `rthread` is 1 follow the thread, otherwise go to the leftmost node of the right subtree.
4. Range query: walk down from the root remembering the smallest key ≥ `lo`; then repeatedly print the node and move to its successor until a key exceeds `hi`.

## Explanation of the Program
- The first loop in `main` after insertion shows that the whole tree can be traversed in sorted order with just `successor()`, with no recursion or stack.
- A range query costs one descent (`O(h)`) plus one `successor` step per reported key (`O(k)`).
- The tree is freed using the same threads.

## Sample Input (`tests/tc1.in`)
```text
10
50 30 70 20 40 60 80 35 45 65
4
35 60
1 20
81 100
40 40
```

## Sample Output (`tests/tc1.out`)
```text
Inorder (via threads): 20 30 35 40 45 50 60 65 70 80
Query 1: range [35, 60] -> 35 40 45 50 60  (5 roll numbers)
Query 2: range [1, 20] -> 20  (1 roll numbers)
Query 3: range [81, 100] -> none
Query 4: range [40, 40] -> 40  (1 roll numbers)
```

## Test Cases
| Test | What it checks |
|------|----------------|
| tc1 | 10 roll numbers, four range queries including empty and single-value ranges |
| tc2 | Duplicate roll numbers are ignored; ranges that fall in gaps |
| tc3 | Ascending insertion (fully right-skewed tree, every right pointer is a thread) |

## Complexity Analysis
| | |
|---|---|
| **Time** | Insert O(h); range query O(h + k), where h is the tree height and k the number of keys reported |
| **Space** | O(n) |

## How to Run
```bash
gcc -Wall -Wextra -std=c99 -o solution solution.c
./solution < tests/tc1.in
```
