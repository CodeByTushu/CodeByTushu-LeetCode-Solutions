# 2295. Replace Elements in an Array

**Difficulty:** 🟡 Medium  
**LeetCode Link:** [https://leetcode.com/problems/replace-elements-in-an-array/](https://leetcode.com/problems/replace-elements-in-an-array/)  
**Video Walkthrough:** [Watch on YouTube](https://youtu.be/O5DU4hBl9DA)  
**Author:** CodeByTushu  

---

## 📝 Problem Statement

You are given a **0-indexed** array `nums` that consists of `n` **distinct** positive integers. Apply `m` operations to this array, where in the `i`-th operation you replace the number `operations[i][0]` with `operations[i][1]`.

It is guaranteed that in the `i`-th operation:
- `operations[i][0]` **exists** in `nums`.
- `operations[i][1]` does **not** exist in `nums`.

Return *the array obtained after applying all the operations*.

---

## 📌 Examples

### Example 1
```text
Input: nums = [1,2,4,6], operations = [[1,3],[4,7],[6,1]]
Output: [3,2,7,1]
Explanation: We perform the following operations on nums:
- Replace the number 1 with 3. nums becomes [3,2,4,6].
- Replace the number 4 with 7. nums becomes [3,2,7,6].
- Replace the number 6 with 1. nums becomes [3,2,7,1].
We return the final array [3,2,7,1].
```

### Example 2
```text
Input: nums = [1,2], operations = [[1,3],[2,1],[3,2]]
Output: [2,1]
Explanation: We perform the following operations to nums:
- Replace the number 1 with 3. nums becomes [3,2].
- Replace the number 2 with 1. nums becomes [3,1].
- Replace the number 3 with 2. nums becomes [2,1].
We return the array [2,1].
```

---

## 🔒 Constraints

- `n == nums.length`
- `m == operations.length`
- `1 <= n, m <= 10^5`
- All the values of `nums` are **distinct**.
- `operations[i].length == 2`
- `1 <= nums[i], operations[i][0], operations[i][1] <= 10^6`
- `operations[i][0]` will exist in `nums` when applying the `i`-th operation.
- `operations[i][1]` will not exist in `nums` when applying the `i`-th operation.

---

## 💡 Intuition & Approach

1. **Value-to-Index Hash Map (`pos`)**:
   - Because all elements in `nums` are **distinct** at every step, each value maps uniquely to a single index in `nums`.
   - Build a hash map `pos` mapping `nums[i] -> i` in a single $\mathcal{O}(n)$ pass.

2. **In-Place Simulation**:
   - For each operation `[oldVal, newVal]`:
     - Look up and remove `oldVal` from `pos` to get its current index `idx`.
     - Update `nums[idx] = newVal` in-place.
     - Insert `pos[newVal] = idx` so subsequent operations referencing `newVal` resolve in $\mathcal{O}(1)$ average time.

---

## ⏱️ Complexity Analysis

- **Time Complexity:** $\mathcal{O}(n + m)$ where $n$ is `nums.length` and $m$ is `operations.length` (building `pos` takes $\mathcal{O}(n)$, and each of the $m$ operations runs in $\mathcal{O}(1)$ average time).
- **Space Complexity:** $\mathcal{O}(n)$ — `pos` holds at most $n$ active key-value pairs at any point, and `nums` is updated in-place.

---

## 💻 Multi-Language Solutions

### ☕ Java (JDK 17)
```java
/**
 * Problem: LeetCode 2295 - Replace Elements in an Array
 * Difficulty: Medium
 * Language: Java
 * Author: CodeByTushu
 */
import java.util.*;

class Solution {
    public int[] arrayChange(int[] nums, int[][] operations) {
        // value -> index
        Map<Integer, Integer> pos = new HashMap<>();
        for (int i = 0; i < nums.length; i++) {
            pos.put(nums[i], i);
        }

        for (int[] op : operations) {
            int oldVal = op[0];
            int newVal = op[1];

            int idx = pos.remove(oldVal); // Retrieve and remove oldVal's index
            nums[idx] = newVal;           // Replace value in-place in nums
            pos.put(newVal, idx);         // Store updated index for newVal
        }

        return nums;
    }
}
```

### 🐍 Python 3
```python
"""
Problem: LeetCode 2295 - Replace Elements in an Array
Difficulty: Medium
Language: Python 3
Author: CodeByTushu
"""
from typing import List


class Solution:
    def arrayChange(self, nums: List[int], operations: List[List[int]]) -> List[int]:
        pos = {val: idx for idx, val in enumerate(nums)}

        for old_val, new_val in operations:
            idx = pos.pop(old_val)
            nums[idx] = new_val
            pos[new_val] = idx

        return nums
```

### ⚡ C++ (C++20)
```cpp
/**
 * Problem: LeetCode 2295 - Replace Elements in an Array
 * Difficulty: Medium
 * Language: C++
 * Author: CodeByTushu
 */
#include <vector>
#include <unordered_map>
using namespace std;

class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        unordered_map<int, int> pos;
        pos.reserve(nums.size() * 2);
        for (int i = 0; i < static_cast<int>(nums.size()); i++) {
            pos[nums[i]] = i;
        }

        for (const auto& op : operations) {
            int oldVal = op[0];
            int newVal = op[1];

            auto it = pos.find(oldVal);
            int idx = it->second;
            pos.erase(it);
            nums[idx] = newVal;
            pos[newVal] = idx;
        }

        return nums;
    }
};
```

### 🌐 JavaScript (Node.js ES2022)
```javascript
/**
 * Problem: LeetCode 2295 - Replace Elements in an Array
 * Difficulty: Medium
 * Language: JavaScript
 * Author: CodeByTushu
 */
/**
 * @param {number[]} nums
 * @param {number[][]} operations
 * @return {number[]}
 */
var arrayChange = function(nums, operations) {
    const pos = new Map();
    for (let i = 0; i < nums.length; i++) {
        pos.set(nums[i], i);
    }

    for (const [oldVal, newVal] of operations) {
        const idx = pos.get(oldVal);
        pos.delete(oldVal);
        nums[idx] = newVal;
        pos.set(newVal, idx);
    }

    return nums;
};
```
