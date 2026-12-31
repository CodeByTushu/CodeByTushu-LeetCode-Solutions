# LeetCode 1791 — Find Center of Star Graph

| Attribute | Details |
| :--- | :--- |
| **Problem ID** | 1791 |
| **Difficulty** | 🟢 **Easy** |
| **Date** | 31 December 2026 (2026 Series Finale 🎉) |
| **LeetCode Link** | [Find Center of Star Graph](https://leetcode.com/problems/find-center-of-star-graph/) |
| **YouTube Walkthrough** | [Watch Video on CodeByTushu](https://youtu.be/XITAo2UYMdw) |
| **Topics / Tags** | `Graph` |
| **Author** | CodeByTushu |

---

## Problem Summary

There is an undirected **star graph** consisting of `n` nodes labeled from `1` to `n`. A star graph has **one center node** and exactly `n - 1` edges connecting the center node with every other node.

Given a 2D integer array `edges` where each `edges[i] = [u_i, v_i]` indicates an edge between `u_i` and `v_i`, return the **center** of the star graph.

---

## Key Intuition & Approach

- Because the center node is connected to **every other node**, it must appear in **every single edge** in `edges`.
- Therefore, the center node is simply the **common endpoint** shared by the very first two edges: `edges[0]` and `edges[1]`.
- Let `a = edges[0][0]` and `b = edges[0][1]`.
  - If `a == edges[1][0]` or `a == edges[1][1]`, return `a`.
  - Otherwise, return `b`.
- No adjacency list, degree array, or loop is needed!

---

## Complexity Analysis

- **Time Complexity:** `O(1)` — True constant time. Only `edges[0]` and `edges[1]` are inspected, performing at most 2 integer comparisons regardless of `n`.
  - Official LeetCode Java Runtime: `0 ms` (**Beats 100.00%**).
- **Space Complexity:** `O(1)` — Only two primitive integer variables (`a` and `b`) are allocated.
  - Official LeetCode Java Memory: `111.02 MB` (**Beats 22.38%**).

---

## Video Timestamps

```text
00:00 Intro
01:04 Problem Understanding
02:31 Observation
03:50 Approach
04:46 Code Explanation
06:04 Code Run
07:57 Time Complexity
08:27 Space Complexity
08:45 Outro
```

---

## Multi-Language Solutions

### Java (`Solution.java`)
```java
/**
 * Problem: LeetCode 1791 - Find Center of Star Graph
 * Difficulty: Easy
 * Language: Java
 * Author: CodeByTushu
 */
class Solution {
    public int findCenter(int[][] edges) {
        int a = edges[0][0], b = edges[0][1];

        if (a == edges[1][0] || a == edges[1][1]) return a;
        return b;
    }
}
```

### Python 3 (`solution.py`)
```python
"""
Problem: LeetCode 1791 - Find Center of Star Graph
Difficulty: Easy
Language: Python 3
Author: CodeByTushu
"""
from typing import List


class Solution:
    def findCenter(self, edges: List[List[int]]) -> int:
        a, b = edges[0]

        if a == edges[1][0] or a == edges[1][1]:
            return a
        return b
```

### C++ (`solution.cpp`)
```cpp
/**
 * Problem: LeetCode 1791 - Find Center of Star Graph
 * Difficulty: Easy
 * Language: C++
 * Author: CodeByTushu
 */
#include <vector>

using namespace std;

class Solution {
public:
    int findCenter(vector<vector<int>>& edges) {
        int a = edges[0][0], b = edges[0][1];

        if (a == edges[1][0] || a == edges[1][1]) return a;
        return b;
    }
};
```

### JavaScript (`solution.js`)
```javascript
/**
 * Problem: LeetCode 1791 - Find Center of Star Graph
 * Difficulty: Easy
 * Language: JavaScript
 * Author: CodeByTushu
 */
/**
 * @param {number[][]} edges
 * @return {number}
 */
var findCenter = function(edges) {
    const [a, b] = edges[0];

    if (a === edges[1][0] || a === edges[1][1]) return a;
    return b;
};
```
