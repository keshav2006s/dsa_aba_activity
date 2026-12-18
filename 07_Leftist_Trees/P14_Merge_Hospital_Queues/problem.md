# P14 – Merging Two Hospitals' Queues

| | |
|---|---|
| **Topic** | Leftist Trees |
| **Data structure** | Leftist trees |
| **Language** | C (C99) |
| **Source code** | [`solution.c`](solution.c) |
| **Test cases** | [`tests/`](tests/) – 4 test cases (`tcN.in` input, `tcN.out` expected output) |

## Problem Statement
Two hospitals each keep their waiting patients in a priority queue ordered by severity (1 = most critical). When one hospital closes for the day, the two queues must be merged quickly into a single queue so that patients are treated in correct severity order. Build the queue of each hospital, merge them, and print the treatment order together with the hospital each patient came from.

## Input Format
- First line: `n m` (patients in hospital A, patients in hospital B).
- Next `n` lines (hospital A), then `m` lines (hospital B): `name severity`.

## Output Format
- The size and most critical patient of A, of B and of the merged queue, then the full treatment order with severity and hospital.

## Constraints and Assumptions
0 ≤ n, m ≤ 50. Patients with equal severity: hospital A first, then arrival order.

## Algorithm
1. **Linear-time build**: make every patient a one-node leftist tree and put all of them in a queue; repeatedly take two trees from the front, merge them and put the result at the back, until only one tree is left. This takes O(n), faster than n separate insertions (O(n log n)).
2. **Merge** the two hospital trees with one call to `merge`, O(log n).
3. **Treat** patients by repeatedly removing the root and merging its two subtrees.

## Explanation of the Program
- Merging two leftist trees does not copy any patient; it only re-links pointers along the right paths, which is why the merge is so cheap compared with inserting one queue into the other.
- Tests 2 and 3 check the empty-queue cases and test 4 checks the tie rule.

## Sample Input (`tests/tc1.in`)
```text
4 3
Ravi 2
Meena 1
Kiran 3
Divya 2
Arun 1
Sita 3
Vikram 2
```

## Sample Output (`tests/tc1.out`)
```text
Hospital A: 4 patient(s), most critical: Meena (severity 1)
Hospital B: 3 patient(s), most critical: Arun (severity 1)

Merged queue: 7 patient(s), most critical: Meena (severity 1)

Treatment order
   1. Meena      severity 1  (hospital A)
   2. Arun       severity 1  (hospital B)
   3. Ravi       severity 2  (hospital A)
   4. Divya      severity 2  (hospital A)
   5. Vikram     severity 2  (hospital B)
   6. Kiran      severity 3  (hospital A)
   7. Sita       severity 3  (hospital B)
```

## Test Cases
| Test | What it checks |
|------|----------------|
| tc1 | Hospital A has 4 patients, hospital B has 3; merge and treat in severity order |
| tc2 | Hospital B is empty (merge with an empty queue) |
| tc3 | Both hospitals are empty |
| tc4 | All patients have the same severity: hospital A first, then arrival order |

## Complexity Analysis
| | |
|---|---|
| **Time** | Build O(n); merge O(log n); each treatment step O(log n) |
| **Space** | O(n) |

## How to Run
```bash
gcc -Wall -Wextra -std=c99 -o solution solution.c
./solution < tests/tc1.in
```
