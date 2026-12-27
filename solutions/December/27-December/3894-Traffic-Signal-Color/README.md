# 3894. Traffic Signal Color

**Difficulty:** 🟢 Easy  
**LeetCode Link:** [https://leetcode.com/problems/traffic-signal-color/](https://leetcode.com/problems/traffic-signal-color/)  
**Video Walkthrough:** [Watch on YouTube](https://youtu.be/nG46p9SvPv0)  
**Author:** CodeByTushu  

---

## 📝 Problem Statement

You are given an integer `timer` representing the remaining time (in seconds) on a traffic signal.

The signal follows these rules:
- If `timer == 0`, the signal is `"Green"`.
- If `timer == 30`, the signal is `"Orange"`.
- If `30 < timer <= 90`, the signal is `"Red"`.

Return the current state of the signal. If none of the above conditions are met, return `"Invalid"`.

---

## 📌 Examples

### Example 1
```text
Input: timer = 60
Output: "Red"
Explanation:
Since timer = 60, and 30 < timer <= 90, the answer is "Red".
```

### Example 2
```text
Input: timer = 5
Output: "Invalid"
Explanation:
Since timer = 5, it does not satisfy any of the given conditions, the answer is "Invalid".
```

---

## 🔒 Constraints

- `0 <= timer <= 1000`

---

## 💡 Intuition & Approach

Directly evaluate the three mutually exclusive rules in order:
1. If `timer == 0`, return `"Green"`.
2. If `timer == 30`, return `"Orange"`.
3. If `timer > 30 && timer <= 90`, return `"Red"`.
4. Otherwise, return `"Invalid"`.

---

## ⏱️ Complexity Analysis

- **Time Complexity:** $\mathcal{O}(1)$ — At most 3 constant-time integer comparisons.
- **Space Complexity:** $\mathcal{O}(1)$ — Zero auxiliary data structures.

---

## 💻 Multi-Language Solutions

### ☕ Java (JDK 17)
```java
/**
 * Problem: LeetCode 3894 - Traffic Signal Color
 * Difficulty: Easy
 * Language: Java
 * Author: CodeByTushu
 */
class Solution {
    public String trafficSignal(int timer) {
        if (timer == 0) return "Green";
        if (timer == 30) return "Orange";
        if (timer > 30 && timer <= 90) return "Red";
        return "Invalid";
    }
}
```

### 🐍 Python 3
```python
"""
Problem: LeetCode 3894 - Traffic Signal Color
Difficulty: Easy
Language: Python 3
Author: CodeByTushu
"""
class Solution:
    def trafficSignal(self, timer: int) -> str:
        if timer == 0:
            return "Green"
        if timer == 30:
            return "Orange"
        if 30 < timer <= 90:
            return "Red"
        return "Invalid"
```

### ⚡ C++ (C++20)
```cpp
/**
 * Problem: LeetCode 3894 - Traffic Signal Color
 * Difficulty: Easy
 * Language: C++
 * Author: CodeByTushu
 */
#include <string>
using namespace std;

class Solution {
public:
    string trafficSignal(int timer) {
        if (timer == 0) return "Green";
        if (timer == 30) return "Orange";
        if (timer > 30 && timer <= 90) return "Red";
        return "Invalid";
    }
};
```

### 🌐 JavaScript (Node.js ES2022)
```javascript
/**
 * Problem: LeetCode 3894 - Traffic Signal Color
 * Difficulty: Easy
 * Language: JavaScript
 * Author: CodeByTushu
 */
/**
 * @param {number} timer
 * @return {string}
 */
var trafficSignal = function(timer) {
    if (timer === 0) return "Green";
    if (timer === 30) return "Orange";
    if (timer > 30 && timer <= 90) return "Red";
    return "Invalid";
};
```
