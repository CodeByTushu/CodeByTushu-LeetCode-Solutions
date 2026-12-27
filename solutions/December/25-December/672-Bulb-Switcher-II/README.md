# 672. Bulb Switcher II

**Difficulty:** 🟡 Medium  
**LeetCode Link:** [https://leetcode.com/problems/bulb-switcher-ii/](https://leetcode.com/problems/bulb-switcher-ii/)  
**Video Walkthrough:** [Watch on YouTube](https://youtu.be/b3fppn4-eik)  
**Author:** CodeByTushu  

---

## 📝 Problem Statement

There is a room with `n` bulbs labeled from `1` to `n` that all are turned on initially, and **four buttons** on the wall. Each of the four buttons has a different functionality where:

- **Button 1:** Flips the status of all the bulbs.
- **Button 2:** Flips the status of all the bulbs with even labels (i.e., `2, 4, ...`).
- **Button 3:** Flips the status of all the bulbs with odd labels (i.e., `1, 3, ...`).
- **Button 4:** Flips the status of all the bulbs with a label `j = 3k + 1` where `k = 0, 1, 2, ...` (i.e., `1, 4, 7, 10, ...`).

You must make **exactly** `presses` button presses in total. For each press, you may pick **any** of the four buttons to press.

Given the two integers `n` and `presses`, return *the number of **different possible statuses** after performing all `presses` button presses*.

---

## 📌 Examples

### Example 1
```text
Input: n = 1, presses = 1
Output: 2
Explanation: Status can be:
- [off] by pressing button 1
- [on] by pressing button 2
```

### Example 2
```text
Input: n = 2, presses = 1
Output: 3
Explanation: Status can be:
- [off, off] by pressing button 1
- [on, off] by pressing button 2
- [off, on] by pressing button 3
```

### Example 3
```text
Input: n = 3, presses = 1
Output: 4
Explanation: Status can be:
- [off, off, off] by pressing button 1
- [on, off, on] by pressing button 2
- [off, on, off] by pressing button 3
- [off, on, on] by pressing button 4
```

---

## 🔒 Constraints

- `1 <= n <= 1000`
- `0 <= presses <= 1000`

---

## 💡 Intuition & Approach

1. **Periodicity & XOR Parity**:
   - Every button is a toggle (self-inverse over XOR), so pressing any button twice cancels out, and order does not matter.
   - Furthermore, the action of **Button 1** equals pressing **Button 2 + Button 3** together.
   - The pattern across all bulbs repeats with period `6`, and in fact the first **3 bulbs** uniquely determine the entire state of all `n >= 3` bulbs — giving at most $2^3 = 8$ possible states!

2. **Exact Case Breakdown**:
   - `presses == 0`: `1` (all on).
   - `n == 1`: `2`.
   - `n == 2`: `3` if `presses == 1`, else `4`.
   - `n >= 3`:
     - `presses == 1`: `4`
     - `presses == 2`: `7`
     - `presses >= 3`: `8`

---

## ⏱️ Complexity Analysis

- **Time Complexity:** $\mathcal{O}(1)$ — Constant-time conditional checks.
- **Space Complexity:** $\mathcal{O}(1)$ — Zero auxiliary storage.

---

## 💻 Multi-Language Solutions

### ☕ Java (JDK 17)
```java
/**
 * Problem: LeetCode 672 - Bulb Switcher II
 * Difficulty: Medium
 * Language: Java
 * Author: CodeByTushu
 */
class Solution {
    public int flipLights(int n, int presses) {
        if (presses == 0) return 1;

        if (n == 1) return 2;

        if (n == 2) return presses == 1 ? 3 : 4;

        if (presses == 1) return 4;
        if (presses == 2) return 7;
        return 8;
    }
}
```

### 🐍 Python 3
```python
"""
Problem: LeetCode 672 - Bulb Switcher II
Difficulty: Medium
Language: Python 3
Author: CodeByTushu
"""
class Solution:
    def flipLights(self, n: int, presses: int) -> int:
        if presses == 0:
            return 1

        if n == 1:
            return 2

        if n == 2:
            return 3 if presses == 1 else 4

        if presses == 1:
            return 4
        if presses == 2:
            return 7
        return 8
```

### ⚡ C++ (C++20)
```cpp
/**
 * Problem: LeetCode 672 - Bulb Switcher II
 * Difficulty: Medium
 * Language: C++
 * Author: CodeByTushu
 */
class Solution {
public:
    int flipLights(int n, int presses) {
        if (presses == 0) return 1;

        if (n == 1) return 2;

        if (n == 2) return presses == 1 ? 3 : 4;

        if (presses == 1) return 4;
        if (presses == 2) return 7;
        return 8;
    }
};
```

### 🌐 JavaScript (Node.js ES2022)
```javascript
/**
 * Problem: LeetCode 672 - Bulb Switcher II
 * Difficulty: Medium
 * Language: JavaScript
 * Author: CodeByTushu
 */
/**
 * @param {number} n
 * @param {number} presses
 * @return {number}
 */
var flipLights = function(n, presses) {
    if (presses === 0) return 1;

    if (n === 1) return 2;

    if (n === 2) return presses === 1 ? 3 : 4;

    if (presses === 1) return 4;
    if (presses === 2) return 7;
    return 8;
};
```
