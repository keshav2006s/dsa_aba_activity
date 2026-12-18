# P03 – Company Hierarchy Analyzer

| | |
|---|---|
| **Topic** | Trees and Traversals |
| **Data structure** | Binary tree |
| **Language** | C (C99) |
| **Source code** | [`solution.c`](solution.c) |
| **Test cases** | [`tests/`](tests/) – 3 test cases (`tcN.in` input, `tcN.out` expected output) |

## Problem Statement
A company is organised so that every manager has at most two direct reports. Model the hierarchy as a binary tree (left report and right report). Given the hierarchy, print the preorder, inorder, postorder and level-order listings, the number of employees, the height (number of levels), the employees with no reports, the number of managers with exactly one report, and the chain of command from the top boss down to a queried employee.

## Input Format
- First line: `n` employees.
- Next `n` lines: `id name leftId rightId` (`0` means no report). The first employee is the top of the hierarchy.
- Last line: `id` of the employee whose chain of command is wanted.

## Output Format
- Four traversal lines (preorder, inorder, postorder, level order grouped by level).
- The employees without reports, the total, the height in levels, the leaf count and the single-report manager count.
- `Chain of command for id : A -> B -> C`, or `employee not found`.

## Constraints and Assumptions
1 ≤ n ≤ 50, ids are unique positive integers, names have no spaces.

## Algorithm
1. Read the employees; convert child ids to array indexes (0 becomes −1).
2. Preorder = visit, left, right. Inorder = left, visit, right. Postorder = left, right, visit (all recursive).
3. Level order: put the top boss in a queue; remove a node, print it, and add its children, remembering each node's level.
4. Leaves are nodes with both children missing; one-report managers have exactly one child.
5. Chain of command: DFS from the top, storing the current path; when the target id is reached the stored path is the answer.

## Explanation of the Program
- `Emp` holds id, name and the indexes of the two children.
- `pre`, `in`, `post` are the three depth-first traversals; the queue-based loop in `main` is the breadth-first (level order) traversal.
- `findPath` keeps the nodes of the current root-to-node path in `pathBuf`, so no extra search is needed to print the chain.

## Sample Input (`tests/tc1.in`)
```text
7
1 Asha 2 3
2 Ravi 4 5
3 Meena 6 7
4 Kiran 0 0
5 Divya 0 0
6 Arun 0 0
7 Sneha 0 0
6
```

## Sample Output (`tests/tc1.out`)
```text
Preorder   : Asha(1) Ravi(2) Kiran(4) Divya(5) Meena(3) Arun(6) Sneha(7) 
Inorder    : Kiran(4) Ravi(2) Divya(5) Asha(1) Arun(6) Meena(3) Sneha(7) 
Postorder  : Kiran(4) Divya(5) Ravi(2) Arun(6) Sneha(7) Meena(3) Asha(1) 
Level order:
  Level 0: Asha 
  Level 1: Ravi Meena 
  Level 2: Kiran Divya Arun Sneha 
Employees without reports: Kiran Divya Arun Sneha
Total employees          : 7
Hierarchy height (levels): 3
Leaf employees           : 4
Managers with 1 report   : 0
Chain of command for 6  : Asha -> Meena -> Arun
```

## Test Cases
| Test | What it checks |
|------|----------------|
| tc1 | Perfectly balanced 7-employee hierarchy, chain of command of employee 6 |
| tc2 | Unbalanced hierarchy with single-report managers, query for a missing employee |
| tc3 | Company with only the CEO |

## Complexity Analysis
| | |
|---|---|
| **Time** | O(n) for the traversals, height, counts and path (O(n²) once to link the child ids because n ≤ 50) |
| **Space** | O(n) |

## How to Run
```bash
gcc -Wall -Wextra -std=c99 -o solution solution.c
./solution < tests/tc1.in
```
