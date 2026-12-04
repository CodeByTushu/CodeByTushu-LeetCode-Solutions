# LeetCode 3884: First Matching Character From Both Ends

- **Publication Date:** 04 December 2026
- **Difficulty:** Easy
- **Problem Link:** [https://leetcode.com/problems/first-matching-character-from-both-ends/](https://leetcode.com/problems/first-matching-character-from-both-ends/)
- **YouTube Solution:** [Watch Full Walkthrough on YouTube](https://youtu.be/vpf3qB1gjyY)

---

## 💡 Problem Summary

You are given a string `s` of length `n` consisting of lowercase English letters.

Return the smallest index `i` such that `s[i] == s[n - i - 1]`.

If no such index exists, return `-1`.

---

### 🧪 Example Walkthrough

#### Example 1:
- **Input:** `s = "abcacbd"`
- **Output:** `1`
- **Explanation:**  
  At index `i = 1`, `s[1]` and `s[5]` are both `'b'`. No smaller index satisfies the condition, so the answer is `1`.

#### Example 2:
- **Input:** `s = "abc"`
- **Output:** `1`
- **Explanation:**  
  At index `i = 1`, the two compared positions coincide (`1 == 3 - 1 - 1`), so both characters are `'b'`. No smaller index satisfies the condition, so the answer is `1`.

#### Example 3:
- **Input:** `s = "abcdab"`
- **Output:** `-1`
- **Explanation:**  
  For every index `i`, the characters at positions `i` and `n - i - 1` are different. Therefore, no valid index exists, so the answer is `-1`.

---

### 🔒 Constraints

- $1 \le n == \text{s.length} \le 100$
- `s` consists of lowercase English letters.

---

## 🧠 Algorithmic Approach & Key Observations

### 1. Symmetric Mirror Indexing
- Each index `i` pairs symmetrically with its mirror counterpart from the end of the string at index `n - i - 1`.
- Scanning `i` sequentially from `0` to `n - 1` naturally tests candidates in **strictly increasing order** of index.
- The very first index where `s[i] == s[n - i - 1]` is guaranteed to be the smallest valid index.

### 2. Middle Element Behavior for Odd-Length Strings
- When `n` is odd, at `i = (n - 1) / 2`, the mirror index is `n - i - 1 = i`.
- Since any character equals itself (`s[i] == s[i]`), an odd-length string **always** finds a match at or before the midpoint!
- For even-length strings, if no pair matches, the loop finishes and cleanly returns `-1`.

---

## ⏱️ Complexity Analysis

| Metric | Complexity | Description |
| :--- | :---: | :--- |
| **Time Complexity** | $\mathcal{O}(n)$ | Scans `i` from `0` to `n - 1` with $\mathcal{O}(1)$ mirror index arithmetic and $\mathcal{O}(1)$ character comparison per step, exiting immediately on the first match (`1 ms`, Beats `81.30%` Java). |
| **Space Complexity** | $\mathcal{O}(1)$ | Uses only two scalar integer variables (`n` and `i`) with zero auxiliary collections or string copies (`42.94 MB` JVM memory). |

---

## 💻 Multi-Language Source Code

### Java (JDK 17)
```java
/**
 * Problem: LeetCode 3884 - First Matching Character From Both Ends
 * Difficulty: Easy
 * Language: Java
 * Author: CodeByTushu
 */
class Solution {
    public int firstMatchingIndex(String s) {
        int n = s.length();

        for (int i = 0; i < n; i++) {
            if (s.charAt(i) == s.charAt(n - i - 1)) {
                return i;
            }
        }

        return -1;
    }
}
```

### Python (Python 3)
```python
"""
Problem: LeetCode 3884 - First Matching Character From Both Ends
Difficulty: Easy
Language: Python 3
Author: CodeByTushu
"""
class Solution:
    def firstMatchingIndex(self, s: str) -> int:
        n = len(s)
        for i in range(n):
            if s[i] == s[n - i - 1]:
                return i
        return -1
```

### C++ (C++20)
```cpp
/**
 * Problem: LeetCode 3884 - First Matching Character From Both Ends
 * Difficulty: Easy
 * Language: C++
 * Author: CodeByTushu
 */
#include <string>

using namespace std;

class Solution {
public:
    int firstMatchingIndex(string s) {
        int n = static_cast<int>(s.size());
        for (int i = 0; i < n; i++) {
            if (s[i] == s[n - i - 1]) {
                return i;
            }
        }
        return -1;
    }
};
```

### JavaScript (Node.js ES2022)
```javascript
/**
 * Problem: LeetCode 3884 - First Matching Character From Both Ends
 * Difficulty: Easy
 * Language: JavaScript
 * Author: CodeByTushu
 */
/**
 * @param {string} s
 * @return {number}
 */
var firstMatchingIndex = function(s) {
    const n = s.length;
    for (let i = 0; i < n; i++) {
        if (s[i] === s[n - i - 1]) {
            return i;
        }
    }
    return -1;
};
```

---

## 🌐 Connect & Follow CodeByTushu

- 📺 **YouTube Channel:** [@codebytushu](https://www.youtube.com/@codebytushu)
- 🌐 **Official Solutions Portal:** [https://codebytushu.com/Leetcode/](https://codebytushu.com/Leetcode/)
- 🐙 **GitHub Repository:** [CodeByTushu-LeetCode-Solutions](https://github.com/CodeByTushu/CodeByTushu-LeetCode-Solutions)
- 💼 **LinkedIn Profile:** [CodeByTushu LinkedIn](https://www.linkedin.com/company/codebytushu/)
- 📸 **Instagram:** [@codebytushu](https://instagram.com/codebytushu/)
