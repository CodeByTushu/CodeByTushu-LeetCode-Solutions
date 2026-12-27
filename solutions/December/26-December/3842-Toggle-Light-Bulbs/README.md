# 3842. Toggle Light Bulbs

**Difficulty:** 🟢 Easy  
**LeetCode Link:** [https://leetcode.com/problems/toggle-light-bulbs/](https://leetcode.com/problems/toggle-light-bulbs/)  
**Video Walkthrough:** [Watch on YouTube](https://youtu.be/BzFsqjo7mTs?si=Y8tMBjfXsF5vULgl)  
**Author:** CodeByTushu  

---

## 📝 Problem Statement

You are given an array `bulbs` of integers between `1` and `100`.

There are `100` light bulbs numbered from `1` to `100`. All of them are switched off initially.

For each element `bulbs[i]` in the array `bulbs`:
- If the `bulbs[i]`-th light bulb is currently off, switch it on.
- Otherwise, switch it off.

Return the list of integers denoting the light bulbs that are on in the end, **sorted in ascending order**. If no bulb is on, return an empty list.

---

## 📌 Examples

### Example 1
```text
Input: bulbs = [10,30,20,10]
Output: [20,30]
Explanation:
- 10th bulb switched on, 30th on, 20th on, then 10th switched off.
- Only bulbs 20 and 30 remain on.
```

### Example 2
```text
Input: bulbs = [100,100]
Output: []
Explanation:
- 100th bulb is switched on, then switched off. No bulb remains on.
```

---

## 🔒 Constraints

- `1 <= bulbs.length <= 100`
- `1 <= bulbs[i] <= 100`

---

## 💡 Intuition & Approach

1. **Boolean Parity Array**:
   - Since bulb numbers are bounded within `[1, 100]`, use a fixed-size boolean array `on[101]` initialized to `false`.
   - For each bulb index `b` in `bulbs`, flip its state: `on[b] = !on[b]`.

2. **Sorted Collection Without Explicit Sorting**:
   - Scan `i` from `1` to `100` in ascending order and add every `i` with `on[i] == true` directly to `result`.

---

## ⏱️ Complexity Analysis

- **Time Complexity:** $\mathcal{O}(n)$ — Single pass over `bulbs` plus a fixed 100-iteration scan.
- **Space Complexity:** $\mathcal{O}(1)$ auxiliary space — Fixed-size boolean array of length `101` (excluding the output list).

---

## 💻 Multi-Language Solutions

### ☕ Java (JDK 17)
```java
/**
 * Problem: LeetCode 3842 - Toggle Light Bulbs
 * Difficulty: Easy
 * Language: Java
 * Author: CodeByTushu
 */
import java.util.ArrayList;
import java.util.List;

class Solution {
    public List<Integer> toggleLightBulbs(List<Integer> bulbs) {
        boolean[] on = new boolean[101];

        for (int b : bulbs) {
            on[b] = !on[b];
        }

        List<Integer> result = new ArrayList<>();
        for (int i = 1; i <= 100; i++) {
            if (on[i]) result.add(i);
        }

        return result;
    }
}
```

### 🐍 Python 3
```python
"""
Problem: LeetCode 3842 - Toggle Light Bulbs
Difficulty: Easy
Language: Python 3
Author: CodeByTushu
"""
from typing import List


class Solution:
    def toggleLightBulbs(self, bulbs: List[int]) -> List[int]:
        on = [False] * 101

        for b in bulbs:
            on[b] = not on[b]

        return [i for i in range(1, 101) if on[i]]
```

### ⚡ C++ (C++20)
```cpp
/**
 * Problem: LeetCode 3842 - Toggle Light Bulbs
 * Difficulty: Easy
 * Language: C++
 * Author: CodeByTushu
 */
#include <vector>
using namespace std;

class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {
        bool on[101] = {false};

        for (int b : bulbs) {
            on[b] = !on[b];
        }

        vector<int> result;
        for (int i = 1; i <= 100; i++) {
            if (on[i]) result.push_back(i);
        }

        return result;
    }
};
```

### 🌐 JavaScript (Node.js ES2022)
```javascript
/**
 * Problem: LeetCode 3842 - Toggle Light Bulbs
 * Difficulty: Easy
 * Language: JavaScript
 * Author: CodeByTushu
 */
/**
 * @param {number[]} bulbs
 * @return {number[]}
 */
var toggleLightBulbs = function(bulbs) {
    const on = new Array(101).fill(false);

    for (const b of bulbs) {
        on[b] = !on[b];
    }

    const result = [];
    for (let i = 1; i <= 100; i++) {
        if (on[i]) result.push(i);
    }

    return result;
};
```
