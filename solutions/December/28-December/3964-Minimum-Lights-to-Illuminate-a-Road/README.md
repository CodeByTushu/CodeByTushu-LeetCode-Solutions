# LeetCode 3964 — Minimum Lights to Illuminate a Road

| Attribute | Details |
| :--- | :--- |
| **Problem ID** | 3964 |
| **Difficulty** | 🟡 **Medium** |
| **Date** | 28 December 2026 |
| **LeetCode Link** | [Minimum Lights to Illuminate a Road](https://leetcode.com/problems/minimum-lights-to-illuminate-a-road/) |
| **YouTube Walkthrough** | [Watch Video on CodeByTushu](https://youtu.be/NDNy6uIO5g4) |
| **Topics / Tags** | `Array`, `Prefix Sum`, `Difference Array`, `Greedy` |
| **Author** | CodeByTushu |

---

## Problem Summary

You are given an integer array `lights` of length `n` representing a road with positions `0` through `n - 1`. An existing light at index `i` with value `lights[i] > 0` illuminates every position in the clamped interval `[max(0, i - lights[i]), min(n - 1, i + lights[i])]`.

Determine the **minimum number of additional lights** (each with coverage radius `1`, illuminating `[p - 1, p + 1]`) needed so that every position along the road is illuminated.

---

## Key Intuition & Approach

1. **Mark Existing Coverage with a Difference Array (`O(n)`)**
   - Allocate `diff` of size `n + 1`.
   - For each index `i` where `lights[i] > 0`, compute the clamped interval `[l, r]` and apply `diff[l]++` and `diff[r + 1]--`.
2. **Compute Illuminated Positions with a Prefix Sum (`O(n)`)**
   - Sweep left to right accumulating `run += diff[i]`.
   - Position `i` is already illuminated (`covered[i] = true`) if and only if `run > 0`.
3. **Greedy Left-to-Right Placement (`O(n)`)**
   - Scan with index `i = 0`.
   - If `covered[i]` is `true`, advance `i++`.
   - Otherwise, `i` is the leftmost dark position. Placing a new radius-1 light at `i + 1` covers `[i, i + 2]`—the farthest right possible while still covering `i`. Increment `count++` and jump `i += 3`.

---

## Complexity Analysis

- **Time Complexity:** `O(n)` — Three linear passes: difference array interval marking `O(n)`, prefix sum coverage array `O(n)`, and greedy left-to-right placement sweep `O(n)`.
- **Space Complexity:** `O(n)` — Auxiliary arrays `diff[n + 1]` and `covered[n]`, achieving `190.72 MB` (**Beats 96.00%**) on LeetCode.

---

## Video Timestamps

```text
00:00 Intro
00:42 Problem Understanding
02:35 Observation
04:21 Approach
05:28 Code Explanation
06:37 Code Run
08:01 Time Complexity
08:25 Space Complexity
08:41 Outro
```

---

## Multi-Language Solutions

### Java (`Solution.java`)
```java
/**
 * Problem: LeetCode 3964 - Minimum Lights to Illuminate a Road
 * Difficulty: Medium
 * Language: Java
 * Author: CodeByTushu
 */
class Solution {
    public int minLights(int[] lights) {
        int n = lights.length;
        int[] diff = new int[n + 1];

        // existing bulbs ka coverage difference array mein mark karo
        for (int i = 0; i < n; i++) {
            if (lights[i] > 0) {
                int l = Math.max(0, i - lights[i]);
                int r = Math.min(n - 1, i + lights[i]);
                diff[l]++;
                diff[r + 1]--;
            }
        }

        boolean[] covered = new boolean[n];
        int run = 0;
        for (int i = 0; i < n; i++) {
            run += diff[i];
            covered[i] = run > 0;
        }

        int count = 0;
        int i = 0;
        while (i < n) {
            if (covered[i]) {
                i++;
            } else {
                count++;
                i += 3;   // bulb i+1 par lagao, [i, i+2] cover ho gaye
            }
        }

        return count;
    }
}
```

### Python 3 (`solution.py`)
```python
"""
Problem: LeetCode 3964 - Minimum Lights to Illuminate a Road
Difficulty: Medium
Language: Python 3
Author: CodeByTushu
"""
from typing import List


class Solution:
    def minLights(self, lights: List[int]) -> int:
        n = len(lights)
        diff = [0] * (n + 1)

        for i, v in enumerate(lights):
            if v > 0:
                l = max(0, i - v)
                r = min(n - 1, i + v)
                diff[l] += 1
                diff[r + 1] -= 1

        covered = [False] * n
        run = 0
        for i in range(n):
            run += diff[i]
            covered[i] = run > 0

        count = 0
        i = 0
        while i < n:
            if covered[i]:
                i += 1
            else:
                count += 1
                i += 3

        return count
```

### C++ (`solution.cpp`)
```cpp
/**
 * Problem: LeetCode 3964 - Minimum Lights to Illuminate a Road
 * Difficulty: Medium
 * Language: C++
 * Author: CodeByTushu
 */
#include <vector>
#include <algorithm>
using namespace std;

class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = static_cast<int>(lights.size());
        vector<int> diff(n + 1, 0);

        for (int i = 0; i < n; i++) {
            if (lights[i] > 0) {
                int l = max(0, i - lights[i]);
                int r = min(n - 1, i + lights[i]);
                diff[l]++;
                diff[r + 1]--;
            }
        }

        vector<bool> covered(n, false);
        int run = 0;
        for (int i = 0; i < n; i++) {
            run += diff[i];
            covered[i] = (run > 0);
        }

        int count = 0;
        int i = 0;
        while (i < n) {
            if (covered[i]) {
                i++;
            } else {
                count++;
                i += 3;
            }
        }

        return count;
    }
};
```

### JavaScript (`solution.js`)
```javascript
/**
 * Problem: LeetCode 3964 - Minimum Lights to Illuminate a Road
 * Difficulty: Medium
 * Language: JavaScript
 * Author: CodeByTushu
 */
/**
 * @param {number[]} lights
 * @return {number}
 */
var minLights = function(lights) {
    const n = lights.length;
    const diff = new Int32Array(n + 1);

    for (let i = 0; i < n; i++) {
        if (lights[i] > 0) {
            const l = Math.max(0, i - lights[i]);
            const r = Math.min(n - 1, i + lights[i]);
            diff[l]++;
            diff[r + 1]--;
        }
    }

    const covered = new Uint8Array(n);
    let run = 0;
    for (let i = 0; i < n; i++) {
        run += diff[i];
        covered[i] = run > 0 ? 1 : 0;
    }

    let count = 0;
    let i = 0;
    while (i < n) {
        if (covered[i]) {
            i++;
        } else {
            count++;
            i += 3;
        }
    }

    return count;
};
```
