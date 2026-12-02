# LeetCode 1202: Smallest String With Swaps

- **Publication Date:** 02 December 2026
- **Difficulty:** Medium
- **Problem Link:** [https://leetcode.com/problems/smallest-string-with-swaps/](https://leetcode.com/problems/smallest-string-with-swaps/)
- **YouTube Solution:** [Watch Full Walkthrough on YouTube](https://youtu.be/_54dMztReH0)

---

## 💡 Problem Summary

You are given a string `s`, and an array of pairs of indices in the string `pairs` where `pairs[i] = [a, b]` indicates 2 indices (0-indexed) of the string.

You can swap the characters at any pair of indices in the given `pairs` **any number of times**.

Return the **lexicographically smallest string** that `s` can be changed to after using the swaps.

---

### 🧪 Example Walkthrough

#### Example 1:
- **Input:** `s = "dcab", pairs = [[0,3],[1,2]]`
- **Output:** `"bacd"`
- **Explanation:**  
  - Swap `s[0]` and `s[3]`, `s = "bcad"`
  - Swap `s[1]` and `s[2]`, `s = "bacd"`

#### Example 2:
- **Input:** `s = "dcab", pairs = [[0,3],[1,2],[0,2]]`
- **Output:** `"abcd"`
- **Explanation:**  
  - Swap `s[0]` and `s[3]`, `s = "bcad"`
  - Swap `s[0]` and `s[2]`, `s = "acbd"`
  - Swap `s[1]` and `s[2]`, `s = "abcd"`

#### Example 3:
- **Input:** `s = "cba", pairs = [[0,1],[1,2]]`
- **Output:** `"abc"`
- **Explanation:**  
  - Swap `s[0]` and `s[1]`, `s = "bca"`
  - Swap `s[1]` and `s[2]`, `s = "bac"`
  - Swap `s[0]` and `s[1]`, `s = "abc"`

---

### 🔒 Constraints

- $1 \le \text{s.length} \le 10^5$
- $0 \le \text{pairs.length} \le 10^5$
- $0 \le \text{pairs}[i][0], \text{pairs}[i][1] < \text{s.length}$
- `s` only contains lowercase English letters.

---

## 🧠 Algorithmic Approach & Key Observations

### 1. Transitivity & Connected Components (Union-Find)
- Swapping characters along pairs $(a, b)$ and $(b, c)$ means index $a$, $b$, and $c$ belong to the same connected component, and we can rearrange the characters within that component into **any permutation** (just like bubble sort on a connected graph).
- Therefore, to make `s` lexicographically smallest, the characters belonging to each connected component must be placed in **ascending alphabetical order** across the indices of that component.
- We use **Disjoint Set Union (DSU / Union-Find)** with iterative path halving (`parent[x] = parent[parent[x]]`) to group swappable indices in $\mathcal{O}((n + m)\alpha(n))$ time.

### 2. Counting Sort via Lazy Frequency Buckets
- Since `s` contains only lowercase English letters (`'a'` to `'z'`), we do not need an $\mathcal{O}(n \log n)$ comparison sort or priority queue per component.
- For each connected component `root`, we allocate a 26-slot frequency array lazily (`freq[root] = new int[26]`) and count how many times each letter appears in that component.

### 3. Monotonic Pointer String Reconstruction
- We maintain a monotonic pointer `ptr[root]` initialized to `0` (`'a'`) for each component root.
- Iterating `i` from `0` to `n - 1`:
  - Find `root = find(i)`.
  - Advance `c = ptr[root]` while `freq[root][c] == 0`.
  - Assign `(char)('a' + c)` to `res[i]`, decrement `freq[root][c]`, and save `ptr[root] = c`.
- Because `ptr[root]` only moves forward from `0` to `25` once per component across the entire loop, reconstruction takes linear time!

---

## ⏱️ Complexity Analysis

| Metric | Complexity | Description |
| :--- | :---: | :--- |
| **Time Complexity** | $\mathcal{O}((n + m) \alpha(n) + 26n)$ | Union-Find merging and lookups take $\mathcal{O}((n + m)\alpha(n))$, where $\alpha(n) \le 4$ for $n \le 10^5$. Each component's monotonic frequency pointer `ptr[root]` advances at most $26$ steps total, avoiding $\mathcal{O}(n \log n)$ sorting (`15 ms` runtime, Beats `99.60%` Java). |
| **Space Complexity** | $\mathcal{O}(n + 26K)$ | Flat primitive buffers `parent[n]`, `ptr[n]`, and `res[n]` take $\mathcal{O}(n)$ space with $\mathcal{O}(1)$ stack space (iterative `find`). Lazy `int[26]` frequency arrays are allocated only for unique component roots $K \le n$. |

---

## 💻 Multi-Language Source Code

### Java (JDK 17)
```java
/**
 * Problem: LeetCode 1202 - Smallest String With Swaps
 * Difficulty: Medium
 * Language: Java
 * Author: CodeByTushu
 */
import java.util.List;

class Solution {
    private int[] parent;

    private int find(int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]]; // path compression
            x = parent[x];
        }
        return x;
    }

    public String smallestStringWithSwaps(String s, List<List<Integer>> pairs) {
        int n = s.length();
        parent = new int[n];
        for (int i = 0; i < n; i++) parent[i] = i;

        // Jin indices ko swap kar sakte hain, unhe ek group mein jodo
        for (List<Integer> p : pairs) {
            int a = find(p.get(0));
            int b = find(p.get(1));
            if (a != b) parent[a] = b;
        }

        // Har group (root) ke liye uske characters ka frequency count
        int[][] freq = new int[n][];
        for (int i = 0; i < n; i++) {
            int root = find(i);
            if (freq[root] == null) freq[root] = new int[26];
            freq[root][s.charAt(i) - 'a']++;
        }

        // Har index pe, uske group ka sabse chhota bacha hua character rakho
        int[] ptr = new int[n]; // har root ke liye current smallest char pointer
        char[] res = new char[n];
        for (int i = 0; i < n; i++) {
            int root = find(i);
            int c = ptr[root];
            while (freq[root][c] == 0) c++;
            res[i] = (char) ('a' + c);
            freq[root][c]--;
            ptr[root] = c;
        }

        return new String(res);
    }
}
```

### Python (Python 3)
```python
"""
Problem: LeetCode 1202 - Smallest String With Swaps
Difficulty: Medium
Language: Python 3
Author: CodeByTushu
"""
class Solution:
    def smallestStringWithSwaps(self, s: str, pairs: list[list[int]]) -> str:
        n = len(s)
        parent = list(range(n))

        def find(x: int) -> int:
            while parent[x] != x:
                parent[x] = parent[parent[x]]
                x = parent[x]
            return x

        for u, v in pairs:
            ru, rv = find(u), find(v)
            if ru != rv:
                parent[ru] = rv

        freq = {}
        for i, ch in enumerate(s):
            root = find(i)
            if root not in freq:
                freq[root] = [0] * 26
            freq[root][ord(ch) - 97] += 1

        ptr = {}
        res = []
        for i in range(n):
            root = find(i)
            c = ptr.get(root, 0)
            counts = freq[root]
            while counts[c] == 0:
                c += 1
            res.append(chr(97 + c))
            counts[c] -= 1
            ptr[root] = c

        return "".join(res)
```

### C++ (C++20)
```cpp
/**
 * Problem: LeetCode 1202 - Smallest String With Swaps
 * Difficulty: Medium
 * Language: C++
 * Author: CodeByTushu
 */
#include <string>
#include <vector>

using namespace std;

class Solution {
private:
    vector<int> parent;

    int find(int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    }

public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = static_cast<int>(s.size());
        parent.resize(n);
        for (int i = 0; i < n; i++) parent[i] = i;

        for (const auto& p : pairs) {
            int a = find(p[0]);
            int b = find(p[1]);
            if (a != b) parent[a] = b;
        }

        vector<vector<int>> freq(n);
        for (int i = 0; i < n; i++) {
            int root = find(i);
            if (freq[root].empty()) freq[root].assign(26, 0);
            freq[root][s[i] - 'a']++;
        }

        vector<int> ptr(n, 0);
        string res(n, ' ');
        for (int i = 0; i < n; i++) {
            int root = find(i);
            int c = ptr[root];
            while (freq[root][c] == 0) c++;
            res[i] = static_cast<char>('a' + c);
            freq[root][c]--;
            ptr[root] = c;
        }

        return res;
    }
};
```

### JavaScript (Node.js ES2022)
```javascript
/**
 * Problem: LeetCode 1202 - Smallest String With Swaps
 * Difficulty: Medium
 * Language: JavaScript
 * Author: CodeByTushu
 */
/**
 * @param {string} s
 * @param {number[][]} pairs
 * @return {string}
 */
var smallestStringWithSwaps = function(s, pairs) {
    const n = s.length;
    const parent = new Int32Array(n);
    for (let i = 0; i < n; i++) parent[i] = i;

    const find = (x) => {
        while (parent[x] !== x) {
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    };

    for (let i = 0; i < pairs.length; i++) {
        const a = find(pairs[i][0]);
        const b = find(pairs[i][1]);
        if (a !== b) parent[a] = b;
    }

    const freq = new Array(n);
    for (let i = 0; i < n; i++) {
        const root = find(i);
        if (!freq[root]) freq[root] = new Int32Array(26);
        freq[root][s.charCodeAt(i) - 97]++;
    }

    const ptr = new Int32Array(n);
    const res = new Array(n);
    for (let i = 0; i < n; i++) {
        const root = find(i);
        let c = ptr[root];
        while (freq[root][c] === 0) c++;
        res[i] = String.fromCharCode(97 + c);
        freq[root][c]--;
        ptr[root] = c;
    }

    return res.join("");
};
```

---

## 🌐 Connect & Follow CodeByTushu

- 📺 **YouTube Channel:** [@codebytushu](https://www.youtube.com/@codebytushu)
- 🌐 **Official Solutions Portal:** [https://codebytushu.com/Leetcode/](https://codebytushu.com/Leetcode/)
- 🐙 **GitHub Repository:** [CodeByTushu-LeetCode-Solutions](https://github.com/CodeByTushu/CodeByTushu-LeetCode-Solutions)
- 💼 **LinkedIn Profile:** [CodeByTushu LinkedIn](https://www.linkedin.com/company/codebytushu/)
- 📸 **Instagram:** [@codebytushu](https://instagram.com/codebytushu/)
