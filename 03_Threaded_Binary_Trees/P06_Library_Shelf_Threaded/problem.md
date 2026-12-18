# P06 – Library Shelf (next / previous book)

| | |
|---|---|
| **Topic** | Threaded Binary Trees |
| **Data structure** | Double-threaded BST |
| **Language** | C (C99) |
| **Source code** | [`solution.c`](solution.c) |
| **Test cases** | [`tests/`](tests/) – 3 test cases (`tcN.in` input, `tcN.out` expected output) |

## Problem Statement
Books on a shelf are arranged in increasing order of book id and stored in a binary search tree. A librarian must be able to move to the next book or the previous book of any given book quickly, and to list the whole shelf from left to right or from right to left. Implement it with a double-threaded BST: a missing left child points to the inorder predecessor and a missing right child points to the inorder successor.

## Input Format
- First line: `Q`, the number of commands.
- Then `Q` commands: `INSERT id`, `NEXT id`, `PREV id`, `LIST`, `REVERSE`.

## Output Format
- `INSERT`: book added or already on the shelf.
- `NEXT` / `PREV`: the neighbouring book, `none` at the ends, or `not on the shelf`.
- `LIST` / `REVERSE`: the whole shelf in ascending / descending order.

## Constraints and Assumptions
Book ids are distinct integers.

## Algorithm
1. Each node has `lthread` and `rthread` flags that say whether the pointer is a real child or a thread.
2. Insert as left child: new node's left = parent's old left (thread), right = parent (thread). Insert as right child: new node's right = parent's old right, left = parent.
3. `succ(p)`: follow the right thread, or take the leftmost node of the right subtree. `pred(p)` is symmetric.
4. `LIST` starts at the leftmost node and calls `succ`; `REVERSE` starts at the rightmost node and calls `pred`.

## Explanation of the Program
- Because of the threads, `NEXT` and `PREV` need only one search for the book plus O(1) to O(h) to move; a full listing in either direction needs no stack.
- `search`, `insert`, `leftmost` and `rightmost` always stop at a thread flag, never at a NULL child.

## Sample Input (`tests/tc1.in`)
```text
14
INSERT 40
INSERT 20
INSERT 60
INSERT 10
INSERT 30
INSERT 50
INSERT 70
LIST
NEXT 30
PREV 30
NEXT 70
PREV 10
REVERSE
NEXT 99
```

## Sample Output (`tests/tc1.out`)
```text
INSERT 40: book added to the shelf
INSERT 20: book added to the shelf
INSERT 60: book added to the shelf
INSERT 10: book added to the shelf
INSERT 30: book added to the shelf
INSERT 50: book added to the shelf
INSERT 70: book added to the shelf
Shelf (left to right): 10 20 30 40 50 60 70
NEXT 30: 40
PREV 30: 20
NEXT 70: none (70 is the last book)
PREV 10: none (10 is the first book)
Shelf (right to left): 70 60 50 40 30 20 10
NEXT 99: book 99 is not on the shelf
```

## Test Cases
| Test | What it checks |
|------|----------------|
| tc1 | 7 books, forward and reverse listing, next/previous at both ends, missing book |
| tc2 | Empty shelf, duplicate insert, single book, books added later |
| tc3 | Unbalanced shelf where threads cross several levels |

## Complexity Analysis
| | |
|---|---|
| **Time** | Insert and search O(h); full traversal O(n) |
| **Space** | O(n) |

## How to Run
```bash
gcc -Wall -Wextra -std=c99 -o solution solution.c
./solution < tests/tc1.in
```
