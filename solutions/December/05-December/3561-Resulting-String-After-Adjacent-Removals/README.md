# LeetCode 3561: Resulting String After Adjacent Removals

- **Publication Date:** 05 December 2026
- **Difficulty:** Medium
- **Problem Link:** [https://leetcode.com/problems/resulting-string-after-adjacent-removals/](https://leetcode.com/problems/resulting-string-after-adjacent-removals/)
- **YouTube Solution:** [Watch Full Walkthrough on YouTube](https://youtu.be/546nPgG1Jqg)

---

## 💡 Problem Summary

You are given a string `s` consisting of lowercase English letters.

You **must** repeatedly perform the following operation while the string `s` has at least two **consecutive** characters:
- Remove the **leftmost** pair of **adjacent** characters in the string that are **consecutive** in the alphabet, in either order (e.g., `'a'` and `'b'`, or `'b'` and `'a'`).
- Shift the remaining characters to the left to fill the gap.

Return the resulting string after no more operations can be performed.

> **Note:** Consider the alphabet as circular, thus `'a'` and `'z'` are consecutive.

---

### 🧪 Example Walkthrough

#### Example 1:
- **Input:** `s = "abc"`
- **Output:** `"c"`
- **Explanation:**  
  Remove `"ab"` from the string, leaving `"c"` as the remaining string. No further operations are possible.

#### Example 2:
- **Input:** `s = "adcb"`
- **Output:** `""`
- **Explanation:**  
  1. Remove `"dc"` from the string, leaving `"ab"`.
  2. Remove `"ab"` from the string, leaving `""`.
  No further operations are possible.

#### Example 3:
- **Input:** `s = "zadb"`
- **Output:** `"db"`
- **Explanation:**  
  1. Remove `"za"` (circularly consecutive `'z'` and `'a'`), leaving `"db"`.
  2. `'d'` and `'b'` are not consecutive (`|d - b| = 2`). Result is `"db"`.

---

### 🔒 Constraints

- $1 \le \text{s.length} \le 10^5$
- `s` consists only of lowercase English letters.

---

## 🧠 Algorithmic Approach & Key Observations

### 1. Stack-Based Cascade Simulation
- Removing an adjacent pair $(i, j)$ causes characters immediately before $i$ and immediately after $j$ to become adjacent—potentially triggering chain-reaction removals (e.g., `"adcb"` $\to$ `"ab"` $\to$ `""`).
- Simulating removals directly on a string with repeated shifts would cost $\mathcal{O}(n^2)$ time.
- Instead, a **Stack** (or `StringBuilder` / mutable string acting as a stack) maintains the surviving prefix to the left of the current scan index.

### 2. Circular Consecutive Check
- Two lowercase letters `a` and `b` are consecutive in the linear alphabet if their ASCII difference is `1`:
  $$|a - b| == 1$$
- Considering the circular wrap-around between `'a'` (ASCII 97) and `'z'` (ASCII 122), their absolute difference is `25`:
  $$|a - b| == 25$$
- Thus, the exact condition for removing the top of the stack and the incoming character `c` is simply `diff == 1 || diff == 25`.

### 3. Single-Pass Amortized $\mathcal{O}(n)$ Execution
- For each character `c` in `s`:
  - Check the top of `sb` (`sb.charAt(len - 1)`).
  - If `diff == 1 || diff == 25`, pop the top character (`sb.deleteCharAt(len - 1)`) in $\mathcal{O}(1)$ time and skip appending `c`.
  - Otherwise, append `c`.
- Crucially, removing the **leftmost** valid pair always matches greedy left-to-right stack cancellation!

---

## ⏱️ Complexity Analysis

| Metric | Complexity | Description |
| :--- | :---: | :--- |
| **Time Complexity** | $\mathcal{O}(n)$ | Each of the $n$ characters is pushed onto `StringBuilder sb` at most once and popped from the end at most once in $\mathcal{O}(1)$ time without array shifting (`77 ms`, Beats `94.50%` Java). |
| **Space Complexity** | $\mathcal{O}(n)$ | `StringBuilder sb` holds at most $n$ surviving characters without boxed `Character` wrapper objects, using $\mathcal{O}(1)$ recursion stack space (`47.54 MB`, Beats `76.15%` Java). |

---

## 💻 Multi-Language Source Code

### Java (JDK 17)
```java
/**
 * Problem: LeetCode 3561 - Resulting String After Adjacent Removals
 * Difficulty: Medium
 * Language: Java
 * Author: CodeByTushu
 */
class Solution {
    public String resultingString(String s) {
        StringBuilder sb = new StringBuilder();

        for (char c : s.toCharArray()) {
            int len = sb.length();

            if (len > 0) {
                int diff = Math.abs(sb.charAt(len - 1) - c);

                // consecutive: diff 1 ya circular ('a' aur 'z', diff 25)
                if (diff == 1 || diff == 25) {
                    sb.deleteCharAt(len - 1); // pair hata do
                    continue;
                }
            }

            sb.append(c);
        }

        return sb.toString();
    }
}
```

### Python (Python 3)
```python
"""
Problem: LeetCode 3561 - Resulting String After Adjacent Removals
Difficulty: Medium
Language: Python 3
Author: CodeByTushu
"""
class Solution:
    def resultingString(self, s: str) -> str:
        stack = []
        for ch in s:
            if stack:
                diff = abs(ord(stack[-1]) - ord(ch))
                if diff == 1 or diff == 25:
                    stack.pop()
                    continue
            stack.append(ch)
        return "".join(stack)
```

### C++ (C++20)
```cpp
/**
 * Problem: LeetCode 3561 - Resulting String After Adjacent Removals
 * Difficulty: Medium
 * Language: C++
 * Author: CodeByTushu
 */
#include <cmath>
#include <string>

using namespace std;

class Solution {
public:
    string resultingString(string s) {
        string res;
        res.reserve(s.size());

        for (char c : s) {
            if (!res.empty()) {
                int diff = abs(res.back() - c);
                if (diff == 1 || diff == 25) {
                    res.pop_back();
                    continue;
                }
            }
            res.push_back(c);
        }

        return res;
    }
};
```

### JavaScript (Node.js ES2022)
```javascript
/**
 * Problem: LeetCode 3561 - Resulting String After Adjacent Removals
 * Difficulty: Medium
 * Language: JavaScript
 * Author: CodeByTushu
 */
/**
 * @param {string} s
 * @return {string}
 */
var resultingString = function(s) {
    const stack = [];
    for (let i = 0; i < s.length; i++) {
        const ch = s[i];
        if (stack.length > 0) {
            const diff = Math.abs(stack[stack.length - 1].charCodeAt(0) - ch.charCodeAt(0));
            if (diff === 1 || diff === 25) {
                stack.pop();
                continue;
            }
        }
        stack.push(ch);
    }
    return stack.join("");
};
```

---

## 🌐 Connect & Follow CodeByTushu

- 📺 **YouTube Channel:** [@codebytushu](https://www.youtube.com/@codebytushu)
- 🌐 **Official Solutions Portal:** [https://codebytushu.com/Leetcode/](https://codebytushu.com/Leetcode/)
- 🐙 **GitHub Repository:** [CodeByTushu-LeetCode-Solutions](https://github.com/CodeByTushu/CodeByTushu-LeetCode-Solutions)
- 💼 **LinkedIn Profile:** [CodeByTushu LinkedIn](https://www.linkedin.com/company/codebytushu/)
- 📸 **Instagram:** [@codebytushu](https://instagram.com/codebytushu/)
