# LeetCode 1796 — Second Largest Digit in a String

| Attribute | Details |
| :--- | :--- |
| **Problem ID** | 1796 |
| **Difficulty** | 🟢 **Easy** |
| **Date** | 02 January 2027 (2027 Series Day 2 🚀) |
| **LeetCode Link** | [Second Largest Digit in a String](https://leetcode.com/problems/second-largest-digit-in-a-string/) |
| **YouTube Walkthrough** | [Watch Video on CodeByTushu](https://youtu.be/Ckki4hwVwhc) |
| **Topics / Tags** | `Hash Table`, `String` |
| **Author** | CodeByTushu |

---

## Problem Summary

Given an alphanumeric string `s` (consisting of lowercase English letters and digits), return the **second largest numerical digit** that appears in `s`, or `-1` if it does not exist.

### Examples
- **Example 1:** `s = "dfa12321afd"` → `2` (distinct digits: `1, 2, 3`).
- **Example 2:** `s = "abc1111"` → `-1` (only digit `1` appears).

### Constraints
- `1 <= s.length <= 500`
- `s` consists of only lowercase English letters and digits.

---

## Key Intuition & Approach

- Track the two largest **distinct** digits seen so far using two variables: `first = -1` and `second = -1`.
- For each character `c` in `s`:
  - Ignore non-digit characters.
  - Convert digit character `c` to integer `d = c - '0'`.
  - If `d > first`: shift `second = first`, then update `first = d`.
  - Else if `d < first && d > second`: update `second = d` (ensures duplicates of `first` never overwrite `second`).
- Return `second` at the end (remains `-1` if fewer than 2 distinct digits exist).

---

## Complexity Analysis

- **Time Complexity:** `O(n)` — Single pass over string `s` with `O(1)` digit check and comparisons.
  - Official LeetCode Java Runtime: `2 ms` (**Beats 82.64%**).
- **Space Complexity:** `O(1)` algorithm state (`O(n)` in Java only because `s.toCharArray()` allocates a char array; Python, C++, and JavaScript use strict `O(1)`).
  - Official LeetCode Java Memory: `43.41 MB` (**Beats 10.16%**).

---

## Video Timestamps

```text
00:00 Intro
00:52 Problem Understanding
02:13 Observation
03:32 Approach
04:35 Code Explanation
06:33 Code Run
08:53 Time Complexity
09:14 Space Complexity
09:43 Outro
```

---

## Multi-Language Solutions

### Java (`Solution.java`)
```java
/**
 * Problem: LeetCode 1796 - Second Largest Digit in a String
 * Difficulty: Easy
 * Language: Java
 * Author: CodeByTushu
 */
class Solution {
    public int secondHighest(String s) {
        int first = -1, second = -1;

        for (char c : s.toCharArray()) {
            if (Character.isDigit(c)) {
                int d = c - '0';

                if (d > first) {
                    second = first;
                    first = d;
                } else if (d < first && d > second) {
                    second = d;
                }
            }
        }

        return second;
    }
}
```

### Python 3 (`solution.py`)
```python
"""
Problem: LeetCode 1796 - Second Largest Digit in a String
Difficulty: Easy
Language: Python 3
Author: CodeByTushu
"""


class Solution:
    def secondHighest(self, s: str) -> int:
        first, second = -1, -1

        for c in s:
            if c.isdigit():
                d = int(c)

                if d > first:
                    second = first
                    first = d
                elif second < d < first:
                    second = d

        return second
```

### C++ (`solution.cpp`)
```cpp
/**
 * Problem: LeetCode 1796 - Second Largest Digit in a String
 * Difficulty: Easy
 * Language: C++
 * Author: CodeByTushu
 */
#include <cctype>
#include <string>

using namespace std;

class Solution {
public:
    int secondHighest(string s) {
        int first = -1, second = -1;

        for (char c : s) {
            if (isdigit(static_cast<unsigned char>(c))) {
                int d = c - '0';

                if (d > first) {
                    second = first;
                    first = d;
                } else if (d < first && d > second) {
                    second = d;
                }
            }
        }

        return second;
    }
};
```

### JavaScript (`solution.js`)
```javascript
/**
 * Problem: LeetCode 1796 - Second Largest Digit in a String
 * Difficulty: Easy
 * Language: JavaScript
 * Author: CodeByTushu
 */
/**
 * @param {string} s
 * @return {number}
 */
var secondHighest = function(s) {
    let first = -1, second = -1;

    for (const c of s) {
        if (c >= '0' && c <= '9') {
            const d = c.charCodeAt(0) - 48;

            if (d > first) {
                second = first;
                first = d;
            } else if (d < first && d > second) {
                second = d;
            }
        }
    }

    return second;
};
```
