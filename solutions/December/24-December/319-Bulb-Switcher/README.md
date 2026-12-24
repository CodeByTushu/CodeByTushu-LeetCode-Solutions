# 319. Bulb Switcher

**Difficulty:** 🟡 Medium  
**LeetCode Link:** [https://leetcode.com/problems/bulb-switcher/](https://leetcode.com/problems/bulb-switcher/)  
**Video Walkthrough:** [Watch on YouTube](https://youtu.be/Vx8mOipaO5o)  
**Author:** CodeByTushu  

---

## 📝 Problem Statement

There are `n` bulbs that are initially off. You first turn on all the bulbs, then you turn off every second bulb.

On the third round, you toggle every third bulb (turning on if it's off or turning off if it's on). For the `i`-th round, you toggle every `i` bulb. For the `n`-th round, you only toggle the last bulb.

Return *the number of bulbs that are on after `n` rounds*.

---

## 📌 Examples

### Example 1
```text
Input: n = 3
Output: 1
Explanation:
At first, the three bulbs are [off, off, off].
After round 1: [on, on, on].
After round 2: [on, off, on].
After round 3: [on, off, off].
So return 1 because only 1 bulb is on.
```

### Example 2
```text
Input: n = 0
Output: 0
```

### Example 3
```text
Input: n = 1
Output: 1
```

---

## 🔒 Constraints

- `0 <= n <= 10^9`

---

## 💡 Intuition & Approach

1. **Divisor Parity Observation**:
   - Bulb `k` is toggled once in round `d` for every divisor `d` of `k`.
   - A bulb remains **on** at the end if and only if it is toggled an **odd** number of times — meaning `k` has an odd number of divisors.
   - Only **perfect squares** ($1, 4, 9, 16, \dots$) have an odd number of divisors (because every non-square divisor pairs up as $d$ and $k / d$).

2. **Counting Perfect Squares in $[1, n]$**:
   - The number of perfect squares less than or equal to `n` is simply $\lfloor\sqrt{n}\rfloor$.

---

## ⏱️ Complexity Analysis

- **Time Complexity:** $\mathcal{O}(1)$ — A single constant-time integer square root computation.
- **Space Complexity:** $\mathcal{O}(1)$ — No auxiliary data structures or recursion.

---

## 💻 Multi-Language Solutions

### ☕ Java (JDK 17)
```java
/**
 * Problem: LeetCode 319 - Bulb Switcher
 * Difficulty: Medium
 * Language: Java
 * Author: CodeByTushu
 */
class Solution {
    public int bulbSwitch(int n) {
        return (int) Math.sqrt(n);
    }
}
```

### 🐍 Python 3
```python
"""
Problem: LeetCode 319 - Bulb Switcher
Difficulty: Medium
Language: Python 3
Author: CodeByTushu
"""
import math


class Solution:
    def bulbSwitch(self, n: int) -> int:
        return math.isqrt(n)
```

### ⚡ C++ (C++20)
```cpp
/**
 * Problem: LeetCode 319 - Bulb Switcher
 * Difficulty: Medium
 * Language: C++
 * Author: CodeByTushu
 */
#include <cmath>
using namespace std;

class Solution {
public:
    int bulbSwitch(int n) {
        return static_cast<int>(sqrt(n));
    }
};
```

### 🌐 JavaScript (Node.js ES2022)
```javascript
/**
 * Problem: LeetCode 319 - Bulb Switcher
 * Difficulty: Medium
 * Language: JavaScript
 * Author: CodeByTushu
 */
/**
 * @param {number} n
 * @return {number}
 */
var bulbSwitch = function(n) {
    return Math.floor(Math.sqrt(n));
};
```
