# LeetCode 3530 — Maximum Profit from Valid Topological Order in DAG

| Attribute | Details |
| :--- | :--- |
| **Problem ID** | 3530 |
| **Difficulty** | 🔴 **Hard** |
| **Date** | 29 December 2026 |
| **LeetCode Link** | [Maximum Profit from Valid Topological Order in DAG](https://leetcode.com/problems/maximum-profit-from-valid-topological-order-in-dag/) |
| **YouTube Walkthrough** | [Watch Video on CodeByTushu](https://youtu.be/jkYlBCYV-8k) |
| **Topics / Tags** | `Array`, `Dynamic Programming`, `Bit Manipulation`, `Graph`, `Topological Sort` |
| **Author** | CodeByTushu |

---

## Problem Summary

You are given a Directed Acyclic Graph (DAG) with `n` nodes labeled `0` to `n - 1`, directed edges `edges[i] = [u, v]` (meaning `u` must appear before `v`), and an array `score` where node `v` has value `score[v]`.

Find the **maximum possible total profit** across all valid topological orderings, where the node placed at 1-indexed position `pos` contributes `score[v] * pos`.

---

## Key Intuition & Approach

1. **Prerequisite Bitmask (`pre[v]`)**
   - For each directed edge `u -> v`, set bit `u` in `pre[v]` (`pre[v] |= 1 << u`).
   - A node `v` is eligible to be placed next from state `mask` if and only if:
     - `v` has not been placed yet (`(mask & (1 << v)) == 0`), and
     - all of its prerequisites are already placed (`(pre[v] & mask) == pre[v]`).
2. **Bitmask Dynamic Programming (`dp[mask]`)**
   - Define `dp[mask]` as the maximum profit obtainable after placing exactly the subset of nodes in `mask`.
   - Initialize `dp` to `-1` (unreachable) with `dp[0] = 0`.
   - Because any transition adds one bit to `mask` (`mask -> mask | (1 << v)`), iterating `mask` from `0` to `(1 << n) - 1` naturally processes states in valid dependency order.
   - For each reachable `mask`, the next position is `pos = popcount(mask) + 1`. Try adding every eligible node `v` and maximize `dp[mask | (1 << v)]`.
3. **Final Answer**
   - Return `dp[(1 << n) - 1]`.

---

## Complexity Analysis

- **Time Complexity:** `O(n * 2^n)` — There are `2^n` bitmask states, and for each reachable state we check up to `n` candidate nodes using `O(1)` bitwise operations.
- **Space Complexity:** `O(2^n)` — Auxiliary DP array `dp[1 << n]` plus prerequisite bitmask array `pre[n]`.

---

## Video Timestamps

```text
00:00 Intro
00:44 Problem Understanding
02:32 Observation
04:08 Approach
05:37 Code Explanation
07:18 Code Run
09:02 Time Complexity
09:24 Space Complexity
09:38 Outro
```

---

## Multi-Language Solutions

### Java (`Solution.java`)
```java
/**
 * Problem: LeetCode 3530 - Maximum Profit from Valid Topological Order in DAG
 * Difficulty: Hard
 * Language: Java
 * Author: CodeByTushu
 */
import java.util.Arrays;

class Solution {
    public int maxProfit(int n, int[][] edges, int[] score) {
        int[] pre = new int[n];   // pre[v] = v ke saare parents ka bitmask
        for (int[] e : edges) {
            pre[e[1]] |= (1 << e[0]);
        }

        int full = 1 << n;
        int[] dp = new int[full];
        Arrays.fill(dp, -1);      // -1 = unreachable
        dp[0] = 0;

        for (int mask = 0; mask < full; mask++) {
            if (dp[mask] < 0) continue;

            int pos = Integer.bitCount(mask) + 1;

            for (int v = 0; v < n; v++) {
                if ((mask & (1 << v)) != 0) continue;       // already liya ja chuka
                if ((pre[v] & mask) != pre[v]) continue;    // parents pending hain

                int next = mask | (1 << v);
                dp[next] = Math.max(dp[next], dp[mask] + score[v] * pos);
            }
        }

        return dp[full - 1];
    }
}
```

### Python 3 (`solution.py`)
```python
"""
Problem: LeetCode 3530 - Maximum Profit from Valid Topological Order in DAG
Difficulty: Hard
Language: Python 3
Author: CodeByTushu
"""
from typing import List


class Solution:
    def maxProfit(self, n: int, edges: List[List[int]], score: List[int]) -> int:
        pre = [0] * n
        for u, v in edges:
            pre[v] |= (1 << u)

        full = 1 << n
        dp = [-1] * full
        dp[0] = 0

        for mask in range(full):
            cur = dp[mask]
            if cur < 0:
                continue

            pos = mask.bit_count() + 1

            for v in range(n):
                bit = 1 << v
                if mask & bit:
                    continue
                if (pre[v] & mask) != pre[v]:
                    continue

                nxt = mask | bit
                val = cur + score[v] * pos
                if val > dp[nxt]:
                    dp[nxt] = val

        return dp[full - 1]
```

### C++ (`solution.cpp`)
```cpp
/**
 * Problem: LeetCode 3530 - Maximum Profit from Valid Topological Order in DAG
 * Difficulty: Hard
 * Language: C++
 * Author: CodeByTushu
 */
#include <vector>
#include <algorithm>
using namespace std;

class Solution {
public:
    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        vector<int> pre(n, 0);
        for (const auto& e : edges) {
            pre[e[1]] |= (1 << e[0]);
        }

        int full = 1 << n;
        vector<int> dp(full, -1);
        dp[0] = 0;

        for (int mask = 0; mask < full; mask++) {
            if (dp[mask] < 0) continue;

            int pos = __builtin_popcount(mask) + 1;

            for (int v = 0; v < n; v++) {
                if ((mask & (1 << v)) != 0) continue;
                if ((pre[v] & mask) != pre[v]) continue;

                int next = mask | (1 << v);
                dp[next] = max(dp[next], dp[mask] + score[v] * pos);
            }
        }

        return dp[full - 1];
    }
};
```

### JavaScript (`solution.js`)
```javascript
/**
 * Problem: LeetCode 3530 - Maximum Profit from Valid Topological Order in DAG
 * Difficulty: Hard
 * Language: JavaScript
 * Author: CodeByTushu
 */
/**
 * @param {number} n
 * @param {number[][]} edges
 * @param {number[]} score
 * @return {number}
 */
var maxProfit = function(n, edges, score) {
    const pre = new Int32Array(n);
    for (const [u, v] of edges) {
        pre[v] |= (1 << u);
    }

    const full = 1 << n;
    const dp = new Int32Array(full).fill(-1);
    dp[0] = 0;

    const popcount = (x) => {
        let c = 0;
        while (x) {
            x &= x - 1;
            c++;
        }
        return c;
    };

    for (let mask = 0; mask < full; mask++) {
        const cur = dp[mask];
        if (cur < 0) continue;

        const pos = popcount(mask) + 1;

        for (let v = 0; v < n; v++) {
            const bit = 1 << v;
            if ((mask & bit) !== 0) continue;
            if ((pre[v] & mask) !== pre[v]) continue;

            const next = mask | bit;
            const val = cur + score[v] * pos;
            if (val > dp[next]) {
                dp[next] = val;
            }
        }
    }

    return dp[full - 1];
};
```
