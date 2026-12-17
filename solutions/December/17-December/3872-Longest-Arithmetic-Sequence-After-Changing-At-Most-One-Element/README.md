# 3872. Longest Arithmetic Sequence After Changing At Most One Element

**Difficulty:** 🟡 Medium  
**LeetCode Link:** [https://leetcode.com/problems/longest-arithmetic-sequence-after-changing-at-most-one-element/](https://leetcode.com/problems/longest-arithmetic-sequence-after-changing-at-most-one-element/)  
**Video Walkthrough:** [Watch on YouTube](https://youtu.be/ZqIlg5uEs0U)  
**Author:** CodeByTushu  

---

## 📝 Problem Statement

You are given an integer array `nums`.

A **subarray** is **arithmetic** if the difference between consecutive elements in the subarray is constant.

You can replace **at most one** element in `nums` with **any integer**. Then, you select an arithmetic subarray from `nums`.

Return an integer denoting the **maximum** length of the arithmetic subarray you can select.

---

## 📌 Examples

### Example 1
```text
Input: nums = [9,7,5,10,1]
Output: 5
Explanation:
- Replace nums[3] = 10 with 3. The array becomes [9, 7, 5, 3, 1].
- Select the subarray [9, 7, 5, 3, 1], which is arithmetic because consecutive elements have a common difference of -2.
```

### Example 2
```text
Input: nums = [1,2,6,7]
Output: 3
Explanation:
- Replace nums[0] = 1 with -2. The array becomes [-2, 2, 6, 7].
- Select the arithmetic subarray [-2, 2, 6] of length 3 with a common difference of 4.
```

---

## 🔒 Constraints

- `4 <= nums.length <= 10^5`
- `1 <= nums[i] <= 10^5`

---

## 💡 Intuition & Approach

1. **Prefix & Suffix Arithmetic Run Lengths**:
   - `left[i]`: length of the longest arithmetic subarray ending at index `i`.
   - `right[i]`: length of the longest arithmetic subarray starting at index `i`.

2. **Evaluating Every Replacement Position `i`**:
   - Replacing `nums[i]` allows us to:
     - Extend `left[i - 1]` by `1` (`left[i - 1] + 1`).
     - Extend `right[i + 1]` by `1` (`right[i + 1] + 1`).
     - **Bridge** both sides when `nums[i + 1] - nums[i - 1]` is even (`d = (nums[i + 1] - nums[i - 1]) / 2`): check whether `left[i - 1]` shares difference `d` (`nums[i - 1] - nums[i - 2] == d`) and whether `right[i + 1]` shares difference `d` (`nums[i + 2] - nums[i + 1] == d`), giving `lenL + 1 + lenR`.

---

## ⏱️ Complexity Analysis

- **Time Complexity:** $\mathcal{O}(n)$ — Three linear passes over `nums`.
- **Space Complexity:** $\mathcal{O}(n)$ — Two integer arrays `left[n]` and `right[n]`.

---

## 💻 Multi-Language Solutions

### ☕ Java (JDK 17)
```java
/**
 * Problem: LeetCode 3872 - Longest Arithmetic Sequence After Changing At Most One Element
 * Difficulty: Medium
 * Language: Java
 * Author: CodeByTushu
 */
class Solution {
    public int longestArithmetic(int[] nums) {
        int n = nums.length;
        int[] left = new int[n];
        int[] right = new int[n];

        left[0] = 1;
        left[1] = 2;
        for (int i = 2; i < n; i++) {
            if (nums[i] - nums[i - 1] == nums[i - 1] - nums[i - 2]) {
                left[i] = left[i - 1] + 1;
            } else {
                left[i] = 2;
            }
        }

        right[n - 1] = 1;
        right[n - 2] = 2;
        for (int i = n - 3; i >= 0; i--) {
            if (nums[i + 1] - nums[i] == nums[i + 2] - nums[i + 1]) {
                right[i] = right[i + 1] + 1;
            } else {
                right[i] = 2;
            }
        }

        int ans = 2;
        for (int i = 0; i < n; i++) {
            if (i > 0) ans = Math.max(ans, left[i - 1] + 1);
            if (i < n - 1) ans = Math.max(ans, right[i + 1] + 1);

            if (i > 0 && i < n - 1) {
                int diff = nums[i + 1] - nums[i - 1];
                if (diff % 2 == 0) {
                    int d = diff / 2;
                    int lenL = (left[i - 1] >= 2 && nums[i - 1] - nums[i - 2] == d) ? left[i - 1] : 1;
                    int lenR = (right[i + 1] >= 2 && nums[i + 2] - nums[i + 1] == d) ? right[i + 1] : 1;
                    ans = Math.max(ans, lenL + 1 + lenR);
                }
            }
        }

        return Math.min(ans, n);
    }
}
```

### 🐍 Python 3
```python
"""
Problem: LeetCode 3872 - Longest Arithmetic Sequence After Changing At Most One Element
Difficulty: Medium
Language: Python 3
Author: CodeByTushu
"""
from typing import List


class Solution:
    def longestArithmetic(self, nums: List[int]) -> int:
        n = len(nums)
        left = [1] * n
        right = [1] * n

        left[1] = 2
        for i in range(2, n):
            if nums[i] - nums[i - 1] == nums[i - 1] - nums[i - 2]:
                left[i] = left[i - 1] + 1
            else:
                left[i] = 2

        right[n - 2] = 2
        for i in range(n - 3, -1, -1):
            if nums[i + 1] - nums[i] == nums[i + 2] - nums[i + 1]:
                right[i] = right[i + 1] + 1
            else:
                right[i] = 2

        ans = 2
        for i in range(n):
            if i > 0:
                ans = max(ans, left[i - 1] + 1)
            if i < n - 1:
                ans = max(ans, right[i + 1] + 1)

            if 0 < i < n - 1:
                diff = nums[i + 1] - nums[i - 1]
                if diff % 2 == 0:
                    d = diff // 2
                    len_l = left[i - 1] if (left[i - 1] >= 2 and nums[i - 1] - nums[i - 2] == d) else 1
                    len_r = right[i + 1] if (right[i + 1] >= 2 and nums[i + 2] - nums[i + 1] == d) else 1
                    ans = max(ans, len_l + 1 + len_r)

        return min(ans, n)
```

### ⚡ C++ (C++20)
```cpp
/**
 * Problem: LeetCode 3872 - Longest Arithmetic Sequence After Changing At Most One Element
 * Difficulty: Medium
 * Language: C++
 * Author: CodeByTushu
 */
#include <vector>
#include <algorithm>
using namespace std;

class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        vector<int> left(n, 1), right(n, 1);

        left[1] = 2;
        for (int i = 2; i < n; i++) {
            if (nums[i] - nums[i - 1] == nums[i - 1] - nums[i - 2]) {
                left[i] = left[i - 1] + 1;
            } else {
                left[i] = 2;
            }
        }

        right[n - 2] = 2;
        for (int i = n - 3; i >= 0; i--) {
            if (nums[i + 1] - nums[i] == nums[i + 2] - nums[i + 1]) {
                right[i] = right[i + 1] + 1;
            } else {
                right[i] = 2;
            }
        }

        int ans = 2;
        for (int i = 0; i < n; i++) {
            if (i > 0) ans = max(ans, left[i - 1] + 1);
            if (i < n - 1) ans = max(ans, right[i + 1] + 1);

            if (i > 0 && i < n - 1) {
                int diff = nums[i + 1] - nums[i - 1];
                if (diff % 2 == 0) {
                    int d = diff / 2;
                    int lenL = (left[i - 1] >= 2 && nums[i - 1] - nums[i - 2] == d) ? left[i - 1] : 1;
                    int lenR = (right[i + 1] >= 2 && nums[i + 2] - nums[i + 1] == d) ? right[i + 1] : 1;
                    ans = max(ans, lenL + 1 + lenR);
                }
            }
        }

        return min(ans, n);
    }
};
```

### 🌐 JavaScript (Node.js ES2022)
```javascript
/**
 * Problem: LeetCode 3872 - Longest Arithmetic Sequence After Changing At Most One Element
 * Difficulty: Medium
 * Language: JavaScript
 * Author: CodeByTushu
 */
/**
 * @param {number[]} nums
 * @return {number}
 */
var longestArithmetic = function(nums) {
    const n = nums.length;
    const left = new Int32Array(n).fill(1);
    const right = new Int32Array(n).fill(1);

    left[1] = 2;
    for (let i = 2; i < n; i++) {
        if (nums[i] - nums[i - 1] === nums[i - 1] - nums[i - 2]) {
            left[i] = left[i - 1] + 1;
        } else {
            left[i] = 2;
        }
    }

    right[n - 2] = 2;
    for (let i = n - 3; i >= 0; i--) {
        if (nums[i + 1] - nums[i] === nums[i + 2] - nums[i + 1]) {
            right[i] = right[i + 1] + 1;
        } else {
            right[i] = 2;
        }
    }

    let ans = 2;
    for (let i = 0; i < n; i++) {
        if (i > 0) ans = Math.max(ans, left[i - 1] + 1);
        if (i < n - 1) ans = Math.max(ans, right[i + 1] + 1);

        if (i > 0 && i < n - 1) {
            const diff = nums[i + 1] - nums[i - 1];
            if (diff % 2 === 0) {
                const d = diff / 2;
                const lenL = (left[i - 1] >= 2 && nums[i - 1] - nums[i - 2] === d) ? left[i - 1] : 1;
                const lenR = (right[i + 1] >= 2 && nums[i + 2] - nums[i + 1] === d) ? right[i + 1] : 1;
                ans = Math.max(ans, lenL + 1 + lenR);
            }
        }
    }

    return Math.min(ans, n);
};
```
