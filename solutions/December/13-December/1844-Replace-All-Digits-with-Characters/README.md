# 1844. Replace All Digits with Characters

**Difficulty:** 🟢 Easy  
**LeetCode Link:** [https://leetcode.com/problems/replace-all-digits-with-characters/](https://leetcode.com/problems/replace-all-digits-with-characters/)  
**Video Walkthrough:** [Watch on YouTube](https://youtu.be/S-3RGeNhOWU)  
**Author:** CodeByTushu  

---

## 📝 Problem Statement

You are given a **0-indexed** string `s` that has lowercase English letters in its **even** indices and digits in its **odd** indices.

You must define a function `shift(c, x)`, where `c` is a character and `x` is a digit, that returns the `x`-th character after `c` (e.g., `shift('a', 5) = 'f'` and `shift('x', 0) = 'x'`).

For every **odd** index `i`, you want to replace the digit `s[i]` with `shift(s[i-1], s[i])`.

Return `s` *after replacing all digits*. It is guaranteed that `shift(s[i-1], s[i])` will never exceed `'z'`.

---

## 💡 Intuition & Approach

1. **Direct ASCII Offset Calculation**:
   - Since lowercase English letters are contiguous in ASCII (`'a'` to `'z'`), shifting letter `c` by digit `d` is simply `(char)(c + (d - '0'))`.
   - Convert `s` to a mutable character buffer (or mutate `std::string` directly in C++), iterate only across odd indices `i = 1, 3, 5, ...`, and replace `arr[i]` using `arr[i - 1]`.

---

## ⏱️ Complexity Analysis

- **Time Complexity:** $\mathcal{O}(n)$ — Single linear pass stepping by `2` across odd indices.
- **Space Complexity:** $\mathcal{O}(n)$ in Java, Python, and JavaScript for the mutable character buffer ($\mathcal{O}(1)$ auxiliary space in C++).

---

## 💻 Multi-Language Solutions

### ☕ Java (JDK 17)
```java
/**
 * Problem: LeetCode 1844 - Replace All Digits with Characters
 * Difficulty: Easy
 * Language: Java
 * Author: CodeByTushu
 */
class Solution {
    public String replaceDigits(String s) {
        char[] arr = s.toCharArray();

        for (int i = 1; i < arr.length; i += 2) {
            arr[i] = (char) (arr[i - 1] + (arr[i] - '0'));
        }

        return new String(arr);
    }
}
```

### 🐍 Python 3
```python
"""
Problem: LeetCode 1844 - Replace All Digits with Characters
Difficulty: Easy
Language: Python 3
Author: CodeByTushu
"""
class Solution:
    def replaceDigits(self, s: str) -> str:
        arr = list(s)

        for i in range(1, len(arr), 2):
            arr[i] = chr(ord(arr[i - 1]) + int(arr[i]))

        return "".join(arr)
```

### ⚡ C++ (C++20)
```cpp
/**
 * Problem: LeetCode 1844 - Replace All Digits with Characters
 * Difficulty: Easy
 * Language: C++
 * Author: CodeByTushu
 */
#include <string>
using namespace std;

class Solution {
public:
    string replaceDigits(string s) {
        for (size_t i = 1; i < s.size(); i += 2) {
            s[i] = static_cast<char>(s[i - 1] + (s[i] - '0'));
        }
        return s;
    }
};
```

### 🌐 JavaScript (Node.js ES2022)
```javascript
/**
 * Problem: LeetCode 1844 - Replace All Digits with Characters
 * Difficulty: Easy
 * Language: JavaScript
 * Author: CodeByTushu
 */
/**
 * @param {string} s
 * @return {string}
 */
var replaceDigits = function(s) {
    const arr = s.split('');

    for (let i = 1; i < arr.length; i += 2) {
        arr[i] = String.fromCharCode(arr[i - 1].charCodeAt(0) + Number(arr[i]));
    }

    return arr.join('');
};
```
