# P02 – Round-Robin Answer-Script Evaluation

| | |
|---|---|
| **Topic** | Stack and Queue |
| **Data structure** | Circular queue |
| **Language** | C (C99) |
| **Source code** | [`solution.c`](solution.c) |
| **Test cases** | [`tests/`](tests/) – 4 test cases (`tcN.in` input, `tcN.out` expected output) |

## Problem Statement
After an exam, `n` answer scripts are waiting for one evaluator. To be fair, the evaluator works on a script for at most one *time slice* of `q` minutes. If the script is not finished, it goes to the back of the queue and the next script is taken. Simulate this round-robin evaluation, print the timeline, and then list the scripts in order of completion with each script's completion time and waiting time, plus the averages.

## Input Format
- First line: `n q` (number of scripts, time slice in minutes).
- Next `n` lines: `id burst` (script id and total minutes of evaluation needed).

## Output Format
- The timeline, one line per slice: `t=start-end  Script id evaluated for x min` followed by `(remaining r)` or `-> COMPLETED`.
- A completion-order table (Rank, Script, Burst, Completion, Waiting), the number of slices, the average turnaround and average waiting time.

## Constraints and Assumptions
1 ≤ n ≤ 50, q ≥ 1, burst ≥ 1. All scripts are available at time 0. Waiting time = completion time − burst.

## Algorithm
1. Insert all scripts into a circular queue in the given order.
2. While the queue is not empty: dequeue a script, evaluate it for `min(q, remaining)` minutes, advance the clock.
3. If minutes remain, enqueue the script again; otherwise record its completion time.
4. After the simulation, sort the scripts by completion time (ties by smaller id) using selection sort.
5. Print the table and the averages (sum of completion times / n and sum of waiting times / n).

## Explanation of the Program
- The queue is an array of `n` slots. `enqueue` writes to `(front + count) % n` and `dequeue` moves `front` to `(front + 1) % n`, so slots are reused (circular).
- At most `n` scripts are ever in the queue, so `n` slots are enough and it can never overflow.
- `slices` counts how many times a script was taken from the queue; it equals the sum of ceil(burst / q) over all scripts.

## Sample Input (`tests/tc1.in`)
```text
4 4
101 10
102 5
103 8
104 3
```

## Sample Output (`tests/tc1.out`)
```text
Evaluation timeline (time slice = 4 minutes)
t=  0-  4  Script 101 evaluated for 4 min  (remaining 6)
t=  4-  8  Script 102 evaluated for 4 min  (remaining 1)
t=  8- 12  Script 103 evaluated for 4 min  (remaining 4)
t= 12- 15  Script 104 evaluated for 3 min  -> COMPLETED
t= 15- 19  Script 101 evaluated for 4 min  (remaining 2)
t= 19- 20  Script 102 evaluated for 1 min  -> COMPLETED
t= 20- 24  Script 103 evaluated for 4 min  -> COMPLETED
t= 24- 26  Script 101 evaluated for 2 min  -> COMPLETED

Completion order
Rank  Script   Burst  Completion  Waiting
1     104      3      15          12
2     102      5      20          15
3     103      8      24          16
4     101      10     26          16

Total slices used : 8
Average turnaround: 21.25 minutes
Average waiting   : 14.75 minutes
```

## Test Cases
| Test | What it checks |
|------|----------------|
| tc1 | 4 scripts, slice 4 minutes: several scripts need more than one turn |
| tc2 | Slice larger than every script: behaves like first come first served |
| tc3 | 5 scripts, slice 2 minutes: many rotations of the circular queue |
| tc4 | Single script that needs many slices |

## Complexity Analysis
| | |
|---|---|
| **Time** | O(n²) for the selection sort + O(S) for the simulation, where S = number of slices |
| **Space** | O(n) |

## How to Run
```bash
gcc -Wall -Wextra -std=c99 -o solution solution.c
./solution < tests/tc1.in
```
