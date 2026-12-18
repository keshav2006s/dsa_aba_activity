# P01 – Mini-Markup Tag Validator

| | |
|---|---|
| **Topic** | Stack and Queue |
| **Data structure** | Stack |
| **Language** | C (C99) |
| **Source code** | [`solution.c`](solution.c) |
| **Test cases** | [`tests/`](tests/) – 3 test cases (`tcN.in` input, `tcN.out` expected output) |

## Problem Statement
A small web-page editor stores text in a mini-markup language. A tag is written `<name>` (opening), `</name>` (closing) or `<name/>` (self-closing, needs no partner). A line is *well-formed* only if every opening tag is closed by the matching closing tag and the tags are nested correctly. For each line of markup, report whether it is valid. If it is valid, print the maximum nesting depth; otherwise print the reason and the position of the first error.

## Input Format
- First line: `T`, the number of lines to check.
- Next `T` lines: one markup string per line (up to 1000 characters).

## Output Format
- `Line k: VALID (maximum nesting depth d)`, or
- `Line k: INVALID - <reason>` where the reason is one of: wrong closing tag, closing tag with no opening tag, unclosed tag, unterminated tag, empty tag name.

## Constraints and Assumptions
Tag names up to 31 characters, nesting depth up to 100. Positions are 1-based character positions of the `<` that caused the error.

## Algorithm
1. Create an empty stack of tag names.
2. Scan the line from left to right. Skip ordinary text; at every `<` read the tag up to the next `>`.
3. Opening tag: push its name and update the maximum depth.
4. Self-closing tag (`<br/>`): ignore it, nothing is pushed.
5. Closing tag: if the stack is empty report *no opening tag*; if the top name is different report *expected </top> but found </name>*; otherwise pop.
6. At the end of the line, a non-empty stack means some tag was never closed (report the one on top); an empty stack means the line is VALID.

## Explanation of the Program
- `stk` is an array-based stack of strings and `top` is its index.
- `validate()` does the whole scan for one line and returns at the first error, so only the first problem of a line is reported.
- The stack is the right tool because the most recently opened tag must be the first one closed (last in, first out).
- `main()` reads `T`, then reads every line with `fgets` (so spaces inside a line are kept) and calls `validate()`.

## Sample Input (`tests/tc1.in`)
```text
5
<html><body><p>Hello</p></body></html>
<b><i>text</b></i>
<div><br/></div>
</p>
<a><b>
```

## Sample Output (`tests/tc1.out`)
```text
Line 1: VALID (maximum nesting depth 3)
Line 2: INVALID - expected </i> but found </b> at position 11
Line 3: VALID (maximum nesting depth 1)
Line 4: INVALID - closing tag </p> at position 1 has no opening tag
Line 5: INVALID - tag <b> is never closed
```

## Test Cases
| Test | What it checks |
|------|----------------|
| tc1 | Valid nested page, wrong closing order, self-closing tag, stray closing tag, unclosed tag |
| tc2 | Lists, an unclosed tag before a closing tag, text without tags, unterminated tag |
| tc3 | Deep nesting, mismatched pair, empty tag name |

## Complexity Analysis
| | |
|---|---|
| **Time** | O(L) per line, where L is the length of the line (every character is visited once; push and pop are O(1)) |
| **Space** | O(D), where D is the maximum nesting depth (the stack) |

## How to Run
```bash
gcc -Wall -Wextra -std=c99 -o solution solution.c
./solution < tests/tc1.in
```
