# P13 – Server Task Scheduler

| | |
|---|---|
| **Topic** | Leftist Trees |
| **Data structure** | Leftist min-heap |
| **Language** | C (C99) |
| **Source code** | [`solution.c`](solution.c) |
| **Test cases** | [`tests/`](tests/) – 3 test cases (`tcN.in` input, `tcN.out` expected output) |

## Problem Statement
A server receives tasks, each with a priority (1 = most urgent). The scheduler must always run the most urgent task first; tasks with the same priority run in the order they arrived. Implement the scheduler with a leftist min-heap, and show the heap structure (with null path lengths) on request.

## Input Format
- Commands until end of input: `ADD name priority`, `RUN`, `PEEK`, `SIZE`, `SHOW`.

## Output Format
- `ADD`: task queued; `RUN`: the task executed (or `no pending tasks`); `PEEK`: the next task; `SIZE`: number pending; `SHOW`: the heap in preorder, each node with its priority and npl.

## Constraints and Assumptions
Task names have no spaces. Ties are broken by arrival number.

## Algorithm
1. The **null path length** npl(x) is the length of the shortest path from x to a node with fewer than two children; npl(NULL) = −1.
2. Leftist property: npl(left) ≥ npl(right) for every node, so the right path is always short (at most log n nodes).
3. **merge(a, b)**: the tree with the smaller root becomes the new root; merge its right child with the other tree; if npl(left) < npl(right) swap the children; set npl = npl(right) + 1.
4. **ADD** = merge with a one-node heap; **RUN** = remove the root and merge its two subtrees.

## Explanation of the Program
- Every operation is just a call to `merge`, which only walks down right paths, so it takes O(log n).
- `SHOW` prints each node with `L:` / `R:` so you can see that the left subtree is always the deeper one.

## Sample Input (`tests/tc1.in`)
```text
ADD Backup 3
ADD DatabaseRepair 1
ADD EmailSync 2
ADD LogRotate 3
PEEK
SIZE
RUN
RUN
SHOW
RUN
RUN
RUN
SIZE
PEEK
```

## Sample Output (`tests/tc1.out`)
```text
ADD Backup: queued with priority 3
ADD DatabaseRepair: queued with priority 1
ADD EmailSync: queued with priority 2
ADD LogRotate: queued with priority 3
PEEK: next task is DatabaseRepair (priority 1)
SIZE: 4 pending task(s)
RUN: executing DatabaseRepair (priority 1)
RUN: executing EmailSync (priority 2)
SHOW: leftist heap (preorder)
    Backup [priority=3, npl=0]
        L:LogRotate [priority=3, npl=0]
RUN: executing Backup (priority 3)
RUN: executing LogRotate (priority 3)
RUN: no pending tasks
SIZE: 0 pending task(s)
PEEK: no pending tasks
```

## Test Cases
| Test | What it checks |
|------|----------------|
| tc1 | Add tasks, peek, run in priority order, run on an empty scheduler |
| tc2 | Equal priorities run in arrival order; shape of the heap before and after |
| tc3 | Seven tasks to show the leftist structure, then three runs |

## Complexity Analysis
| | |
|---|---|
| **Time** | O(log n) for ADD, RUN; O(1) for PEEK |
| **Space** | O(n) |

## How to Run
```bash
gcc -Wall -Wextra -std=c99 -o solution solution.c
./solution < tests/tc1.in
```
