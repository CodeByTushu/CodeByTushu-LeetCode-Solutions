# 3738. Longest Non-Decreasing Subarray After Replacing at Most One Element

**Difficulty:** 🟡 Medium  
**LeetCode Link:** [https://leetcode.com/problems/longest-non-decreasing-subarray-after-replacing-at-most-one-element/](https://leetcode.com/problems/longest-non-decreasing-subarray-after-replacing-at-most-one-element/)  
**Video Walkthrough:** [Watch on YouTube](https://youtu.be/qEwi1FIReyg)  
**Author:** CodeByTushu  

---

## 📝 Problem Statement

You are given an integer array `nums`.

You are allowed to replace **at most** one element in the array with any other integer value of your choice.

Return the length of the **longest non-decreasing subarray** that can be obtained after performing at most one replacement.

An array is said to be **non-decreasing** if each element is greater than or equal to its previous one (if it exists).

---

## 📌 Examples

### Example 1
```text
Input: nums = [1,2,3,1,2]
Output: 4
Explanation:
Replacing nums[3] = 1 with 3 gives the array [1, 2, 3, 3, 2].
The longest non-decreasing subarray is [1, 2, 3, 3], which has a length of 4.
```

### Example 2
```text
Input: nums = [2,2,2,2,2]
Output: 5
Explanation:
All elements in nums are equal, so it is already non-decreasing and the entire nums forms a subarray of length 5.
```

---

## 🔒 Constraints

- `1 <= nums.length <= 10^5`
- `-10^9 <= nums[i] <= 10^9`

---

## 💡 Intuition & Approach

1. **Prefix & Suffix Non-Decreasing Run Lengths**:
   - `left[i]`: length of the longest non-decreasing subarray ending at index `i`.
   - `right[i]`: length of the longest non-decreasing subarray starting at index `i`.

2. **Evaluating Every Replacement Position `i`**:
   - Replacing `nums[i]` allows us to:
     - Extend `left[i - 1]` by `1` (setting `nums[i] = nums[i - 1]`).
     - Extend `right[i + 1]` by `1` (setting `nums[i] = nums[i + 1]`).
     - **Bridge** both runs (`left[i - 1] + 1 + right[i + 1]`) whenever `nums[i - 1] <= nums[i + 1]` (by setting `nums[i]` to any value in `[nums[i - 1], nums[i + 1]]`).

---

## ⏱️ Complexity Analysis

- **Time Complexity:** $\mathcal{O}(n)$ — Three sequential linear passes over `nums`.
- **Space Complexity:** $\mathcal{O}(n)$ — Two integer arrays `left[n]` and `right[n]`.

---

## 💻 Multi-Language Solutions

### ☕ Java (JDK 17)
```java
/**
 * Problem: LeetCode 3738 - Longest Non-Decreasing Subarray After Replacing at Most One Element
 * Difficulty: Medium
 * Language: Java
 * Author: CodeByTushu
 */
class Solution {
    public int longestSubarray(int[] nums) {
        int n = nums.length;
        int[] left = new int[n];
        int[] right = new int[n];

        left[0] = 1;
        for (int i = 1; i < n; i++) {
            left[i] = nums[i - 1] <= nums[i] ? left[i - 1] + 1 : 1;
        }

        right[n - 1] = 1;
        for (int i = n - 2; i >= 0; i--) {
            right[i] = nums[i] <= nums[i + 1] ? right[i + 1] + 1 : 1;
        }

        int ans = 1;
        for (int i = 0; i < n; i++) {
            // Replace i to extend the left non-decreasing run
            if (i > 0) ans = Math.max(ans, left[i - 1] + 1);
            // Replace i to extend the right non-decreasing run
            if (i < n - 1) ans = Math.max(ans, right[i + 1] + 1);
            // Replace i to bridge both left and right runs
            if (i > 0 && i < n - 1 && nums[i - 1] <= nums[i + 1]) {
                ans = Math.max(ans, left[i - 1] + 1 + right[i + 1]);
            }
        }

        return ans;
    }
}
```

### 🐍 Python 3
```python
"""
Problem: LeetCode 3738 - Longest Non-Decreasing Subarray After Replacing at Most One Element
Difficulty: Medium
Language: Python 3
Author: CodeByTushu
"""
from typing import List


class Solution:
    def longestSubarray(self, nums: List[int]) -> int:
        n = len(nums)
        left = [1] * n
        right = [1] * n

        for i in range(1, n):
            if nums[i - 1] <= nums[i]:
                left[i] = left[i - 1] + 1

        for i in range(n - 2, -1, -1):
            if nums[i] <= nums[i + 1]:
                right[i] = right[i + 1] + 1

        ans = 1
        for i in range(n):
            if i > 0:
                ans = max(ans, left[i - 1] + 1)
            if i < n - 1:
                ans = max(ans, right[i + 1] + 1)
            if 0 < i < n - 1 and nums[i - 1] <= nums[i + 1]:
                ans = max(ans, left[i - 1] + 1 + right[i + 1])

        return ans
```

### ⚡ C++ (C++20)
```cpp
/**
 * Problem: LeetCode 3738 - Longest Non-Decreasing Subarray After Replacing at Most One Element
 * Difficulty: Medium
 * Language: C++
 * Author: CodeByTushu
 */
#include <vector>
#include <algorithm>
using namespace std;

class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        vector<int> left(n, 1), right(n, 1);

        for (int i = 1; i < n; i++) {
            if (nums[i - 1] <= nums[i]) {
                left[i] = left[i - 1] + 1;
            }
        }

        for (int i = n - 2; i >= 0; i--) {
            if (nums[i] <= nums[i + 1]) {
                right[i] = right[i + 1] + 1;
            }
        }

        int ans = 1;
        for (int i = 0; i < n; i++) {
            if (i > 0) ans = max(ans, left[i - 1] + 1);
            if (i < n - 1) ans = max(ans, right[i + 1] + 1);
            if (i > 0 && i < n - 1 && nums[i - 1] <= nums[i + 1]) {
                ans = max(ans, left[i - 1] + 1 + right[i + 1]);
            }
        }

        return ans;
    }
};
```

### 🌐 JavaScript (Node.js ES2022)
```javascript
/**
 * Problem: LeetCode 3738 - Longest Non-Decreasing Subarray After Replacing at Most One Element
 * Difficulty: Medium
 * Language: JavaScript
 * Author: CodeByTushu
 */
/**
 * @param {number[]} nums
 * @return {number}
 */
var longestSubarray = function(nums) {
    const n = nums.length;
    const left = new Int32Array(n).fill(1);
    const right = new Int32Array(n).fill(1);

    for (let i = 1; i < n; i++) {
        if (nums[i - 1] <= nums[i]) {
            left[i] = left[i - 1] + 1;
        }
    }

    for (let i = n - 2; i >= 0; i--) {
        if (nums[i] <= nums[i + 1]) {
            right[i] = right[i + 1] + 1;
        }
    }

    let ans = 1;
    for (let i = 0; i < n; i++) {
        if (i > 0) ans = Math.max(ans, left[i - 1] + 1);
        if (i < n - 1) ans = Math.max(ans, right[i + 1] + 1);
        if (i > 0 && i < n - 1 && nums[i - 1] <= nums[i + 1]) {
            ans = Math.max(ans, left[i - 1] + 1 + right[i + 1]);
        }
    }

    return ans;
};
```
