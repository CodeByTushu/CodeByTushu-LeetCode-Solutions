# LeetCode 2097: Valid Arrangement of Pairs

- **Publication Date:** 06 December 2026
- **Difficulty:** Hard
- **Problem Link:** [https://leetcode.com/problems/valid-arrangement-of-pairs/](https://leetcode.com/problems/valid-arrangement-of-pairs/)
- **YouTube Solution:** [Watch Full Walkthrough on YouTube](https://youtu.be/xNI6WsUjA2k)

---

## 💡 Problem Summary

You are given a 0-indexed 2D integer array `pairs` where `pairs[i] = [start_i, end_i]`. An arrangement of `pairs` is **valid** if for every index `i` where $1 \le i < \text{pairs.length}$, we have $\text{end}_{i-1} == \text{start}_i$.

Return **any** valid arrangement of `pairs`.

> **Note:** The inputs will be generated such that there exists a valid arrangement of `pairs`.

---

### 🧪 Example Walkthrough

#### Example 1:
- **Input:** `pairs = [[5,1],[4,5],[11,9],[9,4]]`
- **Output:** `[[11,9],[9,4],[4,5],[5,1]]`
- **Explanation:**  
  - $\text{end}_0 = 9 == 9 = \text{start}_1$
  - $\text{end}_1 = 4 == 4 = \text{start}_2$
  - $\text{end}_2 = 5 == 5 = \text{start}_3$

#### Example 2:
- **Input:** `pairs = [[1,3],[3,2],[2,1]]`
- **Output:** `[[1,3],[3,2],[2,1]]`
- **Explanation:**  
  Every node has equal in-degree and out-degree (`1`), forming an Eulerian circuit. Any starting vertex yields a valid arrangement.

#### Example 3:
- **Input:** `pairs = [[1,2],[1,3],[2,1]]`
- **Output:** `[[1,2],[2,1],[1,3]]`
- **Explanation:**  
  Node `1` has `outDeg - inDeg = 2 - 1 = 1`, so it must be the starting vertex of the Eulerian path.

---

### 🔒 Constraints

- $1 \le \text{pairs.length} \le 10^5$
- $\text{pairs}[i].\text{length} == 2$
- $0 \le \text{start}_i, \text{end}_i \le 10^9$
- $\text{start}_i \neq \text{end}_i$
- No two pairs are exactly the same.
- There **exists** a valid arrangement of `pairs`.

---

## 🧠 Algorithmic Approach & Key Observations

### 1. Reduction to Directed Eulerian Path
- Treat every distinct endpoint number as a **vertex** and every pair `[u, v]` as a **directed edge** $u \to v$.
- A valid arrangement chains all $E$ pairs sequentially such that consecutive endpoints match—which is literally an **Eulerian Path** (or **Eulerian Circuit**) visiting every directed edge exactly once!
- Because endpoint values can be as large as $10^9$, we represent the sparse graph and degree tables (`inDeg`, `outDeg`) using Hash Maps.

### 2. Identifying the Start Vertex
- In a directed graph guaranteed to contain an Eulerian path:
  - **Eulerian Path (non-circuit):** Exactly one vertex satisfies $\text{outDeg}[u] - \text{inDeg}[u] == 1$; that vertex **must** be our starting point.
  - **Eulerian Circuit:** Every vertex has $\text{outDeg}[u] == \text{inDeg}[u]$; any vertex with outgoing edges (e.g., `pairs[0][0]`) can serve as the start.

### 3. Iterative Hierholzer's Algorithm
- Standard recursive DFS could trigger a stack overflow on chains of length $10^5$. Instead, we implement **Hierholzer's Algorithm iteratively** with an explicit `ArrayDeque` stack:
  - Peek the top vertex `u`.
  - If `u` still has unexplored outgoing edges, consume (`poll`) one edge `v` and push `v` onto the stack.
  - Otherwise (when `u` is stuck with zero remaining outgoing edges), pop `u` and append it to `path`.
- Since nodes are added in post-order (from end back to start), reversing `path` produces the exact forward vertex sequence `[v_0, v_1, ..., v_E]`, from which we emit `[path[i], path[i + 1]]` for all $0 \le i < E$.

---

## ⏱️ Complexity Analysis

| Metric | Complexity | Description |
| :--- | :---: | :--- |
| **Time Complexity** | $\mathcal{O}(V + E)$ | Graph construction processes $E$ edges in $\mathcal{O}(E)$ expected time. Hierholzer's loop removes every edge once in $\mathcal{O}(1)$ and pops every vertex once, followed by $\mathcal{O}(E)$ reversal and output assembly (`125 ms`, Beats `98.03%` Java). |
| **Space Complexity** | $\mathcal{O}(V + E)$ | Sparse HashMap adjacency lists, degree counters, explicit stack, and path list store at most $V \le E + 1$ vertices and $E$ edges with $\mathcal{O}(1)$ call stack depth (`248.75 MB`, Beats `69.08%` Java). |

---

## 💻 Multi-Language Source Code

### Java (JDK 17)
```java
/**
 * Problem: LeetCode 2097 - Valid Arrangement of Pairs
 * Difficulty: Hard
 * Language: Java
 * Author: CodeByTushu
 */
import java.util.*;

class Solution {
    public int[][] validArrangement(int[][] pairs) {
        // Graph: node -> edges (adjacency list), values 10^9 tak ja sakti hain isliye HashMap
        Map<Integer, Deque<Integer>> graph = new HashMap<>();
        Map<Integer, Integer> outDeg = new HashMap<>();
        Map<Integer, Integer> inDeg = new HashMap<>();

        for (int[] p : pairs) {
            graph.computeIfAbsent(p[0], k -> new ArrayDeque<>()).add(p[1]);
            outDeg.merge(p[0], 1, Integer::sum);
            inDeg.merge(p[1], 1, Integer::sum);
        }

        // Start node: jiska out - in == 1. Agar aisa koi nahi, toh Euler circuit hai, koi bhi node chalega.
        int start = pairs[0][0];
        for (int node : outDeg.keySet()) {
            if (outDeg.get(node) - inDeg.getOrDefault(node, 0) == 1) {
                start = node;
                break;
            }
        }

        // Hierholzer's algorithm (iterative, recursion se stack overflow na ho)
        List<Integer> path = new ArrayList<>();
        Deque<Integer> stack = new ArrayDeque<>();
        stack.push(start);

        while (!stack.isEmpty()) {
            int u = stack.peek();
            Deque<Integer> edges = graph.get(u);

            if (edges != null && !edges.isEmpty()) {
                stack.push(edges.poll());
            } else {
                path.add(stack.pop());
            }
        }

        // path ulta bana hai (end se start), isliye reverse karo
        Collections.reverse(path);

        int[][] res = new int[pairs.length][2];
        for (int i = 0; i < pairs.length; i++) {
            res[i][0] = path.get(i);
            res[i][1] = path.get(i + 1);
        }
        return res;
    }
}
```

### Python (Python 3)
```python
"""
Problem: LeetCode 2097 - Valid Arrangement of Pairs
Difficulty: Hard
Language: Python 3
Author: CodeByTushu
"""
from collections import defaultdict


class Solution:
    def validArrangement(self, pairs: list[list[int]]) -> list[list[int]]:
        graph = defaultdict(list)
        out_deg = defaultdict(int)
        in_deg = defaultdict(int)

        for u, v in pairs:
            graph[u].append(v)
            out_deg[u] += 1
            in_deg[v] += 1

        start = pairs[0][0]
        for node, od in out_deg.items():
            if od - in_deg[node] == 1:
                start = node
                break

        path = []
        stack = [start]
        while stack:
            u = stack[-1]
            if graph[u]:
                stack.append(graph[u].pop())
            else:
                path.append(stack.pop())

        path.reverse()
        return [[path[i], path[i + 1]] for i in range(len(pairs))]
```

### C++ (C++20)
```cpp
/**
 * Problem: LeetCode 2097 - Valid Arrangement of Pairs
 * Difficulty: Hard
 * Language: C++
 * Author: CodeByTushu
 */
#include <algorithm>
#include <unordered_map>
#include <vector>

using namespace std;

class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>> graph;
        unordered_map<int, int> outDeg, inDeg;
        graph.reserve(pairs.size());

        for (const auto& p : pairs) {
            graph[p[0]].push_back(p[1]);
            outDeg[p[0]]++;
            inDeg[p[1]]++;
        }

        int start = pairs[0][0];
        for (const auto& kv : outDeg) {
            if (kv.second - inDeg[kv.first] == 1) {
                start = kv.first;
                break;
            }
        }

        vector<int> path;
        path.reserve(pairs.size() + 1);
        vector<int> st;
        st.push_back(start);

        while (!st.empty()) {
            int u = st.back();
            auto it = graph.find(u);
            if (it != graph.end() && !it->second.empty()) {
                int v = it->second.back();
                it->second.pop_back();
                st.push_back(v);
            } else {
                path.push_back(u);
                st.pop_back();
            }
        }

        reverse(path.begin(), path.end());
        vector<vector<int>> res(pairs.size(), vector<int>(2));
        for (size_t i = 0; i < pairs.size(); i++) {
            res[i][0] = path[i];
            res[i][1] = path[i + 1];
        }
        return res;
    }
};
```

### JavaScript (Node.js ES2022)
```javascript
/**
 * Problem: LeetCode 2097 - Valid Arrangement of Pairs
 * Difficulty: Hard
 * Language: JavaScript
 * Author: CodeByTushu
 */
/**
 * @param {number[][]} pairs
 * @return {number[][]}
 */
var validArrangement = function(pairs) {
    const graph = new Map();
    const outDeg = new Map();
    const inDeg = new Map();

    for (const [u, v] of pairs) {
        if (!graph.has(u)) graph.set(u, []);
        graph.get(u).push(v);
        outDeg.set(u, (outDeg.get(u) || 0) + 1);
        inDeg.set(v, (inDeg.get(v) || 0) + 1);
    }

    let start = pairs[0][0];
    for (const [node, od] of outDeg.entries()) {
        if (od - (inDeg.get(node) || 0) === 1) {
            start = node;
            break;
        }
    }

    const path = [];
    const stack = [start];
    while (stack.length > 0) {
        const u = stack[stack.length - 1];
        const edges = graph.get(u);
        if (edges && edges.length > 0) {
            stack.push(edges.pop());
        } else {
            path.push(stack.pop());
        }
    }

    path.reverse();
    const res = new Array(pairs.length);
    for (let i = 0; i < pairs.length; i++) {
        res[i] = [path[i], path[i + 1]];
    }
    return res;
};
```

---

## 🌐 Connect & Follow CodeByTushu

- 📺 **YouTube Channel:** [@codebytushu](https://www.youtube.com/@codebytushu)
- 🌐 **Official Solutions Portal:** [https://codebytushu.com/Leetcode/](https://codebytushu.com/Leetcode/)
- 🐙 **GitHub Repository:** [CodeByTushu-LeetCode-Solutions](https://github.com/CodeByTushu/CodeByTushu-LeetCode-Solutions)
- 💼 **LinkedIn Profile:** [CodeByTushu LinkedIn](https://www.linkedin.com/company/codebytushu/)
- 📸 **Instagram:** [@codebytushu](https://instagram.com/codebytushu/)
