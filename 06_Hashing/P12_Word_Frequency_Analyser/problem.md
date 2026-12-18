# P12 – Word-Frequency Analyser

| | |
|---|---|
| **Topic** | Hashing |
| **Data structure** | Separate chaining |
| **Language** | C (C99) |
| **Source code** | [`solution.c`](solution.c) |
| **Test cases** | [`tests/`](tests/) – 3 test cases (`tcN.in` input, `tcN.out` expected output) |

## Problem Statement
Given a piece of text, count how many times each word occurs, ignoring case and punctuation. Store the words in a hash table with 7 buckets using *separate chaining* (every bucket is a linked list). Print the table, the longest chain and the `K` most frequent words.

## Input Format
- First line: `K`.
- The remaining input is free text until end of input.

## Output Format
- Total words, distinct words, the content of every bucket as `word(count)`, the longest chain and the top-K list (highest count first, ties in alphabetical order).

## Constraints and Assumptions
A word is a run of letters; case is ignored; words are truncated to 31 letters.

## Algorithm
1. Hash function: `h = h * 31 + character` over the word, then `h mod 7`.
2. On a word: go to its bucket and walk the chain; if the word exists increase its count, otherwise append a new node at the end of the chain.
3. After reading the text, collect all nodes in an array and sort it by (count descending, word ascending) with `qsort`.
4. Print the first `min(K, distinct)` entries.

## Explanation of the Program
- Different words with the same hash end up in the same chain (a collision); the chain keeps them all.
- Test 3 uses `Hello HELLO hello World`: the three spellings are one word because of lower-casing, and `K` larger than the number of distinct words just prints them all.

## Sample Input (`tests/tc1.in`)
```text
3
The quick brown fox jumps over the lazy dog. The fox was quick!
```

## Sample Output (`tests/tc1.out`)
```text
Total words    : 13
Distinct words : 9

Hash table (7 buckets, separate chaining)
  Bucket 0: was(1)
  Bucket 1: the(3) brown(1)
  Bucket 2: empty
  Bucket 3: jumps(1) over(1)
  Bucket 4: quick(2)
  Bucket 5: empty
  Bucket 6: fox(2) lazy(1) dog(1)
Longest chain  : bucket 6 with 3 word(s)

Top 3 word(s) by frequency
  1. the        3
  2. fox        2
  3. quick      2
```

## Test Cases
| Test | What it checks |
|------|----------------|
| tc1 | A classic sentence with punctuation and mixed case, top 3 words |
| tc2 | Longer text about data structures, top 5 words |
| tc3 | Same word in different cases; K larger than the number of distinct words |

## Complexity Analysis
| | |
|---|---|
| **Time** | Average O(1 + α) per word, where α = distinct words / 7 (it is O(1) when the table size grows with the number of words); the final sort is O(D log D) |
| **Space** | O(D), D = number of distinct words |

## How to Run
```bash
gcc -Wall -Wextra -std=c99 -o solution solution.c
./solution < tests/tc1.in
```
