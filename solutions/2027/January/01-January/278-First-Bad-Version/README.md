# LeetCode 278 — First Bad Version

| Attribute | Details |
| :--- | :--- |
| **Problem ID** | 278 |
| **Difficulty** | 🟢 **Easy** |
| **Date** | 01 January 2027 (2027 Series Day 1 🚀) |
| **LeetCode Link** | [First Bad Version](https://leetcode.com/problems/first-bad-version/) |
| **YouTube Walkthrough** | [Watch Video on CodeByTushu](https://youtu.be/V3NUsHmUiLg) |
| **Topics / Tags** | `Binary Search`, `Interactive` |
| **Author** | CodeByTushu |

---

## Problem Summary

You have `n` versions `[1, 2, ..., n]`. Once a version becomes bad, **every subsequent version is also bad** (monotonic sequence: `false, false, ..., false, true, true, ...`).

Given an API `isBadVersion(version)`, find the **first bad version** while minimizing the number of API calls.

### Examples
- **Example 1:** `n = 5, bad = 4` → `4`
- **Example 2:** `n = 1, bad = 1` → `1`

### Constraints
- `1 <= bad <= n <= 2^31 - 1`

---

## Key Intuition & Approach

- Because versions form a monotonic `good -> bad` transition, we use **Binary Search** on `[1, n]`.
- Compute `mid = left + (right - left) / 2` to avoid 32-bit signed integer overflow when `n` approaches `2^31 - 1`.
- If `isBadVersion(mid)` is `true`, the first bad version is at `mid` or to its left → set `right = mid`.
- Otherwise, `mid` is good, so the first bad version lies strictly to its right → set `left = mid + 1`.
- When `left == right`, `left` is the exact first bad version.

---

## Complexity Analysis

- **Time Complexity:** `O(log n)` — Halves `[left, right]` in each iteration (~31 API calls max even for `n = 2^31 - 1`).
  - Official LeetCode Java Runtime: `13 ms` (**Beats 99.88%**).
- **Space Complexity:** `O(1)` — Only three primitive integer variables (`left`, `right`, `mid`).
  - Official LeetCode Java Memory: `41.72 MB` (**Beats 17.58%**).

---

## Video Timestamps

```text
00:00 Intro
01:08 Problem Understanding
02:56 Observation
04:13 Approach
05:37 Code Explanation
07:24 Code Run
09:33 Time Complexity
10:02 Space Complexity
10:26 Outro
```

---

## Multi-Language Solutions

### Java (`Solution.java`)
```java
/**
 * Problem: LeetCode 278 - First Bad Version
 * Difficulty: Easy
 * Language: Java
 * Author: CodeByTushu
 */
/* The isBadVersion API is defined in the parent class VersionControl.
      boolean isBadVersion(int version); */

public class Solution extends VersionControl {
    public int firstBadVersion(int n) {
        int left = 1, right = n;

        while (left < right) {
            int mid = left + (right - left) / 2;

            if (isBadVersion(mid)) {
                right = mid;       // mid bad hai, pehla bad mid ya usse pehle hai
            } else {
                left = mid + 1;    // mid good hai, pehla bad iske baad hai
            }
        }

        return left;
    }
}
```

### Python 3 (`solution.py`)
```python
"""
Problem: LeetCode 278 - First Bad Version
Difficulty: Easy
Language: Python 3
Author: CodeByTushu
"""
# The isBadVersion API is already defined for you.
# def isBadVersion(version: int) -> bool:


class Solution:
    def firstBadVersion(self, n: int) -> int:
        left, right = 1, n

        while left < right:
            mid = left + (right - left) // 2

            if isBadVersion(mid):
                right = mid
            else:
                left = mid + 1

        return left
```

### C++ (`solution.cpp`)
```cpp
/**
 * Problem: LeetCode 278 - First Bad Version
 * Difficulty: Easy
 * Language: C++
 * Author: CodeByTushu
 */
// The API isBadVersion is defined for you.
// bool isBadVersion(int version);

class Solution {
public:
    int firstBadVersion(int n) {
        int left = 1, right = n;

        while (left < right) {
            int mid = left + (right - left) / 2;

            if (isBadVersion(mid)) {
                right = mid;
            } else {
                left = mid + 1;
            }
        }

        return left;
    }
};
```

### JavaScript (`solution.js`)
```javascript
/**
 * Problem: LeetCode 278 - First Bad Version
 * Difficulty: Easy
 * Language: JavaScript
 * Author: CodeByTushu
 */
/**
 * Definition for isBadVersion()
 *
 * @param {integer} version number
 * @return {boolean} whether the version is bad
 * isBadVersion = function(version) {
 *     ...
 * };
 */

/**
 * @param {function} isBadVersion()
 * @return {function}
 */
var solution = function(isBadVersion) {
    /**
     * @param {integer} n Total versions
     * @return {integer} The first bad version
     */
    return function(n) {
        let left = 1, right = n;

        while (left < right) {
            const mid = left + Math.floor((right - left) / 2);

            if (isBadVersion(mid)) {
                right = mid;
            } else {
                left = mid + 1;
            }
        }

        return left;
    };
};
```
