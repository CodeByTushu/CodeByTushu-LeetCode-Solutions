# LeetCode 2256: Minimum Average Difference

- **Publication Date:** 08 December 2026
- **Difficulty:** Medium
- **Problem Link:** [https://leetcode.com/problems/minimum-average-difference/](https://leetcode.com/problems/minimum-average-difference/)
- **YouTube Solution:** [Watch Full Walkthrough on YouTube](https://youtu.be/Pjl6QCQn9_Y)

---

## 💡 Problem Summary

You are given a 0-indexed integer array `nums` of length `n`.

The **average difference** of the index `i` is the **absolute difference** between the average of the **first** `i + 1` elements of `nums` and the average of the **last** `n - i - 1` elements. Both averages should be **rounded down** to the nearest integer.

Return *the index with the **minimum average difference***. If there are multiple such indices, return the **smallest** one.

> **Note:**
> - The **absolute difference** of two numbers is the absolute value of their difference.
> - The **average** of `n` elements is the **sum** of the `n` elements divided (integer division) by `n`.
> - The average of `0` elements is considered to be `0`.

---

### 🧪 Example Walkthrough

#### Example 1:
- **Input:** `nums = [2,5,3,9,5,3]`
- **Output:** `3`
- **Explanation:**  
  - Index `0`: $|2 / 1 - (5 + 3 + 9 + 5 + 3) / 5| = |2 - 25 / 5| = |2 - 5| = 3$.
  - Index `1`: $|(2 + 5) / 2 - (3 + 9 + 5 + 3) / 4| = |7 / 2 - 20 / 4| = |3 - 5| = 2$.
  - Index `2`: $|(2 + 5 + 3) / 3 - (9 + 5 + 3) / 3| = |10 / 3 - 17 / 3| = |3 - 5| = 2$.
  - Index `3`: $|(2 + 5 + 3 + 9) / 4 - (5 + 3) / 2| = |19 / 4 - 8 / 2| = |4 - 4| = 0$.
  - Index `4`: $|(2 + 5 + 3 + 9 + 5) / 5 - 3 / 1| = |24 / 5 - 3| = |4 - 3| = 1$.
  - Index `5`: $|(2 + 5 + 3 + 9 + 5 + 3) / 6 - 0| = |27 / 6 - 0| = |4 - 0| = 4$.
  The minimum average difference is `0` at index `3`.

#### Example 2:
- **Input:** `nums = [0]`
- **Output:** `0`
- **Explanation:**  
  The only index is `0`, and $|0 / 1 - 0| = 0$, so return `0`.

---

### 🔒 Constraints

- $1 \le \text{nums.length} \le 10^5$
- $0 \le \text{nums}[i] \le 10^5$

---

## 🧠 Algorithmic Approach & Key Observations

### 1. Eliminating Auxiliary Prefix Arrays ($\mathcal{O}(1)$ Space)
- Instead of allocating an $\mathcal{O}(n)$ prefix sum array, compute the 64-bit `total` sum of `nums` in a first linear pass.
- During the second pass, maintain a running scalar `leftSum += nums[i]`. The suffix sum is immediately derived in $\mathcal{O}(1)$ as:
  $$\text{rightSum} = \text{total} - \text{leftSum}$$

### 2. Overflow Prevention & Boundary Handling
- With $n \le 10^5$ and $\text{nums}[i] \le 10^5$, the total sum can reach $10^{10}$, which overflows a 32-bit signed `int`. Always use 64-bit integers (`long` in Java, `long long` in C++).
- At the final index `i == n - 1`, there are `0` elements on the right, so by problem definition `rightAvg = 0` (avoiding division by zero).
- Update `ans = i` only when `diff < minDiff` (strict inequality) so ties naturally retain the smallest index.

---

## ⏱️ Complexity Analysis

| Metric | Complexity | Description |
| :--- | :---: | :--- |
| **Time Complexity** | $\mathcal{O}(n)$ | Two sequential linear passes: Pass 1 accumulates `total` in $\mathcal{O}(n)$, and Pass 2 checks every split index `0` to `n - 1` in $\mathcal{O}(1)$ per index (`6 ms` verified on LeetCode). |
| **Space Complexity** | $\mathcal{O}(1)$ | Strictly constant auxiliary space using fixed primitive scalar variables (`total`, `leftSum`, `rightSum`, `leftAvg`, `rightAvg`, `minDiff`, `ans`) without allocating any prefix or suffix arrays. |

---

## 💻 Multi-Language Source Code

### Java (JDK 17)
```java
/**
 * Problem: LeetCode 2256 - Minimum Average Difference
 * Difficulty: Medium
 * Language: Java
 * Author: CodeByTushu
 */
class Solution {
    public int minimumAverageDifference(int[] nums) {
        int n = nums.length;

        long total = 0;
        for (int x : nums) total += x;

        long leftSum = 0;
        long minDiff = Long.MAX_VALUE;
        int ans = 0;

        for (int i = 0; i < n; i++) {
            leftSum += nums[i];
            long rightSum = total - leftSum;

            long leftAvg = leftSum / (i + 1);
            // At the last index, there are 0 elements on the right, so its average is 0
            long rightAvg = (i == n - 1) ? 0 : rightSum / (n - i - 1);

            long diff = Math.abs(leftAvg - rightAvg);

            // Update only when strictly smaller so ties keep the smallest index
            if (diff < minDiff) {
                minDiff = diff;
                ans = i;
            }
        }

        return ans;
    }
}
```

### Python (Python 3)
```python
"""
Problem: LeetCode 2256 - Minimum Average Difference
Difficulty: Medium
Language: Python 3
Author: CodeByTushu
"""
from typing import List


class Solution:
    def minimumAverageDifference(self, nums: List[int]) -> int:
        n = len(nums)
        total = sum(nums)

        left_sum = 0
        min_diff = float("inf")
        ans = 0

        for i, val in enumerate(nums):
            left_sum += val
            right_sum = total - left_sum

            left_avg = left_sum // (i + 1)
            right_avg = 0 if i == n - 1 else right_sum // (n - i - 1)

            diff = abs(left_avg - right_avg)
            if diff < min_diff:
                min_diff = diff
                ans = i

        return ans
```

### C++ (C++20)
```cpp
/**
 * Problem: LeetCode 2256 - Minimum Average Difference
 * Difficulty: Medium
 * Language: C++
 * Author: CodeByTushu
 */
#include <vector>
#include <climits>
#include <cstdlib>
using namespace std;

class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        int n = static_cast<int>(nums.size());

        long long total = 0;
        for (int x : nums) total += x;

        long long leftSum = 0;
        long long minDiff = LLONG_MAX;
        int ans = 0;

        for (int i = 0; i < n; i++) {
            leftSum += nums[i];
            long long rightSum = total - leftSum;

            long long leftAvg = leftSum / (i + 1);
            long long rightAvg = (i == n - 1) ? 0 : rightSum / (n - i - 1);

            long long diff = llabs(leftAvg - rightAvg);
            if (diff < minDiff) {
                minDiff = diff;
                ans = i;
            }
        }

        return ans;
    }
};
```

### JavaScript (Node.js ES2022)
```javascript
/**
 * Problem: LeetCode 2256 - Minimum Average Difference
 * Difficulty: Medium
 * Language: JavaScript
 * Author: CodeByTushu
 */
/**
 * @param {number[]} nums
 * @return {number}
 */
var minimumAverageDifference = function(nums) {
    const n = nums.length;

    let total = 0;
    for (const x of nums) total += x;

    let leftSum = 0;
    let minDiff = Infinity;
    let ans = 0;

    for (let i = 0; i < n; i++) {
        leftSum += nums[i];
        const rightSum = total - leftSum;

        const leftAvg = Math.floor(leftSum / (i + 1));
        const rightAvg = (i === n - 1) ? 0 : Math.floor(rightSum / (n - i - 1));

        const diff = Math.abs(leftAvg - rightAvg);
        if (diff < minDiff) {
            minDiff = diff;
            ans = i;
        }
    }

    return ans;
};
```

---

## 🌐 Connect & Follow CodeByTushu

- 📺 **YouTube Channel:** [@codebytushu](https://www.youtube.com/@codebytushu)
- 🌐 **Official Solutions Portal:** [https://codebytushu.com/Leetcode/](https://codebytushu.com/Leetcode/)
- 🐙 **GitHub Repository:** [CodeByTushu-LeetCode-Solutions](https://github.com/CodeByTushu/CodeByTushu-LeetCode-Solutions)
- 💼 **LinkedIn Profile:** [CodeByTushu LinkedIn](https://www.linkedin.com/company/codebytushu/)
- 📸 **Instagram:** [@codebytushu](https://instagram.com/codebytushu/)
