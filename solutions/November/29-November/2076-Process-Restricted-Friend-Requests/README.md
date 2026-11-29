# LeetCode 2076: Process Restricted Friend Requests

- **Publication Date:** 29 November 2026
- **Difficulty:** Hard
- **Problem Link:** [https://leetcode.com/problems/process-restricted-friend-requests/](https://leetcode.com/problems/process-restricted-friend-requests/)
- **YouTube Solution:** [Watch Full Walkthrough on YouTube](https://youtu.be/ils25pvg_jE)

---

## 💡 Problem Summary

You are given an integer `n` indicating the number of people in a network, labeled from `0` to `n - 1`.

You are also given a 0-indexed 2D integer array `restrictions`, where `restrictions[i] = [x_i, y_i]` means that person $x_i$ and person $y_i$ **cannot become friends**, either directly or indirectly through other mutual connections.

Initially, no one is friends with anyone else. You are given a sequential list of friend requests as a 0-indexed 2D integer array `requests`, where `requests[j] = [u_j, v_j]` represents a friend request between person $u_j$ and person $v_j$.

A friend request is **successful** if $u_j$ and $v_j$ can become friends without violating any restriction. Each friend request is processed in the given order, and upon a successful request, $u_j$ and $v_j$ become direct friends for all future friend requests.

Return a **boolean array** `result`, where `result[j]` is `true` if the $j^{\text{th}}$ friend request is successful, or `false` if it is not.

> **Note:** If $u_j$ and $v_j$ are already direct or indirect friends, the request is still considered successful.

---

### 🧪 Example Walkthrough

#### Example 1:
- **Input:** `n = 3, restrictions = [[0, 1]], requests = [[0, 2], [2, 1]]`
- **Output:** `[true, false]`
- **Explanation:**  
  1. **Request 0 (`[0, 2]`):** Person 0 and Person 2 can become friends. No restriction prevents this. Result: `true`. Direct friends: $\{0, 2\}$.
  2. **Request 1 (`[2, 1]`):** If Person 2 and Person 1 become friends, then Person 0 and Person 1 would be indirect friends via path $0 - 2 - 1$. However, restriction `[0, 1]` forbids them from being connected. Hence, this request is rejected. Result: `false`.

#### Example 2:
- **Input:** `n = 3, restrictions = [[0, 1]], requests = [[1, 2], [0, 2]]`
- **Output:** `[true, false]`
- **Explanation:**  
  1. **Request 0 (`[1, 2]`):** Person 1 and Person 2 become friends. Result: `true`.
  2. **Request 1 (`[0, 2]`):** Connecting Person 0 and Person 2 would indirectly connect Person 0 and Person 1 ($0 - 2 - 1$), violating `[0, 1]`. Result: `false`.

#### Example 3:
- **Input:** `n = 5, restrictions = [[0, 1], [1, 2], [2, 3]], requests = [[0, 4], [1, 2], [3, 1], [3, 4]]`
- **Output:** `[true, false, true, false]`
- **Explanation:**  
  1. **Request 0 (`[0, 4]`):** Valid. Merged $\{0, 4\}$. Result: `true`.
  2. **Request 1 (`[1, 2]`):** Directly restricted by `[1, 2]`. Result: `false`.
  3. **Request 2 (`[3, 1]`):** Valid. Merged $\{1, 3\}$. Result: `true`.
  4. **Request 3 (`[3, 4]`):** Merging $\{1, 3\}$ and $\{0, 4\}$ would connect 0 and 1 ($0 - 4 - 3 - 1$), violating `[0, 1]`. Result: `false`.

---

### 🔒 Constraints

- $2 \le n \le 1000$
- $0 \le \text{restrictions.length} \le 1000$
- $\text{restrictions}[i].\text{length} == 2$
- $0 \le x_i, y_i \le n - 1$
- $x_i \neq y_i$
- $1 \le \text{requests.length} \le 1000$
- $\text{requests}[j].\text{length} == 2$
- $0 \le u_j, v_j \le n - 1$
- $u_j \neq v_j$

---

## 🧠 Algorithmic Approach & Key Observations

### 1. Equivalence Relations & Connected Components (DSU)
Friendship is an **equivalence relation** (reflexive, symmetric, and transitive):
- If person $A$ is friends with $B$ and $B$ is friends with $C$, then $A$ and $C$ are in the same friend circle (connected component).
- Connected components with dynamic merging are textbook applications of the **Disjoint Set Union (DSU / Union-Find)** data structure.

### 2. Validating Candidate Merges
For each request between person $u$ and person $v$:
1. Query the component leaders: $pu = \text{find}(u)$ and $pv = \text{find}(v)$.
2. **Case A: $pu == pv$**
   - $u$ and $v$ already belong to the same component. No new edges or component mergers occur, so no restrictions could possibly be violated.
   - The request succeeds immediately (`true`).
3. **Case B: $pu \neq pv$**
   - Merging component $pu$ and component $pv$ into a single component would establish mutual friendship between **every person in component $pu$** and **every person in component $pv$**.
   - Therefore, the merge is valid if and only if **no restriction pair $(x, y)$ exists such that one person is in $pu$ and the other is in $pv$**.
   - We iterate over all restrictions $[x, y]$:
     - Find the leaders: $px = \text{find}(x)$, $py = \text{find}(y)$.
     - If $(px == pu \land py == pv) \lor (px == pv \land py == pu)$, the restriction is violated!
     - We can immediately abort validation via an **early break** and mark the request as `false`.
   - If all restrictions pass without conflict, we safely merge the two components (`parent[pu] = pv`) and mark the request as `true`.

### 3. Efficiency & Optimality
- With path compression, each `find` call takes nearly constant amortized time $\mathcal{O}(\alpha(N))$.
- For $M$ requests and $R$ restrictions, each request checks at most $R$ restrictions.
- Total worst-case operations: $M \times R \times \alpha(N) \approx 1000 \times 1000 \times 4 \approx 4 \times 10^6$ basic operations, which executes in only $\sim 88\text{ ms}$ on LeetCode.

---

## ⏱️ Complexity Analysis

| Metric | Complexity | Description |
| :--- | :---: | :--- |
| **Time Complexity** | $\mathcal{O}(M \times R \times \alpha(N))$ | Where $M$ is the number of requests ($\le 1000$), $R$ is the number of restrictions ($\le 1000$), and $\alpha$ is the Inverse Ackermann function ($\le 4$). In the worst case, $4 \times 10^6$ operations are performed. Forbidden requests break early, making practical runtime extremely fast ($\sim 88\text{ ms}$). |
| **Auxiliary Space** | $\mathcal{O}(N + M)$ | DSU `parent` array requires $\mathcal{O}(N)$ space ($\approx 4\text{ KB}$ for $N=1000$). The boolean result array requires $\mathcal{O}(M)$ space ($\approx 1\text{ KB}$). Iterative path compression requires $\mathcal{O}(1)$ recursion call stack space. |

---

## 💻 Multi-Language Source Code

### ☕ Java (JDK 17)
```java
/**
 * Problem: LeetCode 2076 - Process Restricted Friend Requests
 * Difficulty: Hard
 * Language: Java
 * Author: CodeByTushu
 */

class Solution {
    private int[] parent;

    private int find(int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]]; // path compression
            x = parent[x];
        }
        return x;
    }

    public boolean[] friendRequests(int n, int[][] restrictions, int[][] requests) {
        parent = new int[n];
        for (int i = 0; i < n; i++) parent[i] = i;

        boolean[] result = new boolean[requests.length];

        for (int i = 0; i < requests.length; i++) {
            int pu = find(requests[i][0]);
            int pv = find(requests[i][1]);

            // Pehle se same group mein hain toh request successful
            if (pu == pv) {
                result[i] = true;
                continue;
            }

            // Check karo ki pu aur pv ko jodne se koi restriction violate toh nahi hoti
            boolean ok = true;
            for (int[] r : restrictions) {
                int px = find(r[0]);
                int py = find(r[1]);
                if ((px == pu && py == pv) || (px == pv && py == pu)) {
                    ok = false;
                    break;
                }
            }

            if (ok) {
                parent[pu] = pv; // dono groups merge
                result[i] = true;
            }
        }

        return result;
    }
}
```

### 🐍 Python (Python 3)
```python
"""
Problem: LeetCode 2076 - Process Restricted Friend Requests
Difficulty: Hard
Language: Python 3
Author: CodeByTushu
"""

class Solution:
    def friendRequests(self, n: int, restrictions: list[list[int]], requests: list[list[int]]) -> list[bool]:
        parent = list(range(n))

        def find(x: int) -> int:
            while parent[x] != x:
                parent[x] = parent[parent[x]]  # path compression
                x = parent[x]
            return x

        result = []
        for u, v in requests:
            pu = find(u)
            pv = find(v)

            # Already in the same group -> request is already satisfied
            if pu == pv:
                result.append(True)
                continue

            # Verify if merging components pu and pv violates any restriction
            ok = True
            for x, y in restrictions:
                px = find(x)
                py = find(y)
                if (px == pu and py == pv) or (px == pv and py == pu):
                    ok = False
                    break

            if ok:
                parent[pu] = pv  # merge components
                result.append(True)
            else:
                result.append(False)

        return result
```

### ⚡ C++ (C++20)
```cpp
/**
 * Problem: LeetCode 2076 - Process Restricted Friend Requests
 * Difficulty: Hard
 * Language: C++
 * Author: CodeByTushu
 */

#include <vector>

using namespace std;

class Solution {
private:
    vector<int> parent;

    int find(int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]]; // path compression
            x = parent[x];
        }
        return x;
    }

public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        parent.resize(n);
        for (int i = 0; i < n; i++) parent[i] = i;

        int m = requests.size();
        vector<bool> result(m, false);

        for (int i = 0; i < m; i++) {
            int pu = find(requests[i][0]);
            int pv = find(requests[i][1]);

            // If already in the same component, request succeeds automatically
            if (pu == pv) {
                result[i] = true;
                continue;
            }

            // Check if merging pu and pv violates any existing restriction
            bool ok = true;
            for (const auto& r : restrictions) {
                int px = find(r[0]);
                int py = find(r[1]);
                if ((px == pu && py == pv) || (px == pv && py == pu)) {
                    ok = false;
                    break;
                }
            }

            if (ok) {
                parent[pu] = pv; // merge components
                result[i] = true;
            }
        }

        return result;
    }
};
```

### 🌐 JavaScript (Node.js ES2022)
```javascript
/**
 * Problem: LeetCode 2076 - Process Restricted Friend Requests
 * Difficulty: Hard
 * Language: JavaScript
 * Author: CodeByTushu
 */

/**
 * @param {number} n
 * @param {number[][]} restrictions
 * @param {number[][]} requests
 * @return {boolean[]}
 */
var friendRequests = function(n, restrictions, requests) {
    const parent = new Int32Array(n);
    for (let i = 0; i < n; i++) parent[i] = i;

    function find(x) {
        while (parent[x] !== x) {
            parent[x] = parent[parent[x]]; // path compression
            x = parent[x];
        }
        return x;
    }

    const m = requests.length;
    const result = new Array(m).fill(false);

    for (let i = 0; i < m; i++) {
        const pu = find(requests[i][0]);
        const pv = find(requests[i][1]);

        // If already in the same friend circle, request is valid
        if (pu === pv) {
            result[i] = true;
            continue;
        }

        // Verify that merging pu and pv does not violate any restriction
        let ok = true;
        for (let j = 0; j < restrictions.length; j++) {
            const px = find(restrictions[j][0]);
            const py = find(restrictions[j][1]);
            if ((px === pu && py === pv) || (px === pv && py === pu)) {
                ok = false;
                break;
            }
        }

        if (ok) {
            parent[pu] = pv; // merge groups
            result[i] = true;
        }
    }

    return result;
};
```

---

<p align="center">
  <a href="../../README.md"><strong>⬅️ Return to Main Repository</strong></a>
  &nbsp;&nbsp;•&nbsp;&nbsp;
  <a href="../README.md"><strong>📅 View November Solutions</strong></a>
  &nbsp;&nbsp;•&nbsp;&nbsp;
  <a href="https://codebytushu.com/Leetcode/"><strong>🌐 Official Live Platform</strong></a>
</p>
