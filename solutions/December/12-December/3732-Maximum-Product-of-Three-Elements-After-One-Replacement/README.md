# 3732. Maximum Product of Three Elements After One Replacement

**Difficulty:** 🟡 Medium  
**LeetCode Link:** [https://leetcode.com/problems/maximum-product-of-three-elements-after-one-replacement/](https://leetcode.com/problems/maximum-product-of-three-elements-after-one-replacement/)  
**Video Walkthrough:** [Watch on YouTube](https://youtu.be/RhsFTfayhJI)  
**Author:** CodeByTushu  

---

## 📝 Problem Statement

You are given an integer array `nums`. You may replace **at most one** element in `nums` with any integer in the range `[-10^5, 10^5]`.

Return the **maximum possible product** of any three elements at distinct indices in `nums` after performing at most one replacement.

---

## 💡 Intuition & Approach

1. **Greedy Absolute-Value Selection**:
   - Since we can replace one element with either `+100000` or `-100000`, we can always control the sign of the three-element product so that it becomes non-negative.
   - Specifically, choose any two elements with the **largest absolute values** `first` and `second`.
   - Replace a third element with `+100000` if those two elements have the same sign (or zero), or `-100000` if they have opposite signs.
   - The resulting maximum product is guaranteed to be `first * second * 100000`.

2. **Single-Pass $\mathcal{O}(n)$ Scan**:
   - Maintain two 64-bit scalar variables `first` and `second` representing the top two absolute values seen so far.
   - Return `first * second * 100000L` without sorting or allocating extra memory.

---

## ⏱️ Complexity Analysis

- **Time Complexity:** $\mathcal{O}(n)$ — Single linear scan over `nums` to track the top two absolute values.
- **Space Complexity:** $\mathcal{O}(1)$ — Strictly constant auxiliary space using only scalar variables.

---

## 💻 Multi-Language Solutions

### ☕ Java (JDK 17)
```java
/**
 * Problem: LeetCode 3732 - Maximum Product of Three Elements After One Replacement
 * Difficulty: Medium
 * Language: Java
 * Author: CodeByTushu
 */
class Solution {
    public long maxProduct(int[] nums) {
        long first = 0, second = 0;

        for (int num : nums) {
            long x = Math.abs(num);
            if (x > first) {
                second = first;
                first = x;
            } else if (x > second) {
                second = x;
            }
        }

        return first * second * 100000L;
    }
}
```

### 🐍 Python 3
```python
"""
Problem: LeetCode 3732 - Maximum Product of Three Elements After One Replacement
Difficulty: Medium
Language: Python 3
Author: CodeByTushu
"""
from typing import List


class Solution:
    def maxProduct(self, nums: List[int]) -> int:
        first = 0
        second = 0

        for num in nums:
            x = abs(num)
            if x > first:
                second = first
                first = x
            elif x > second:
                second = x

        return first * second * 100000
```

### ⚡ C++ (C++20)
```cpp
/**
 * Problem: LeetCode 3732 - Maximum Product of Three Elements After One Replacement
 * Difficulty: Medium
 * Language: C++
 * Author: CodeByTushu
 */
#include <vector>
#include <cstdlib>
using namespace std;

class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        long long first = 0, second = 0;

        for (int num : nums) {
            long long x = llabs(static_cast<long long>(num));
            if (x > first) {
                second = first;
                first = x;
            } else if (x > second) {
                second = x;
            }
        }

        return first * second * 100000LL;
    }
};
```

### 🌐 JavaScript (Node.js ES2022)
```javascript
/**
 * Problem: LeetCode 3732 - Maximum Product of Three Elements After One Replacement
 * Difficulty: Medium
 * Language: JavaScript
 * Author: CodeByTushu
 */
/**
 * @param {number[]} nums
 * @return {number}
 */
var maxProduct = function(nums) {
    let first = 0;
    let second = 0;

    for (const num of nums) {
        const x = Math.abs(num);
        if (x > first) {
            second = first;
            first = x;
        } else if (x > second) {
            second = x;
        }
    }

    return first * second * 100000;
};
```
