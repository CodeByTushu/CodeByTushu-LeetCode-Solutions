# 3983. Subsequence After One Replacement

**Difficulty:** 🟡 Medium  
**LeetCode Link:** [https://leetcode.com/problems/subsequence-after-one-replacement/](https://leetcode.com/problems/subsequence-after-one-replacement/)  
**Video Walkthrough:** [Watch on YouTube](https://youtu.be/WJywhvLtyUg)  
**Author:** CodeByTushu  

---

## 📝 Problem Statement

You are given two strings `s` and `t` consisting of lowercase English letters.

You may choose **at most** one index in `s` and replace the character at that index with any lowercase English letter.

Return `true` if it is possible to make `s` a **subsequence** of `t`; otherwise, return `false`.

---

## 📌 Examples

### Example 1
```text
Input: s = "cat", t = "chat"
Output: true
Explanation:
- Replace s[1] from 'a' to 'h'. The resulting string is "cht".
- "cht" is a subsequence of "chat" because we can match 'c', 'h', and 't' in order.
```

### Example 2
```text
Input: s = "plane", t = "apple"
Output: false
Explanation:
- The characters 'p', 'l', and 'e' can be matched in t, but the remaining characters cannot be matched while preserving the required order.
- Even after replacing any one character in s, it is impossible to make s a subsequence of t.
```

---

## 🔒 Constraints

- `1 <= s.length, t.length <= 10^5`
- `s` and `t` consist only of lowercase English letters.

---

## 💡 Intuition & Approach

1. **Greedy Prefix & Suffix Precomputation**:
   - Let $n = |s|$ and $m = |t|$. If $n > m$, return `false` immediately.
   - Compute `pre[i]`: the **next available index in `t`** after greedily matching prefix `s[0..i-1]` from left to right (`m + 1` if impossible). If `pre[n] <= m`, `s` is already a subsequence of `t` with zero replacements.
   - Compute `suf[i]`: the **smallest index in `t`** where a greedy right-to-left match of suffix `s[i..n-1]` starts (`-1` if impossible).

2. **Wildcard Split Check**:
   - Replacing `s[i]` with any matching character in `t` is equivalent to treating `s[i]` as a wildcard.
   - For any index $i \in [0, n - 1]$, if `pre[i] <= m`, `suf[i + 1] >= 0`, and `pre[i] < suf[i + 1]`, there is at least one character in `t` strictly between the matched prefix `s[0..i-1]` and suffix `s[i+1..n-1]`, so we can replace `s[i]` with `t[pre[i]]` and return `true`.

---

## ⏱️ Complexity Analysis

- **Time Complexity:** $\mathcal{O}(n + m)$ — Two monotonic two-pointer scans (`pre` and `suf`) plus one $\mathcal{O}(n)$ wildcard split pass.
- **Space Complexity:** $\mathcal{O}(n)$ — Two integer arrays `pre[n + 1]` and `suf[n + 1]`.

---

## 💻 Multi-Language Solutions

### ☕ Java (JDK 17)
```java
/**
 * Problem: LeetCode 3983 - Subsequence After One Replacement
 * Difficulty: Medium
 * Language: Java
 * Author: CodeByTushu
 */
class Solution {
    public boolean canMakeSubsequence(String s, String t) {
        int n = s.length();
        int m = t.length();

        if (n > m) return false;

        // pre[i] = next free index in t after greedily matching s[0..i-1] from left (m + 1 if impossible)
        int[] pre = new int[n + 1];
        pre[0] = 0;
        for (int i = 0; i < n; i++) {
            if (pre[i] > m) {
                pre[i + 1] = m + 1;
                continue;
            }
            int j = pre[i];
            while (j < m && t.charAt(j) != s.charAt(i)) j++;
            pre[i + 1] = (j < m) ? j + 1 : m + 1;
        }

        // Already a subsequence without any replacement
        if (pre[n] <= m) return true;

        // suf[i] = smallest index in t where greedy right-to-left match of s[i..n-1] starts (-1 if impossible)
        int[] suf = new int[n + 1];
        suf[n] = m;
        for (int i = n - 1; i >= 0; i--) {
            if (suf[i + 1] < 0) {
                suf[i] = -1;
                continue;
            }
            int j = suf[i + 1] - 1;
            while (j >= 0 && t.charAt(j) != s.charAt(i)) j--;
            suf[i] = j;
        }

        // Treat index i as a wildcard: s[0..i-1] prefix + any char at s[i] + s[i+1..n-1] suffix
        for (int i = 0; i < n; i++) {
            if (pre[i] > m) break;
            if (suf[i + 1] < 0) continue;
            if (pre[i] < suf[i + 1]) return true;
        }

        return false;
    }
}
```

### 🐍 Python 3
```python
"""
Problem: LeetCode 3983 - Subsequence After One Replacement
Difficulty: Medium
Language: Python 3
Author: CodeByTushu
"""
class Solution:
    def canMakeSubsequence(self, s: str, t: str) -> bool:
        n, m = len(s), len(t)
        if n > m:
            return False

        pre = [0] * (n + 1)
        for i in range(n):
            if pre[i] > m:
                pre[i + 1] = m + 1
                continue
            j = pre[i]
            while j < m and t[j] != s[i]:
                j += 1
            pre[i + 1] = j + 1 if j < m else m + 1

        if pre[n] <= m:
            return True

        suf = [0] * (n + 1)
        suf[n] = m
        for i in range(n - 1, -1, -1):
            if suf[i + 1] < 0:
                suf[i] = -1
                continue
            j = suf[i + 1] - 1
            while j >= 0 and t[j] != s[i]:
                j -= 1
            suf[i] = j

        for i in range(n):
            if pre[i] > m:
                break
            if suf[i + 1] < 0:
                continue
            if pre[i] < suf[i + 1]:
                return True

        return False
```

### ⚡ C++ (C++20)
```cpp
/**
 * Problem: LeetCode 3983 - Subsequence After One Replacement
 * Difficulty: Medium
 * Language: C++
 * Author: CodeByTushu
 */
#include <string>
#include <vector>
using namespace std;

class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = static_cast<int>(s.size());
        int m = static_cast<int>(t.size());
        if (n > m) return false;

        vector<int> pre(n + 1, 0);
        for (int i = 0; i < n; i++) {
            if (pre[i] > m) {
                pre[i + 1] = m + 1;
                continue;
            }
            int j = pre[i];
            while (j < m && t[j] != s[i]) j++;
            pre[i + 1] = (j < m) ? j + 1 : m + 1;
        }

        if (pre[n] <= m) return true;

        vector<int> suf(n + 1, 0);
        suf[n] = m;
        for (int i = n - 1; i >= 0; i--) {
            if (suf[i + 1] < 0) {
                suf[i] = -1;
                continue;
            }
            int j = suf[i + 1] - 1;
            while (j >= 0 && t[j] != s[i]) j--;
            suf[i] = j;
        }

        for (int i = 0; i < n; i++) {
            if (pre[i] > m) break;
            if (suf[i + 1] < 0) continue;
            if (pre[i] < suf[i + 1]) return true;
        }

        return false;
    }
};
```

### 🌐 JavaScript (Node.js ES2022)
```javascript
/**
 * Problem: LeetCode 3983 - Subsequence After One Replacement
 * Difficulty: Medium
 * Language: JavaScript
 * Author: CodeByTushu
 */
/**
 * @param {string} s
 * @param {string} t
 * @return {boolean}
 */
var canMakeSubsequence = function(s, t) {
    const n = s.length;
    const m = t.length;
    if (n > m) return false;

    const pre = new Int32Array(n + 1);
    for (let i = 0; i < n; i++) {
        if (pre[i] > m) {
            pre[i + 1] = m + 1;
            continue;
        }
        let j = pre[i];
        while (j < m && t.charCodeAt(j) !== s.charCodeAt(i)) j++;
        pre[i + 1] = (j < m) ? j + 1 : m + 1;
    }

    if (pre[n] <= m) return true;

    const suf = new Int32Array(n + 1);
    suf[n] = m;
    for (let i = n - 1; i >= 0; i--) {
        if (suf[i + 1] < 0) {
            suf[i] = -1;
            continue;
        }
        let j = suf[i + 1] - 1;
        while (j >= 0 && t.charCodeAt(j) !== s.charCodeAt(i)) j--;
        suf[i] = j;
    }

    for (let i = 0; i < n; i++) {
        if (pre[i] > m) break;
        if (suf[i + 1] < 0) continue;
        if (pre[i] < suf[i + 1]) return true;
    }

    return false;
};
```
