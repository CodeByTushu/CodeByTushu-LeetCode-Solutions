# 2104. Sum of Subarray Ranges

**Difficulty:** 🟡 Medium  
**LeetCode Link:** [https://leetcode.com/problems/sum-of-subarray-ranges/](https://leetcode.com/problems/sum-of-subarray-ranges/)  
**Video Walkthrough:** [Watch on YouTube](https://youtu.be/NtIfK33-G-A)  
**Author:** CodeByTushu  

---

## 📝 Problem Statement

You are given an integer array `nums`. The **range** of a subarray of `nums` is the difference between the largest and smallest element in the subarray.

Return *the **sum of all** subarray ranges of `nums`*.

A subarray is a contiguous **non-empty** sequence of elements within an array.

---

## 📌 Examples

### Example 1
```text
Input: nums = [1,2,3]
Output: 4
Explanation:
The 6 subarrays of nums are:
[1], range = 1 - 1 = 0
[2], range = 2 - 2 = 0
[3], range = 3 - 3 = 0
[1,2], range = 2 - 1 = 1
[2,3], range = 3 - 2 = 1
[1,2,3], range = 3 - 1 = 2
So the sum of all ranges is 0 + 0 + 0 + 1 + 1 + 2 = 4.
```

### Example 2
```text
Input: nums = [1,3,3]
Output: 4
```

### Example 3
```text
Input: nums = [4,-2,-3,4,1]
Output: 59
```

---

## 🔒 Constraints

- `1 <= nums.length <= 1000`
- `-10^9 <= nums[i] <= 10^9`
- **Follow-up:** Could you find a solution with `O(n)` time complexity?

---

## 💡 Intuition & Approach

1. **Contribution Technique Decomposition**:
   - $\sum (\max - \min) = \sum \max - \sum \min$.
   - Instead of enumerating all $\mathcal{O}(n^2)$ subarrays, compute how many subarrays each `nums[i]` serves as the **maximum** (and separately as the **minimum**).

2. **Monotonic Stack Boundaries (`<=` vs `<`)**:
   - Using a monotonic decreasing stack for `sumOfMax` (with strict boundary on one side and non-strict on the other to avoid double counting duplicates), find `left[i]` and `right[i]`.
   - `nums[i]` contributes `(long) nums[i] * left[i] * right[i]` to the maximum sum.
   - Symmetrically, use a monotonic increasing stack for `sumOfMin` and return `sumOfMax(nums) - sumOfMin(nums)`.

---

## ⏱️ Complexity Analysis

- **Time Complexity:** $\mathcal{O}(n)$ — Each index is pushed and popped at most once per monotonic stack pass.
- **Space Complexity:** $\mathcal{O}(n)$ — `left[n]`, `right[n]`, and stack storage.

---

## 💻 Multi-Language Solutions

### ☕ Java (JDK 17)
```java
/**
 * Problem: LeetCode 2104 - Sum of Subarray Ranges
 * Difficulty: Medium
 * Language: Java
 * Author: CodeByTushu
 */
import java.util.ArrayDeque;
import java.util.Deque;

class Solution {
    public long subArrayRanges(int[] nums) {
        return sumOfMax(nums) - sumOfMin(nums);
    }

    private long sumOfMax(int[] nums) {
        int n = nums.length;
        int[] left = new int[n];
        int[] right = new int[n];
        Deque<Integer> stack = new ArrayDeque<>();

        // left: pichla element jo nums[i] se bada (strict) ho
        for (int i = 0; i < n; i++) {
            while (!stack.isEmpty() && nums[stack.peek()] <= nums[i]) stack.pop();
            left[i] = stack.isEmpty() ? i + 1 : i - stack.peek();
            stack.push(i);
        }

        stack.clear();

        // right: agla element jo nums[i] se bada ya barabar ho
        for (int i = n - 1; i >= 0; i--) {
            while (!stack.isEmpty() && nums[stack.peek()] < nums[i]) stack.pop();
            right[i] = stack.isEmpty() ? n - i : stack.peek() - i;
            stack.push(i);
        }

        long sum = 0;
        for (int i = 0; i < n; i++) {
            sum += (long) nums[i] * left[i] * right[i];
        }
        return sum;
    }

    private long sumOfMin(int[] nums) {
        int n = nums.length;
        int[] left = new int[n];
        int[] right = new int[n];
        Deque<Integer> stack = new ArrayDeque<>();

        for (int i = 0; i < n; i++) {
            while (!stack.isEmpty() && nums[stack.peek()] >= nums[i]) stack.pop();
            left[i] = stack.isEmpty() ? i + 1 : i - stack.peek();
            stack.push(i);
        }

        stack.clear();

        for (int i = n - 1; i >= 0; i--) {
            while (!stack.isEmpty() && nums[stack.peek()] > nums[i]) stack.pop();
            right[i] = stack.isEmpty() ? n - i : stack.peek() - i;
            stack.push(i);
        }

        long sum = 0;
        for (int i = 0; i < n; i++) {
            sum += (long) nums[i] * left[i] * right[i];
        }
        return sum;
    }
}
```

### 🐍 Python 3
```python
"""
Problem: LeetCode 2104 - Sum of Subarray Ranges
Difficulty: Medium
Language: Python 3
Author: CodeByTushu
"""
from typing import List


class Solution:
    def subArrayRanges(self, nums: List[int]) -> int:
        return self._sum_of_max(nums) - self._sum_of_min(nums)

    def _sum_of_max(self, nums: List[int]) -> int:
        n = len(nums)
        left = [0] * n
        right = [0] * n
        stack: List[int] = []

        for i in range(n):
            while stack and nums[stack[-1]] <= nums[i]:
                stack.pop()
            left[i] = i + 1 if not stack else i - stack[-1]
            stack.append(i)

        stack.clear()

        for i in range(n - 1, -1, -1):
            while stack and nums[stack[-1]] < nums[i]:
                stack.pop()
            right[i] = n - i if not stack else stack[-1] - i
            stack.append(i)

        return sum(nums[i] * left[i] * right[i] for i in range(n))

    def _sum_of_min(self, nums: List[int]) -> int:
        n = len(nums)
        left = [0] * n
        right = [0] * n
        stack: List[int] = []

        for i in range(n):
            while stack and nums[stack[-1]] >= nums[i]:
                stack.pop()
            left[i] = i + 1 if not stack else i - stack[-1]
            stack.append(i)

        stack.clear()

        for i in range(n - 1, -1, -1):
            while stack and nums[stack[-1]] > nums[i]:
                stack.pop()
            right[i] = n - i if not stack else stack[-1] - i
            stack.append(i)

        return sum(nums[i] * left[i] * right[i] for i in range(n))
```

### ⚡ C++ (C++20)
```cpp
/**
 * Problem: LeetCode 2104 - Sum of Subarray Ranges
 * Difficulty: Medium
 * Language: C++
 * Author: CodeByTushu
 */
#include <vector>
#include <stack>
using namespace std;

class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        return sumOfMax(nums) - sumOfMin(nums);
    }

private:
    long long sumOfMax(const vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        vector<int> left(n), right(n);
        vector<int> st;

        for (int i = 0; i < n; i++) {
            while (!st.empty() && nums[st.back()] <= nums[i]) st.pop_back();
            left[i] = st.empty() ? i + 1 : i - st.back();
            st.push_back(i);
        }

        st.clear();

        for (int i = n - 1; i >= 0; i--) {
            while (!st.empty() && nums[st.back()] < nums[i]) st.pop_back();
            right[i] = st.empty() ? n - i : st.back() - i;
            st.push_back(i);
        }

        long long sum = 0;
        for (int i = 0; i < n; i++) {
            sum += static_cast<long long>(nums[i]) * left[i] * right[i];
        }
        return sum;
    }

    long long sumOfMin(const vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        vector<int> left(n), right(n);
        vector<int> st;

        for (int i = 0; i < n; i++) {
            while (!st.empty() && nums[st.back()] >= nums[i]) st.pop_back();
            left[i] = st.empty() ? i + 1 : i - st.back();
            st.push_back(i);
        }

        st.clear();

        for (int i = n - 1; i >= 0; i--) {
            while (!st.empty() && nums[st.back()] > nums[i]) st.pop_back();
            right[i] = st.empty() ? n - i : st.back() - i;
            st.push_back(i);
        }

        long long sum = 0;
        for (int i = 0; i < n; i++) {
            sum += static_cast<long long>(nums[i]) * left[i] * right[i];
        }
        return sum;
    }
};
```

### 🌐 JavaScript (Node.js ES2022)
```javascript
/**
 * Problem: LeetCode 2104 - Sum of Subarray Ranges
 * Difficulty: Medium
 * Language: JavaScript
 * Author: CodeByTushu
 */
/**
 * @param {number[]} nums
 * @return {number}
 */
var subArrayRanges = function(nums) {
    return sumOfMax(nums) - sumOfMin(nums);
};

function sumOfMax(nums) {
    const n = nums.length;
    const left = new Int32Array(n);
    const right = new Int32Array(n);
    const stack = [];

    for (let i = 0; i < n; i++) {
        while (stack.length && nums[stack[stack.length - 1]] <= nums[i]) {
            stack.pop();
        }
        left[i] = stack.length === 0 ? i + 1 : i - stack[stack.length - 1];
        stack.push(i);
    }

    stack.length = 0;

    for (let i = n - 1; i >= 0; i--) {
        while (stack.length && nums[stack[stack.length - 1]] < nums[i]) {
            stack.pop();
        }
        right[i] = stack.length === 0 ? n - i : stack[stack.length - 1] - i;
        stack.push(i);
    }

    let sum = 0;
    for (let i = 0; i < n; i++) {
        sum += nums[i] * left[i] * right[i];
    }
    return sum;
}

function sumOfMin(nums) {
    const n = nums.length;
    const left = new Int32Array(n);
    const right = new Int32Array(n);
    const stack = [];

    for (let i = 0; i < n; i++) {
        while (stack.length && nums[stack[stack.length - 1]] >= nums[i]) {
            stack.pop();
        }
        left[i] = stack.length === 0 ? i + 1 : i - stack[stack.length - 1];
        stack.push(i);
    }

    stack.length = 0;

    for (let i = n - 1; i >= 0; i--) {
        while (stack.length && nums[stack[stack.length - 1]] > nums[i]) {
            stack.pop();
        }
        right[i] = stack.length === 0 ? n - i : stack[stack.length - 1] - i;
        stack.push(i);
    }

    let sum = 0;
    for (let i = 0; i < n; i++) {
        sum += nums[i] * left[i] * right[i];
    }
    return sum;
}
```
