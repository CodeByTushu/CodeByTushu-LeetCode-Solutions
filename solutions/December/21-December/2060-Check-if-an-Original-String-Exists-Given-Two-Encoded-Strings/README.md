# 2060. Check if an Original String Exists Given Two Encoded Strings

**Difficulty:** 🔴 Hard  
**LeetCode Link:** [https://leetcode.com/problems/check-if-an-original-string-exists-given-two-encoded-strings/](https://leetcode.com/problems/check-if-an-original-string-exists-given-two-encoded-strings/)  
**Video Walkthrough:** [Watch on YouTube](https://youtu.be/X5H3dKBx3yw)  
**Author:** CodeByTushu  

---

## 📝 Problem Statement

An original string, consisting of lowercase English letters, can be encoded by arbitrarily splitting it into non-empty substrings, replacing some of them with their lengths (as numeric strings), and concatenating the sequence.

Given two encoded strings `s1` and `s2`, consisting of lowercase English letters and digits `1-9` (inclusive), return `true` if there exists an original string that could be encoded as **both** `s1` and `s2`. Otherwise, return `false`.

Note: The test cases are generated such that the number of consecutive digits in `s1` and `s2` does not exceed `3`.

---

## 📌 Examples

### Example 1
```text
Input: s1 = "internationalization", s2 = "i18n"
Output: true
Explanation: "internationalization" can be encoded as both "internationalization" and "i18n".
```

### Example 2
```text
Input: s1 = "l123e", s2 = "44"
Output: true
Explanation: "leetcode" can be encoded as both "l123e" and "44".
```

### Example 3
```text
Input: s1 = "a5b", s2 = "c5b"
Output: false
Explanation: s1 must start with 'a' while s2 must start with 'c'.
```

---

## 🔒 Constraints

- `1 <= s1.length, s2.length <= 40`
- `s1` and `s2` consist of digits `1-9` (inclusive), and lowercase English letters only.
- The number of consecutive digits in `s1` and `s2` does not exceed `3`.

---

## 💡 Intuition & Approach

1. **DFS with Offset Difference `diff`**:
   - Track `(i, j, diff)` where `i` is the current index in `s1`, `j` is the current index in `s2`, and `diff` is the net number of wildcard characters `s1` is ahead of `s2` (`diff > 0` means `s1` has `diff` wildcards remaining; `diff < 0` means `s2` has `-diff` wildcards remaining).
   - If `s1[i]` (or `s2[j]`) is a digit, try all 1-, 2-, or 3-digit splits (`num`) and add/subtract `num` to `diff`.
   - If both point to letters (or end of string):
     - If `diff == 0`: characters `s1[i]` and `s2[j]` must match directly.
     - If `diff > 0`: advance `j` by 1 and decrement `diff`.
     - If `diff < 0`: advance `i` by 1 and increment `diff`.

2. **Failed-State Memoization**:
   - Pack `(i, j, diff)` into a single `long` key and store failed states in a `HashSet` so each state is evaluated at most once.

---

## ⏱️ Complexity Analysis

- **Time Complexity:** $\mathcal{O}(n \cdot m \cdot D)$ where $n, m \le 40$ and $D$ is the bounded range of `diff`.
- **Space Complexity:** $\mathcal{O}(n \cdot m \cdot D)$ for the memoized failed-state set plus $\mathcal{O}(n + m)$ recursion stack.

---

## 💻 Multi-Language Solutions

### ☕ Java (JDK 17)
```java
/**
 * Problem: LeetCode 2060 - Check if an Original String Exists Given Two Encoded Strings
 * Difficulty: Hard
 * Language: Java
 * Author: CodeByTushu
 */
import java.util.HashSet;
import java.util.Set;

class Solution {
    private String a, b;
    private int n, m;
    private Set<Long> failed = new HashSet<>();

    public boolean possiblyEquals(String s1, String s2) {
        a = s1;
        b = s2;
        n = s1.length();
        m = s2.length();
        return dfs(0, 0, 0);
    }

    private boolean dfs(int i, int j, int diff) {
        if (i == n && j == m) return diff == 0;

        long key = ((long) i * 41 + j) * 40001L + (diff + 20000);
        if (failed.contains(key)) return false;

        boolean res = false;

        if (i < n && Character.isDigit(a.charAt(i))) {
            int num = 0;
            for (int k = i; k < n && Character.isDigit(a.charAt(k)); k++) {
                num = num * 10 + (a.charAt(k) - '0');
                if (dfs(k + 1, j, diff + num)) { res = true; break; }
            }
        } else if (j < m && Character.isDigit(b.charAt(j))) {
            int num = 0;
            for (int k = j; k < m && Character.isDigit(b.charAt(k)); k++) {
                num = num * 10 + (b.charAt(k) - '0');
                if (dfs(i, k + 1, diff - num)) { res = true; break; }
            }
        } else if (diff == 0) {
            if (i < n && j < m && a.charAt(i) == b.charAt(j)) {
                res = dfs(i + 1, j + 1, 0);
            }
        } else if (diff > 0) {
            // s1 aage hai, s2 ka letter diff mein se ek position kha lega
            if (j < m) res = dfs(i, j + 1, diff - 1);
        } else {
            // s2 aage hai, s1 ka letter ek position kha lega
            if (i < n) res = dfs(i + 1, j, diff + 1);
        }

        if (!res) failed.add(key);
        return res;
    }
}
```

### 🐍 Python 3
```python
"""
Problem: LeetCode 2060 - Check if an Original String Exists Given Two Encoded Strings
Difficulty: Hard
Language: Python 3
Author: CodeByTushu
"""
class Solution:
    def possiblyEquals(self, s1: str, s2: str) -> bool:
        n, m = len(s1), len(s2)
        failed = set()

        def dfs(i: int, j: int, diff: int) -> bool:
            if i == n and j == m:
                return diff == 0

            state = (i, j, diff)
            if state in failed:
                return False

            res = False

            if i < n and s1[i].isdigit():
                num = 0
                k = i
                while k < n and s1[k].isdigit():
                    num = num * 10 + int(s1[k])
                    if dfs(k + 1, j, diff + num):
                        res = True
                        break
                    k += 1
            elif j < m and s2[j].isdigit():
                num = 0
                k = j
                while k < m and s2[k].isdigit():
                    num = num * 10 + int(s2[k])
                    if dfs(i, k + 1, diff - num):
                        res = True
                        break
                    k += 1
            elif diff == 0:
                if i < n and j < m and s1[i] == s2[j]:
                    res = dfs(i + 1, j + 1, 0)
            elif diff > 0:
                if j < m:
                    res = dfs(i, j + 1, diff - 1)
            else:
                if i < n:
                    res = dfs(i + 1, j, diff + 1)

            if not res:
                failed.add(state)
            return res

        return dfs(0, 0, 0)
```

### ⚡ C++ (C++20)
```cpp
/**
 * Problem: LeetCode 2060 - Check if an Original String Exists Given Two Encoded Strings
 * Difficulty: Hard
 * Language: C++
 * Author: CodeByTushu
 */
#include <string>
#include <unordered_set>
#include <cctype>
using namespace std;

class Solution {
public:
    bool possiblyEquals(string s1, string s2) {
        a = move(s1);
        b = move(s2);
        n = static_cast<int>(a.size());
        m = static_cast<int>(b.size());
        failed.clear();
        return dfs(0, 0, 0);
    }

private:
    string a, b;
    int n, m;
    unordered_set<long long> failed;

    bool dfs(int i, int j, int diff) {
        if (i == n && j == m) return diff == 0;

        long long key = (static_cast<long long>(i) * 41 + j) * 40001LL + (diff + 20000);
        if (failed.count(key)) return false;

        bool res = false;

        if (i < n && isdigit(static_cast<unsigned char>(a[i]))) {
            int num = 0;
            for (int k = i; k < n && isdigit(static_cast<unsigned char>(a[k])); k++) {
                num = num * 10 + (a[k] - '0');
                if (dfs(k + 1, j, diff + num)) {
                    res = true;
                    break;
                }
            }
        } else if (j < m && isdigit(static_cast<unsigned char>(b[j]))) {
            int num = 0;
            for (int k = j; k < m && isdigit(static_cast<unsigned char>(b[k])); k++) {
                num = num * 10 + (b[k] - '0');
                if (dfs(i, k + 1, diff - num)) {
                    res = true;
                    break;
                }
            }
        } else if (diff == 0) {
            if (i < n && j < m && a[i] == b[j]) {
                res = dfs(i + 1, j + 1, 0);
            }
        } else if (diff > 0) {
            if (j < m) res = dfs(i, j + 1, diff - 1);
        } else {
            if (i < n) res = dfs(i + 1, j, diff + 1);
        }

        if (!res) failed.insert(key);
        return res;
    }
};
```

### 🌐 JavaScript (Node.js ES2022)
```javascript
/**
 * Problem: LeetCode 2060 - Check if an Original String Exists Given Two Encoded Strings
 * Difficulty: Hard
 * Language: JavaScript
 * Author: CodeByTushu
 */
/**
 * @param {string} s1
 * @param {string} s2
 * @return {boolean}
 */
var possiblyEquals = function(s1, s2) {
    const n = s1.length;
    const m = s2.length;
    const failed = new Set();

    const isDigit = (ch) => ch >= '0' && ch <= '9';

    function dfs(i, j, diff) {
        if (i === n && j === m) return diff === 0;

        const key = (i * 41 + j) * 40001 + (diff + 20000);
        if (failed.has(key)) return false;

        let res = false;

        if (i < n && isDigit(s1[i])) {
            let num = 0;
            for (let k = i; k < n && isDigit(s1[k]); k++) {
                num = num * 10 + (s1.charCodeAt(k) - 48);
                if (dfs(k + 1, j, diff + num)) {
                    res = true;
                    break;
                }
            }
        } else if (j < m && isDigit(s2[j])) {
            let num = 0;
            for (let k = j; k < m && isDigit(s2[k]); k++) {
                num = num * 10 + (s2.charCodeAt(k) - 48);
                if (dfs(i, k + 1, diff - num)) {
                    res = true;
                    break;
                }
            }
        } else if (diff === 0) {
            if (i < n && j < m && s1[i] === s2[j]) {
                res = dfs(i + 1, j + 1, 0);
            }
        } else if (diff > 0) {
            if (j < m) res = dfs(i, j + 1, diff - 1);
        } else {
            if (i < n) res = dfs(i + 1, j, diff + 1);
        }

        if (!res) failed.add(key);
        return res;
    }

    return dfs(0, 0, 0);
};
```
