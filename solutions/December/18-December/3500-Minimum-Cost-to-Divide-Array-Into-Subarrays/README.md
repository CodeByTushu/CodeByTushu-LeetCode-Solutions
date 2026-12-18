# 3500. Minimum Cost to Divide Array Into Subarrays

**Difficulty:** 🔴 Hard  
**LeetCode Link:** [https://leetcode.com/problems/minimum-cost-to-divide-array-into-subarrays/](https://leetcode.com/problems/minimum-cost-to-divide-array-into-subarrays/)  
**Video Walkthrough:** [Watch on YouTube](https://youtu.be/slJ071EObnA)  
**Author:** CodeByTushu  

---

## 📝 Problem Statement

You are given two integer arrays, `nums` and `cost`, of the same size, and an integer `k`.

You can divide `nums` into **subarrays**. The cost of the `i`-th subarray consisting of elements `nums[l..r]` is:

- `(nums[0] + nums[1] + ... + nums[r] + k * i) * (cost[l] + cost[l + 1] + ... + cost[r])`

Note that `i` represents the order of the subarray: `1` for the first subarray, `2` for the second, and so on.

Return the **minimum** total cost possible from any valid division.

---

## 📌 Examples

### Example 1
```text
Input: nums = [3,1,4], cost = [4,6,6], k = 1
Output: 110
Explanation:
The minimum total cost possible can be achieved by dividing nums into subarrays [3, 1] and [4].
- The cost of the first subarray [3, 1] is (3 + 1 + 1 * 1) * (4 + 6) = 50.
- The cost of the second subarray [4] is (3 + 1 + 4 + 1 * 2) * 6 = 60.
```

### Example 2
```text
Input: nums = [4,8,5,1,14,2,2,12,1], cost = [7,2,8,4,2,2,1,1,2], k = 7
Output: 985
Explanation:
The minimum total cost possible can be achieved by dividing nums into subarrays [4, 8, 5, 1], [14, 2, 2], and [12, 1].
- Cost of [4, 8, 5, 1]: (4 + 8 + 5 + 1 + 7 * 1) * (7 + 2 + 8 + 4) = 525.
- Cost of [14, 2, 2]: (4 + 8 + 5 + 1 + 14 + 2 + 2 + 7 * 2) * (2 + 2 + 1) = 250.
- Cost of [12, 1]: (4 + 8 + 5 + 1 + 14 + 2 + 2 + 12 + 1 + 7 * 3) * (1 + 2) = 210.
```

---

## 🔒 Constraints

- `1 <= nums.length <= 1000`
- `cost.length == nums.length`
- `1 <= nums[i], cost[i] <= 1000`
- `1 <= k <= 1000`

---

## 💡 Intuition & Approach

1. **Eliminating the Subarray Index `i` via Suffix Cost Shifting**:
   - Directly tracking the subarray index `i` would require a 2D DP state `dp[j][i]`.
   - Notice that every time we start a new subarray at index `j`, **all elements from `j` to `n - 1`** shift down by 1 more subarray order, which adds `k * (cost[j] + ... + cost[n - 1]) = k * (C[n] - C[j])` to the total cost!
   - Thus, the recurrence collapses to a clean **1D DP**:
     `dp[j] = min_{r > j} ( P[r] * (C[r] - C[j]) + k * (C[n] - C[j]) + dp[r] )`
     where `P` and `C` are prefix sum arrays of `nums` and `cost`.

---

## ⏱️ Complexity Analysis

- **Time Complexity:** $\mathcal{O}(n^2)$ — Nested loops over `j` and `r` execute $n(n + 1)/2$ transitions, running in $\sim 34\text{ ms}$ for $n \le 1000$.
- **Space Complexity:** $\mathcal{O}(n)$ — Three 1D arrays `P`, `C`, and `dp` of size `n + 1`.

---

## 💻 Multi-Language Solutions

### ☕ Java (JDK 17)
```java
/**
 * Problem: LeetCode 3500 - Minimum Cost to Divide Array Into Subarrays
 * Difficulty: Hard
 * Language: Java
 * Author: CodeByTushu
 */
import java.util.Arrays;

class Solution {
    public long minimumCost(int[] nums, int[] cost, int k) {
        int n = nums.length;
        long[] P = new long[n + 1];
        long[] C = new long[n + 1];

        for (int i = 0; i < n; i++) {
            P[i + 1] = P[i] + nums[i];
            C[i + 1] = C[i] + cost[i];
        }

        // dp[j] = j se n tak ke elements ko divide karne ka minimum cost
        long[] dp = new long[n + 1];
        Arrays.fill(dp, Long.MAX_VALUE);
        dp[n] = 0;

        for (int j = n - 1; j >= 0; j--) {
            for (int r = j + 1; r <= n; r++) {
                long cur = P[r] * (C[r] - C[j])      // nums prefix ka hissa
                         + (long) k * (C[n] - C[j])  // k * i wala hissa (suffix cost)
                         + dp[r];
                dp[j] = Math.min(dp[j], cur);
            }
        }

        return dp[0];
    }
}
```

### 🐍 Python 3
```python
"""
Problem: LeetCode 3500 - Minimum Cost to Divide Array Into Subarrays
Difficulty: Hard
Language: Python 3
Author: CodeByTushu
"""
from typing import List


class Solution:
    def minimumCost(self, nums: List[int], cost: List[int], k: int) -> int:
        n = len(nums)
        P = [0] * (n + 1)
        C = [0] * (n + 1)

        for i in range(n):
            P[i + 1] = P[i] + nums[i]
            C[i + 1] = C[i] + cost[i]

        INF = 10**18
        dp = [INF] * (n + 1)
        dp[n] = 0

        for j in range(n - 1, -1, -1):
            suffix_cost = k * (C[n] - C[j])
            for r in range(j + 1, n + 1):
                cur = P[r] * (C[r] - C[j]) + suffix_cost + dp[r]
                if cur < dp[j]:
                    dp[j] = cur

        return dp[0]
```

### ⚡ C++ (C++20)
```cpp
/**
 * Problem: LeetCode 3500 - Minimum Cost to Divide Array Into Subarrays
 * Difficulty: Hard
 * Language: C++
 * Author: CodeByTushu
 */
#include <vector>
#include <algorithm>
#include <climits>
using namespace std;

class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = static_cast<int>(nums.size());
        vector<long long> P(n + 1, 0), C(n + 1, 0);

        for (int i = 0; i < n; i++) {
            P[i + 1] = P[i] + nums[i];
            C[i + 1] = C[i] + cost[i];
        }

        vector<long long> dp(n + 1, LLONG_MAX);
        dp[n] = 0;

        for (int j = n - 1; j >= 0; j--) {
            long long suffixCost = static_cast<long long>(k) * (C[n] - C[j]);
            for (int r = j + 1; r <= n; r++) {
                long long cur = P[r] * (C[r] - C[j]) + suffixCost + dp[r];
                dp[j] = min(dp[j], cur);
            }
        }

        return dp[0];
    }
};
```

### 🌐 JavaScript (Node.js ES2022)
```javascript
/**
 * Problem: LeetCode 3500 - Minimum Cost to Divide Array Into Subarrays
 * Difficulty: Hard
 * Language: JavaScript
 * Author: CodeByTushu
 */
/**
 * @param {number[]} nums
 * @param {number[]} cost
 * @param {number} k
 * @return {number}
 */
var minimumCost = function(nums, cost, k) {
    const n = nums.length;
    const P = new Array(n + 1).fill(0);
    const C = new Array(n + 1).fill(0);

    for (let i = 0; i < n; i++) {
        P[i + 1] = P[i] + nums[i];
        C[i + 1] = C[i] + cost[i];
    }

    const dp = new Array(n + 1).fill(Infinity);
    dp[n] = 0;

    for (let j = n - 1; j >= 0; j--) {
        const suffixCost = k * (C[n] - C[j]);
        for (let r = j + 1; r <= n; r++) {
            const cur = P[r] * (C[r] - C[j]) + suffixCost + dp[r];
            if (cur < dp[j]) {
                dp[j] = cur;
            }
        }
    }

    return dp[0];
};
```
