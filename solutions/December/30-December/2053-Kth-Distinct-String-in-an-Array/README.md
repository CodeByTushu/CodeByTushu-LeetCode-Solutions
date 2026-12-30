# LeetCode 2053 — Kth Distinct String in an Array

| Attribute | Details |
| :--- | :--- |
| **Problem ID** | 2053 |
| **Difficulty** | 🟢 **Easy** |
| **Date** | 30 December 2026 |
| **LeetCode Link** | [Kth Distinct String in an Array](https://leetcode.com/problems/kth-distinct-string-in-an-array/) |
| **YouTube Walkthrough** | [Watch Video on CodeByTushu](https://youtu.be/N4tLAMlXIYM) |
| **Topics / Tags** | `Array`, `Hash Table`, `String`, `Counting` |
| **Author** | CodeByTushu |

---

## Problem Summary

A **distinct string** is a string that appears **only once** in an array.

Given an array of strings `arr` and an integer `k`, return the **`k`th distinct string** present in `arr` in the order in which the strings appear. If there are fewer than `k` distinct strings, return an empty string `""`.

### Examples
- **Example 1:** `arr = ["d","b","c","b","c","a"], k = 2` → `"a"` (distinct strings in order: `"d"`, `"a"`).
- **Example 2:** `arr = ["aaa","aa","a"], k = 1` → `"aaa"`.
- **Example 3:** `arr = ["a","b","a"], k = 3` → `""` (only `"b"` is distinct).

### Constraints
- `1 <= k <= arr.length <= 1000`
- `1 <= arr[i].length <= 5`
- `arr[i]` consists of lowercase English letters.

---

## Key Intuition & Approach

1. **Pass 1 — Build Frequency Map**
   - Count occurrences of every string in `arr` using a hash map (`HashMap` in Java, `Counter` in Python, `unordered_map` in C++, `Map` in JavaScript).
2. **Pass 2 — Preserve Original Order**
   - Traverse `arr` from left to right again.
   - Whenever `freq[s] == 1`, decrement `k`.
   - As soon as `k == 0`, return `s`.
3. **Fallback**
   - If the loop completes without finding `k` distinct strings, return `""`.

---

## Complexity Analysis

- **Time Complexity:** `O(n * L)` average time (effectively `O(n)` since `arr[i].length <= 5`).
  - Official LeetCode Java Runtime: `7 ms` (**Beats 77.02%**).
- **Space Complexity:** `O(n * L)` auxiliary space (effectively `O(n)` since `arr[i].length <= 5`).
  - Official LeetCode Java Memory: `45.55 MB` (**Beats 70.78%**).

---

## Video Timestamps

```text
00:00 Intro
00:44 Problem Understanding
02:12 Observation
03:42 Approach
04:45 Code Explanation
06:36 Code Run
08:58 Time Complexity
09:41 Space Complexity
10:07 Outro
```

---

## Multi-Language Solutions

### Java (`Solution.java`)
```java
/**
 * Problem: LeetCode 2053 - Kth Distinct String in an Array
 * Difficulty: Easy
 * Language: Java
 * Author: CodeByTushu
 */
import java.util.HashMap;
import java.util.Map;

class Solution {
    public String kthDistinct(String[] arr, int k) {
        Map<String, Integer> freq = new HashMap<>();

        for (String s : arr) {
            freq.put(s, freq.getOrDefault(s, 0) + 1);
        }

        for (String s : arr) {
            if (freq.get(s) == 1) {
                k--;
                if (k == 0) return s;
            }
        }

        return "";
    }
}
```

### Python 3 (`solution.py`)
```python
"""
Problem: LeetCode 2053 - Kth Distinct String in an Array
Difficulty: Easy
Language: Python 3
Author: CodeByTushu
"""
from collections import Counter
from typing import List


class Solution:
    def kthDistinct(self, arr: List[str], k: int) -> str:
        freq = Counter(arr)

        for s in arr:
            if freq[s] == 1:
                k -= 1
                if k == 0:
                    return s

        return ""
```

### C++ (`solution.cpp`)
```cpp
/**
 * Problem: LeetCode 2053 - Kth Distinct String in an Array
 * Difficulty: Easy
 * Language: C++
 * Author: CodeByTushu
 */
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

class Solution {
public:
    string kthDistinct(vector<string>& arr, int k) {
        unordered_map<string, int> freq;

        for (const string& s : arr) {
            freq[s]++;
        }

        for (const string& s : arr) {
            if (freq[s] == 1) {
                k--;
                if (k == 0) return s;
            }
        }

        return "";
    }
};
```

### JavaScript (`solution.js`)
```javascript
/**
 * Problem: LeetCode 2053 - Kth Distinct String in an Array
 * Difficulty: Easy
 * Language: JavaScript
 * Author: CodeByTushu
 */
/**
 * @param {string[]} arr
 * @param {number} k
 * @return {string}
 */
var kthDistinct = function(arr, k) {
    const freq = new Map();

    for (const s of arr) {
        freq.set(s, (freq.get(s) || 0) + 1);
    }

    for (const s of arr) {
        if (freq.get(s) === 1) {
            k--;
            if (k === 0) return s;
        }
    }

    return "";
};
```
