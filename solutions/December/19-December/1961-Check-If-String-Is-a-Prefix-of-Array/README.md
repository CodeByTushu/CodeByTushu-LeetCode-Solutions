# 1961. Check If String Is a Prefix of Array

**Difficulty:** 🟢 Easy  
**LeetCode Link:** [https://leetcode.com/problems/check-if-string-is-a-prefix-of-array/](https://leetcode.com/problems/check-if-string-is-a-prefix-of-array/)  
**Video Walkthrough:** [Watch on YouTube](https://youtu.be/cWlXT2WluYo)  
**Author:** CodeByTushu  

---

## 📝 Problem Statement

Given a string `s` and an array of strings `words`, determine whether `s` is a **prefix string** of `words`.

A string `s` is a **prefix string** of `words` if `s` can be made by concatenating the first `k` strings in `words` for some **positive** `k` no larger than `words.length`.

Return `true` if `s` is a **prefix string** of `words`, or `false` otherwise.

---

## 📌 Examples

### Example 1
```text
Input: s = "iloveleetcode", words = ["i","love","leetcode","apples"]
Output: true
Explanation:
s can be made by concatenating "i", "love", and "leetcode" together.
```

### Example 2
```text
Input: s = "iloveleetcode", words = ["apples","i","love","leetcode"]
Output: false
Explanation:
It is impossible to make s using a prefix of words.
```

---

## 🔒 Constraints

- `1 <= words.length <= 100`
- `1 <= words[i].length <= 20`
- `1 <= s.length <= 1000`
- `words[i]` and `s` consist of only lowercase English letters.

---

## 💡 Intuition & Approach

1. **Incremental Concatenation with Early Exit**:
   - Append each word from `words` in order into a `StringBuilder` (or string buffer).
   - If the accumulated length **exceeds** `s.length()`, no prefix of `words` can match `s` exactly, so return `false` immediately.
   - If the accumulated length **equals** `s.length()`, compare the built string with `s` once and return the result.
   - If all words are concatenated and the length is still smaller than `s.length()`, return `false`.

---

## ⏱️ Complexity Analysis

- **Time Complexity:** $\mathcal{O}(n + m)$ where $n = |s|$ and $m \le 20$ is the length of at most one overflowing word.
- **Space Complexity:** $\mathcal{O}(n)$ — Stores at most $n + m$ characters in the buffer.

---

## 💻 Multi-Language Solutions

### ☕ Java (JDK 17)
```java
/**
 * Problem: LeetCode 1961 - Check If String Is a Prefix of Array
 * Difficulty: Easy
 * Language: Java
 * Author: CodeByTushu
 */
class Solution {
    public boolean isPrefixString(String s, String[] words) {
        StringBuilder sb = new StringBuilder();

        for (String word : words) {
            sb.append(word);

            if (sb.length() > s.length()) return false;
            if (sb.length() == s.length()) return sb.toString().equals(s);
        }

        return false;
    }
}
```

### 🐍 Python 3
```python
"""
Problem: LeetCode 1961 - Check If String Is a Prefix of Array
Difficulty: Easy
Language: Python 3
Author: CodeByTushu
"""
from typing import List


class Solution:
    def isPrefixString(self, s: str, words: List[str]) -> bool:
        parts = []
        total_len = 0
        target_len = len(s)

        for word in words:
            parts.append(word)
            total_len += len(word)

            if total_len > target_len:
                return False
            if total_len == target_len:
                return "".join(parts) == s

        return False
```

### ⚡ C++ (C++20)
```cpp
/**
 * Problem: LeetCode 1961 - Check If String Is a Prefix of Array
 * Difficulty: Easy
 * Language: C++
 * Author: CodeByTushu
 */
#include <string>
#include <vector>
using namespace std;

class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {
        string built;
        built.reserve(s.size());

        for (const string& word : words) {
            built += word;

            if (built.size() > s.size()) return false;
            if (built.size() == s.size()) return built == s;
        }

        return false;
    }
};
```

### 🌐 JavaScript (Node.js ES2022)
```javascript
/**
 * Problem: LeetCode 1961 - Check If String Is a Prefix of Array
 * Difficulty: Easy
 * Language: JavaScript
 * Author: CodeByTushu
 */
/**
 * @param {string} s
 * @param {string[]} words
 * @return {boolean}
 */
var isPrefixString = function(s, words) {
    let built = "";

    for (const word of words) {
        built += word;

        if (built.length > s.length) return false;
        if (built.length === s.length) return built === s;
    }

    return false;
};
```
