# LeetCode 2086: Minimum Number of Food Buckets to Feed the Hamsters

- **Publication Date:** 07 December 2026
- **Difficulty:** Medium
- **Problem Link:** [https://leetcode.com/problems/minimum-number-of-food-buckets-to-feed-the-hamsters/](https://leetcode.com/problems/minimum-number-of-food-buckets-to-feed-the-hamsters/)
- **YouTube Solution:** [Watch Full Walkthrough on YouTube](https://youtu.be/HjFwuXWTUio)

---

## 💡 Problem Summary

You are given a 0-indexed string `hamsters` where `hamsters[i]` is either:
- `'H'` indicating that there is a hamster at index `i`, or
- `'.'` indicating that index `i` is empty.

You will add some number of food buckets at the empty indices in order to feed the hamsters. A hamster can be fed if there is **at least one** food bucket to its left or to its right (at index `i - 1` or `i + 1`).

Return the **minimum number of food buckets** you should place at empty indices to feed all the hamsters, or `-1` if it is **impossible** to feed every hamster.

---

### 🧪 Example Walkthrough

#### Example 1:
- **Input:** `hamsters = "H..H"`
- **Output:** `2`
- **Explanation:**  
  Place buckets at indices `1` and `2` (`"HBBH"`). Each hamster has at least one adjacent food bucket.

#### Example 2:
- **Input:** `hamsters = ".H.H."`
- **Output:** `1`
- **Explanation:**  
  Place a single bucket at index `2` (`".HBH."`). That single shared bucket feeds both the hamster at index `1` and the hamster at index `3`.

#### Example 3:
- **Input:** `hamsters = ".HHH."`
- **Output:** `-1`
- **Explanation:**  
  The middle hamster at index `2` has hamsters on both sides (`i - 1` and `i + 1`) and no adjacent empty spot `'.'` to place a bucket, making it impossible to feed all hamsters.

---

### 🔒 Constraints

- $1 \le \text{hamsters.length} \le 10^5$
- `hamsters[i]` is either `'H'` or `'.'`.

---

## 🧠 Algorithmic Approach & Key Observations

### 1. Left-to-Right Greedy Preference (Right Over Left)
- Scanning left to right from index `0` to `n - 1`:
  - If `s[i] != 'H'`, skip it.
  - If `i > 0 && s[i - 1] == 'B'`, this hamster is **already fed** by a previously placed bucket—skip it immediately!
- Otherwise, this unfed hamster **needs** a bucket at either `i + 1` (right) or `i - 1` (left):
  - **Prefer placing on the right (`i + 1`)** whenever `i + 1 < n && s[i + 1] == '.'`. Why? Because placing a bucket at `i + 1` can potentially **share** with a future hamster at `i + 2`, whereas placing at `i - 1` only benefits already-processed indices $\le i$.
  - If `i + 1` is unavailable, fall back to placing at `i - 1` when `i > 0 && s[i - 1] == '.'`.
  - If neither adjacent slot is `'.'`, feeding this hamster is **impossible**—return `-1` immediately.

### 2. Why Greedy is Provably Optimal
- Because we iterate strictly left to right, every hamster strictly to the left of `i` is already satisfied.
- Choosing `i + 1` strictly dominates `i - 1` whenever available because index `i + 1` covers `{i, i + 2}`, strictly containing the future utility over `{i - 2, i}` (which has zero future utility).

---

## ⏱️ Complexity Analysis

| Metric | Complexity | Description |
| :--- | :---: | :--- |
| **Time Complexity** | $\mathcal{O}(n)$ | Single left-to-right scan from `0` to `n - 1` with $\mathcal{O}(1)$ neighbor checks and in-place `'B'` marking (`5 ms`, Beats `86.96%` Java). |
| **Space Complexity** | $\mathcal{O}(n)$ | Mutable `char[]` / list copy in Java/Python/JS takes $\mathcal{O}(n)$ auxiliary space with $\mathcal{O}(1)$ call stack depth (`46.24 MB`, Beats `60.87%` Java). C++ modifies its local `string` parameter in $\mathcal{O}(1)$ extra space. |

---

## 💻 Multi-Language Source Code

### Java (JDK 17)
```java
/**
 * Problem: LeetCode 2086 - Minimum Number of Food Buckets to Feed the Hamsters
 * Difficulty: Medium
 * Language: Java
 * Author: CodeByTushu
 */
class Solution {
    public int minimumBuckets(String hamsters) {
        char[] s = hamsters.toCharArray();
        int n = s.length;
        int count = 0;

        for (int i = 0; i < n; i++) {
            if (s[i] != 'H') continue;

            // Pehle se left mein bucket hai toh yeh hamster fed hai
            if (i > 0 && s[i - 1] == 'B') continue;

            // Pehle right mein bucket rakhne ki koshish
            if (i + 1 < n && s[i + 1] == '.') {
                s[i + 1] = 'B';
                count++;
            }
            // Warna left mein
            else if (i > 0 && s[i - 1] == '.') {
                s[i - 1] = 'B';
                count++;
            }
            // Dono taraf jagah nahi, feed karna impossible
            else {
                return -1;
            }
        }

        return count;
    }
}
```

### Python (Python 3)
```python
"""
Problem: LeetCode 2086 - Minimum Number of Food Buckets to Feed the Hamsters
Difficulty: Medium
Language: Python 3
Author: CodeByTushu
"""
class Solution:
    def minimumBuckets(self, hamsters: str) -> int:
        s = list(hamsters)
        n = len(s)
        count = 0

        for i in range(n):
            if s[i] != "H":
                continue
            if i > 0 and s[i - 1] == "B":
                continue
            if i + 1 < n and s[i + 1] == ".":
                s[i + 1] = "B"
                count += 1
            elif i > 0 and s[i - 1] == ".":
                s[i - 1] = "B"
                count += 1
            else:
                return -1

        return count
```

### C++ (C++20)
```cpp
/**
 * Problem: LeetCode 2086 - Minimum Number of Food Buckets to Feed the Hamsters
 * Difficulty: Medium
 * Language: C++
 * Author: CodeByTushu
 */
#include <string>

using namespace std;

class Solution {
public:
    int minimumBuckets(string hamsters) {
        int n = static_cast<int>(hamsters.size());
        int count = 0;

        for (int i = 0; i < n; i++) {
            if (hamsters[i] != 'H') continue;
            if (i > 0 && hamsters[i - 1] == 'B') continue;

            if (i + 1 < n && hamsters[i + 1] == '.') {
                hamsters[i + 1] = 'B';
                count++;
            } else if (i > 0 && hamsters[i - 1] == '.') {
                hamsters[i - 1] = 'B';
                count++;
            } else {
                return -1;
            }
        }

        return count;
    }
};
```

### JavaScript (Node.js ES2022)
```javascript
/**
 * Problem: LeetCode 2086 - Minimum Number of Food Buckets to Feed the Hamsters
 * Difficulty: Medium
 * Language: JavaScript
 * Author: CodeByTushu
 */
/**
 * @param {string} hamsters
 * @return {number}
 */
var minimumBuckets = function(hamsters) {
    const s = hamsters.split("");
    const n = s.length;
    let count = 0;

    for (let i = 0; i < n; i++) {
        if (s[i] !== "H") continue;
        if (i > 0 && s[i - 1] === "B") continue;

        if (i + 1 < n && s[i + 1] === ".") {
            s[i + 1] = "B";
            count++;
        } else if (i > 0 && s[i - 1] === ".") {
            s[i - 1] = "B";
            count++;
        } else {
            return -1;
        }
    }

    return count;
};
```

---

## 🌐 Connect & Follow CodeByTushu

- 📺 **YouTube Channel:** [@codebytushu](https://www.youtube.com/@codebytushu)
- 🌐 **Official Solutions Portal:** [https://codebytushu.com/Leetcode/](https://codebytushu.com/Leetcode/)
- 🐙 **GitHub Repository:** [CodeByTushu-LeetCode-Solutions](https://github.com/CodeByTushu/CodeByTushu-LeetCode-Solutions)
- 💼 **LinkedIn Profile:** [CodeByTushu LinkedIn](https://www.linkedin.com/company/codebytushu/)
- 📸 **Instagram:** [@codebytushu](https://instagram.com/codebytushu/)
