# P11 – Parking-Permit Table

| | |
|---|---|
| **Topic** | Hashing |
| **Data structure** | Linear probing |
| **Language** | C (C99) |
| **Source code** | [`solution.c`](solution.c) |
| **Test cases** | [`tests/`](tests/) – 3 test cases (`tcN.in` input, `tcN.out` expected output) |

## Problem Statement
A college parking office stores permit numbers in a hash table of fixed size using `hash(k) = k mod size` and *linear probing* to resolve collisions. Support adding, finding and removing a permit and displaying the table. Removal must not break later searches, so a removed slot is marked with a *tombstone*.

## Input Format
- First line: table size.
- Then commands until end of input: `ADD p`, `FIND p`, `REMOVE p`, `SHOW`.

## Output Format
- `ADD`: hash value, slot used and number of probes (and whether a deleted slot was reused), `already exists` or `table is full`.
- `FIND`: slot and probes, or `not found`. `REMOVE`: tombstone message. `SHOW`: every slot (`--` empty, `<deleted>`, or the permit).

## Constraints and Assumptions
Table size ≤ 50, permit numbers are non-negative integers.

## Algorithm
1. Slot states: EMPTY, USED, DELETED (tombstone).
2. **ADD**: probe `(h + i) mod size` for i = 0,1,2,…; stop at the first EMPTY slot; remember the first DELETED slot seen; if the key is found, it is a duplicate. Insert into the first tombstone if there was one, otherwise into the EMPTY slot.
3. **FIND**: probe until the key is found or an EMPTY slot is reached; DELETED slots are *skipped*, not treated as the end of the chain.
4. **REMOVE**: find the key and mark its slot DELETED.

## Explanation of the Program
- If a removed slot were simply set back to EMPTY, a later FIND would stop there and miss keys that were inserted after a collision. Test 1 shows this: after removing 17, key 24 is still found because the search passes over the tombstone.
- Test 2 fills the table and shows that a tombstone can be reused when the table has no EMPTY slot left.

## Sample Input (`tests/tc1.in`)
```text
7
ADD 10
ADD 17
ADD 24
SHOW
FIND 24
REMOVE 17
FIND 24
ADD 31
SHOW
REMOVE 99
```

## Sample Output (`tests/tc1.out`)
```text
Hash table created: size 7, hash(k) = k mod 7
ADD 10: hash = 3, stored in slot 3 after 1 probe(s)
ADD 17: hash = 3, stored in slot 4 after 2 probe(s)
ADD 24: hash = 3, stored in slot 5 after 3 probe(s)
Table:
  [0] --
  [1] --
  [2] --
  [3] 10
  [4] 17
  [5] 24
  [6] --
FIND 24: found at slot 5 after 3 probe(s)
REMOVE 17: slot 4 marked as deleted (tombstone)
FIND 24: found at slot 5 after 3 probe(s)
ADD 31: hash = 3, stored in slot 4 after 2 probe(s) (reused a deleted slot)
Table:
  [0] --
  [1] --
  [2] --
  [3] 10
  [4] 31
  [5] 24
  [6] --
REMOVE 99: not found
```

## Test Cases
| Test | What it checks |
|------|----------------|
| tc1 | Collisions, tombstone left by REMOVE, search past a tombstone, tombstone reuse |
| tc2 | Table becomes full, then a slot is freed and reused |
| tc3 | Wrap-around probing, duplicate permit and unsuccessful search |

## Complexity Analysis
| | |
|---|---|
| **Time** | Average O(1) per operation, worst case O(size) |
| **Space** | O(size) |

## How to Run
```bash
gcc -Wall -Wextra -std=c99 -o solution solution.c
./solution < tests/tc1.in
```
