# 2301. Match Substring After Replacement

**Difficulty:** 🔴 Hard  
**LeetCode Link:** [https://leetcode.com/problems/match-substring-after-replacement/](https://leetcode.com/problems/match-substring-after-replacement/)  
**Video Walkthrough:** [Watch on YouTube](https://youtu.be/rIac8eUck6c)  
**Author:** CodeByTushu  

---

## 📝 Problem Statement

You are given two strings `s` and `sub`. You are also given a 2D character array `mappings` where `mappings[i] = [old_i, new_i]` indicates that you may perform the following operation **any number of times**:

- Replace a character `old_i` of `sub` with `new_i`.

Each character in `sub` **cannot** be replaced more than once.

Return `true` if it is possible to make `sub` a substring of `s` by replacing zero or more characters according to `mappings`. Otherwise, return `false`.

A **substring** is a contiguous non-empty sequence of characters within a string.

---

## 📌 Examples

### Example 1
```text
Input: s = "fool3e7bar", sub = "leet", mappings = [["e","3"],["t","7"],["t","8"]]
Output: true
Explanation: Replace the first 'e' in sub with '3' and 't' in sub with '7'.
Now sub = "l3e7" is a substring of s, so we return true.
```

### Example 2
```text
Input: s = "fooleetbar", sub = "f00l", mappings = [["o","0"]]
Output: false
Explanation: The string "f00l" is not a substring of s and no replacements can be made.
Note that we cannot replace '0' with 'o'.
```

### Example 3
```text
Input: s = "Fool33tbaR", sub = "leetd", mappings = [["e","3"],["t","7"],["t","8"],["d","b"],["p","b"]]
Output: true
Explanation: Replace the first and second 'e' in sub with '3' and 'd' in sub with 'b'.
Now sub = "l33tb" is a substring of s, so we return true.
```

---

## 🔒 Constraints

- `1 <= sub.length <= s.length <= 5000`
- `0 <= mappings.length <= 1000`
- `mappings[i].length == 2`
- `old_i != new_i`
- `s` and `sub` consist of uppercase and lowercase English letters and digits.
- `old_i` and `new_i` are either uppercase or lowercase English letters or digits.

---

## 💡 Intuition & Approach

1. **Direct Mapping Lookup Table (`128 × 128`)**:
   - Since each character in `sub` can be replaced **at most once**, replacement rules are strictly one-step (`old_i -> new_i`), never chained.
   - All characters in `s`, `sub`, and `mappings` are standard ASCII letters or digits (codes `< 128`).
   - Precompute a fixed-size `128 × 128` boolean table `can[a][b]` where `can[a][b] = true` if character `a` can be replaced with character `b`.

2. **Sliding Window Substring Matching**:
   - Let $N = \text{s.length}$ and $K = \text{sub.length}$.
   - Slide a window of length $K$ across every valid starting index $i \in [0, N - K]$.
   - For each offset $j \in [0, K - 1]$, check whether `sub[j] == s[i + j]` or `can[sub[j]][s[i + j]]` is `true`.
   - Break early on the first mismatch for window $i$, and return `true` immediately if all $K$ positions match.

---

## ⏱️ Complexity Analysis

- **Time Complexity:** $\mathcal{O}(M + (N - K + 1) \cdot K)$ where $M$ is `mappings.length`, $N$ is `s.length`, and $K$ is `sub.length`. With $N, K \le 5000$ and $M \le 1000$, early-exit window checks execute in $\sim 102\text{ ms}$ on LeetCode.
- **Space Complexity:** $\mathcal{O}(1)$ auxiliary space — only a fixed `128 × 128` ASCII boolean lookup matrix and scalar loop variables are used.

---

## 💻 Multi-Language Solutions

### ☕ Java (JDK 17)
```java
/**
 * Problem: LeetCode 2301 - Match Substring After Replacement
 * Difficulty: Hard
 * Language: Java
 * Author: CodeByTushu
 */
class Solution {
    public boolean matchReplacement(String s, String sub, char[][] mappings) {
        // can[a][b] = true if character a can be replaced with b
        boolean[][] can = new boolean[128][128];
        for (char[] m : mappings) {
            can[m[0]][m[1]] = true;
        }

        int n = s.length();
        int k = sub.length();

        for (int i = 0; i + k <= n; i++) {
            boolean match = true;

            for (int j = 0; j < k; j++) {
                char a = sub.charAt(j);
                char b = s.charAt(i + j);

                // Either already equal, or a can be replaced with b
                if (a != b && !can[a][b]) {
                    match = false;
                    break;
                }
            }

            if (match) return true;
        }

        return false;
    }
}
```

### 🐍 Python 3
```python
"""
Problem: LeetCode 2301 - Match Substring After Replacement
Difficulty: Hard
Language: Python 3
Author: CodeByTushu
"""
from typing import List


class Solution:
    def matchReplacement(self, s: str, sub: str, mappings: List[List[str]]) -> bool:
        can = [[False] * 128 for _ in range(128)]
        for old_ch, new_ch in mappings:
            can[ord(old_ch)][ord(new_ch)] = True

        n = len(s)
        k = len(sub)

        for i in range(n - k + 1):
            match = True
            for j in range(k):
                a = sub[j]
                b = s[i + j]
                if a != b and not can[ord(a)][ord(b)]:
                    match = False
                    break
            if match:
                return True

        return False
```

### ⚡ C++ (C++20)
```cpp
/**
 * Problem: LeetCode 2301 - Match Substring After Replacement
 * Difficulty: Hard
 * Language: C++
 * Author: CodeByTushu
 */
#include <string>
#include <vector>
#include <array>
using namespace std;

class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        array<array<bool, 128>, 128> can{};
        for (const auto& m : mappings) {
            can[static_cast<unsigned char>(m[0])][static_cast<unsigned char>(m[1])] = true;
        }

        int n = static_cast<int>(s.size());
        int k = static_cast<int>(sub.size());

        for (int i = 0; i + k <= n; i++) {
            bool match = true;
            for (int j = 0; j < k; j++) {
                unsigned char a = static_cast<unsigned char>(sub[j]);
                unsigned char b = static_cast<unsigned char>(s[i + j]);
                if (a != b && !can[a][b]) {
                    match = false;
                    break;
                }
            }
            if (match) return true;
        }

        return false;
    }
};
```

### 🌐 JavaScript (Node.js ES2022)
```javascript
/**
 * Problem: LeetCode 2301 - Match Substring After Replacement
 * Difficulty: Hard
 * Language: JavaScript
 * Author: CodeByTushu
 */
/**
 * @param {string} s
 * @param {string} sub
 * @param {character[][]} mappings
 * @return {boolean}
 */
var matchReplacement = function(s, sub, mappings) {
    const can = Array.from({ length: 128 }, () => new Uint8Array(128));
    for (const [oldCh, newCh] of mappings) {
        can[oldCh.charCodeAt(0)][newCh.charCodeAt(0)] = 1;
    }

    const n = s.length;
    const k = sub.length;

    for (let i = 0; i + k <= n; i++) {
        let match = true;
        for (let j = 0; j < k; j++) {
            const a = sub.charCodeAt(j);
            const b = s.charCodeAt(i + j);
            if (a !== b && !can[a][b]) {
                match = false;
                break;
            }
        }
        if (match) return true;
    }

    return false;
};
```
