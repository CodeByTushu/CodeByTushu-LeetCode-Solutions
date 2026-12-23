# 2262. Total Appeal of A String

**Difficulty:** 🔴 Hard  
**LeetCode Link:** [https://leetcode.com/problems/total-appeal-of-a-string/](https://leetcode.com/problems/total-appeal-of-a-string/)  
**Video Walkthrough:** [Watch on YouTube](https://youtu.be/ztc83ZPQrVM)  
**Author:** CodeByTushu  

---

## 📝 Problem Statement

The **appeal** of a string is the number of **distinct** characters found in the string.

- For example, the appeal of `"abbca"` is `3` because it has `3` distinct characters: `'a'`, `'b'`, and `'c'`.

Given a string `s`, return *the **total appeal of all of its substrings***.

A **substring** is a contiguous sequence of characters within a string.

---

## 📌 Examples

### Example 1
```text
Input: s = "abbca"
Output: 28
Explanation:
- Length 1: "a"(1), "b"(1), "b"(1), "c"(1), "a"(1) -> 5
- Length 2: "ab"(2), "bb"(1), "bc"(2), "ca"(2) -> 7
- Length 3: "abb"(2), "bbc"(2), "bca"(3) -> 7
- Length 4: "abbc"(3), "bbca"(3) -> 6
- Length 5: "abbca"(3) -> 3
Total sum = 5 + 7 + 7 + 6 + 3 = 28.
```

### Example 2
```text
Input: s = "code"
Output: 20
Explanation:
- Length 1: 1 + 1 + 1 + 1 = 4
- Length 2: 2 + 2 + 2 = 6
- Length 3: 3 + 3 = 6
- Length 4: 4
Total sum = 4 + 6 + 6 + 4 = 20.
```

---

## 🔒 Constraints

- `1 <= s.length <= 10^5`
- `s` consists of lowercase English letters.

---

## 💡 Intuition & Approach

1. **Contribution Technique (First Occurrence in Substring)**:
   - To avoid double-counting duplicate characters inside the same substring, credit each character occurrence `s[i]` only to those substrings where `s[i]` is the **first** appearance of that character.
   - Let `last[c]` be the previous index where character `c` appeared (`-1` if not seen yet).
   - A substring `[l, r]` has `s[i]` as the first occurrence of `c` if and only if:
     - `last[c] < l <= i` → `(i - last[c])` choices for `l`.
     - `i <= r < n` → `(n - i)` choices for `r`.
   - Therefore, index `i` contributes `(long) (i - last[c]) * (n - i)` to the total appeal.

2. **Single Linear Pass**:
   - Update `last[c] = i` after adding its contribution, yielding $\mathcal{O}(n)$ time and $\mathcal{O}(1)$ space.

---

## ⏱️ Complexity Analysis

- **Time Complexity:** $\mathcal{O}(n)$ — Single pass over string `s` of length `n`.
- **Space Complexity:** $\mathcal{O}(1)$ — Fixed-size integer array `last[26]`.

---

## 💻 Multi-Language Solutions

### ☕ Java (JDK 17)
```java
/**
 * Problem: LeetCode 2262 - Total Appeal of A String
 * Difficulty: Hard
 * Language: Java
 * Author: CodeByTushu
 */
import java.util.Arrays;

class Solution {
    public long appealSum(String s) {
        int n = s.length();
        int[] last = new int[26];
        Arrays.fill(last, -1);

        long ans = 0;
        for (int i = 0; i < n; i++) {
            int c = s.charAt(i) - 'a';
            ans += (long) (i - last[c]) * (n - i);
            last[c] = i;
        }

        return ans;
    }
}
```

### 🐍 Python 3
```python
"""
Problem: LeetCode 2262 - Total Appeal of A String
Difficulty: Hard
Language: Python 3
Author: CodeByTushu
"""
class Solution:
    def appealSum(self, s: str) -> int:
        n = len(s)
        last = [-1] * 26
        ans = 0

        for i, ch in enumerate(s):
            c = ord(ch) - ord('a')
            ans += (i - last[c]) * (n - i)
            last[c] = i

        return ans
```

### ⚡ C++ (C++20)
```cpp
/**
 * Problem: LeetCode 2262 - Total Appeal of A String
 * Difficulty: Hard
 * Language: C++
 * Author: CodeByTushu
 */
#include <string>
#include <array>
using namespace std;

class Solution {
public:
    long long appealSum(string s) {
        int n = static_cast<int>(s.size());
        array<int, 26> last;
        last.fill(-1);

        long long ans = 0;
        for (int i = 0; i < n; i++) {
            int c = s[i] - 'a';
            ans += static_cast<long long>(i - last[c]) * (n - i);
            last[c] = i;
        }

        return ans;
    }
};
```

### 🌐 JavaScript (Node.js ES2022)
```javascript
/**
 * Problem: LeetCode 2262 - Total Appeal of A String
 * Difficulty: Hard
 * Language: JavaScript
 * Author: CodeByTushu
 */
/**
 * @param {string} s
 * @return {number}
 */
var appealSum = function(s) {
    const n = s.length;
    const last = new Int32Array(26).fill(-1);
    let ans = 0;

    for (let i = 0; i < n; i++) {
        const c = s.charCodeAt(i) - 97;
        ans += (i - last[c]) * (n - i);
        last[c] = i;
    }

    return ans;
};
```
