# LeetCode 1203: Sort Items by Groups Respecting Dependencies

- **Publication Date:** 03 December 2026
- **Difficulty:** Hard
- **Problem Link:** [https://leetcode.com/problems/sort-items-by-groups-respecting-dependencies/](https://leetcode.com/problems/sort-items-by-groups-respecting-dependencies/)
- **YouTube Solution:** [Watch Full Walkthrough on YouTube](https://youtu.be/Exmnu1G0XcU)

---

## 💡 Problem Summary

There are `n` items each belonging to zero or one of `m` groups where `group[i]` is the group that the $i^{\text{th}}$ item belongs to and it's equal to `-1` if the $i^{\text{th}}$ item belongs to no group. The items and the groups are zero indexed. A group can have no item belonging to it.

Return a sorted list of the items such that:
- The items that belong to the same group are **next to each other** in the sorted list.
- There are some relations between these items where `beforeItems[i]` is a list containing all the items that should come before the $i^{\text{th}}$ item in the sorted array (to the left of the $i^{\text{th}}$ item).

Return any solution if there is more than one solution and return an **empty list** if there is no solution.

---

### 🧪 Example Walkthrough

#### Example 1:
- **Input:** `n = 8, m = 2, group = [-1,-1,1,0,0,1,0,-1], beforeItems = [[],[6],[5],[6],[3,6],[],[],[]]`
- **Output:** `[6,3,4,1,5,2,0,7]` (any valid topological ordering grouping items together)
- **Explanation:**  
  - Group 0 contains `{3, 4, 6}` and satisfies `6 -> 3 -> 4`.
  - Group 1 contains `{2, 5}` and satisfies `5 -> 2`.
  - Ungrouped items `{0, 1, 7}` receive unique singleton groups `{2, 3, 4}`, with `6 -> 1` forcing Group 0 before item 1's group.

#### Example 2:
- **Input:** `n = 8, m = 2, group = [-1,-1,1,0,0,1,0,-1], beforeItems = [[],[6],[5],[6],[3],[],[4],[]]`
- **Output:** `[]`
- **Explanation:** Item `4` must come before `6`, and `6` before `3`, and `3` before `4`. This creates a cycle $4 \to 6 \to 3 \to 4$, so no valid topological ordering exists.

---

### 🔒 Constraints

- $1 \le m \le n \le 3 \times 10^4$
- `group.length == beforeItems.length == n`
- $-1 \le \text{group}[i] \le m - 1$
- $0 \le \text{beforeItems}[i].\text{length} \le n - 1$
- $0 \le \text{beforeItems}[i][j] \le n - 1$
- $i \neq \text{beforeItems}[i][j]$
- `beforeItems[i]` does not contain duplicate elements.

---

## 🧠 Algorithmic Approach & Key Observations

### 1. Assigning Singleton Groups to Ungrouped Items (`group[i] == -1`)
- Items with `group[i] == -1` do not need to stay together with one another—they can sit anywhere relative to other ungrouped items as long as dependencies hold.
- Assigning each `-1` item a **distinct unique group ID** starting from `m` (`groupId++`) unifies all items cleanly so every item belongs to exactly one group (`groupId <= n + m <= 2n`).

### 2. Dual-Level Dependency Graphs
We decouple the problem into two independent **Directed Acyclic Graph (DAG)** topological sorting subproblems:
1. **Item Graph (`itemGraph`):** Directed edges `prev -> i` for every `prev` in `beforeItems[i]`, capturing exact intra-group and inter-group item ordering constraints.
2. **Group Graph (`groupGraph`):** Whenever `prev` and `i` belong to **different groups** (`group[prev] != group[i]`), we add a directed edge `group[prev] -> group[i]`.

### 3. Kahn's BFS Topological Sort & Bucketing
- Run **Kahn's Algorithm (BFS Topological Sort)** independently on both graphs:
  - If either `itemOrder` or `groupOrder` fails to visit all nodes (cycle detected), return `[]` immediately.
- Bucket the sorted `itemOrder` into `byGroup[group[item]]`. Because `itemOrder` already respects all dependencies, each bucket automatically preserves valid **intra-group** ordering!
- Finally, emit each group's bucket sequentially according to `groupOrder`, guaranteeing all group items stay contiguous while respecting all inter-group dependencies.

---

## ⏱️ Complexity Analysis

| Metric | Complexity | Description |
| :--- | :---: | :--- |
| **Time Complexity** | $\mathcal{O}(n + m + E)$ | Relabeling takes $\mathcal{O}(n)$, building both graphs takes $\mathcal{O}(n + m + E)$ where $E = \sum \text{beforeItems}[i].\text{length}$, dual Kahn's BFS takes $\mathcal{O}(n + m + E)$, and bucketing/merging takes $\mathcal{O}(n + m)$ (`28 ms`, Beats `86.45%` Java). |
| **Space Complexity** | $\mathcal{O}(n + m + E)$ | Adjacency lists, indegree arrays, BFS queues, and `byGroup` buckets require linear space relative to vertices and edges, using zero recursion stack frames (`66.16 MB`, Beats `96.99%` Java). |

---

## 💻 Multi-Language Source Code

### Java (JDK 17)
```java
/**
 * Problem: LeetCode 1203 - Sort Items by Groups Respecting Dependencies
 * Difficulty: Hard
 * Language: Java
 * Author: CodeByTushu
 */
import java.util.*;

class Solution {
    public int[] sortItems(int n, int m, int[] group, List<List<Integer>> beforeItems) {
        // Jin items ka koi group nahi hai, unhe alag-alag naya group de do
        int groupId = m;
        for (int i = 0; i < n; i++) {
            if (group[i] == -1) group[i] = groupId++;
        }

        // Dono level ke graph: item graph aur group graph
        List<Integer>[] itemGraph = new List[n];
        List<Integer>[] groupGraph = new List[groupId];
        for (int i = 0; i < n; i++) itemGraph[i] = new ArrayList<>();
        for (int i = 0; i < groupId; i++) groupGraph[i] = new ArrayList<>();

        int[] itemIndeg = new int[n];
        int[] groupIndeg = new int[groupId];

        for (int i = 0; i < n; i++) {
            for (int prev : beforeItems.get(i)) {
                // prev -> i (prev pehle aana chahiye)
                itemGraph[prev].add(i);
                itemIndeg[i]++;

                // Agar alag groups hain toh group-level dependency bhi banti hai
                if (group[prev] != group[i]) {
                    groupGraph[group[prev]].add(group[i]);
                    groupIndeg[group[i]]++;
                }
            }
        }

        List<Integer> itemOrder = topoSort(itemGraph, itemIndeg, n);
        List<Integer> groupOrder = topoSort(groupGraph, groupIndeg, groupId);

        // Cycle hai toh koi solution nahi
        if (itemOrder.isEmpty() || groupOrder.isEmpty()) return new int[0];

        // Items ko unke group ke hisaab se bucket karo (itemOrder ka relative order bana rahega)
        List<Integer>[] byGroup = new List[groupId];
        for (int i = 0; i < groupId; i++) byGroup[i] = new ArrayList<>();
        for (int item : itemOrder) byGroup[group[item]].add(item);

        // Group order ke hisaab se items ko jodo
        int[] res = new int[n];
        int idx = 0;
        for (int g : groupOrder) {
            for (int item : byGroup[g]) res[idx++] = item;
        }
        return res;
    }

    // Kahn's algorithm. Cycle ho toh empty list return karta hai.
    private List<Integer> topoSort(List<Integer>[] graph, int[] indeg, int size) {
        Queue<Integer> q = new ArrayDeque<>();
        for (int i = 0; i < size; i++) {
            if (indeg[i] == 0) q.offer(i);
        }

        List<Integer> order = new ArrayList<>();
        while (!q.isEmpty()) {
            int u = q.poll();
            order.add(u);
            for (int v : graph[u]) {
                if (--indeg[v] == 0) q.offer(v);
            }
        }

        return order.size() == size ? order : new ArrayList<>();
    }
}
```

### Python (Python 3)
```python
"""
Problem: LeetCode 1203 - Sort Items by Groups Respecting Dependencies
Difficulty: Hard
Language: Python 3
Author: CodeByTushu
"""
from collections import deque


class Solution:
    def sortItems(
        self, n: int, m: int, group: list[int], beforeItems: list[list[int]]
    ) -> list[int]:
        group_id = m
        grp = list(group)
        for i in range(n):
            if grp[i] == -1:
                grp[i] = group_id
                group_id += 1

        item_graph = [[] for _ in range(n)]
        group_graph = [[] for _ in range(group_id)]
        item_indeg = [0] * n
        group_indeg = [0] * group_id

        for i in range(n):
            for prev in beforeItems[i]:
                item_graph[prev].append(i)
                item_indeg[i] += 1
                if grp[prev] != grp[i]:
                    group_graph[grp[prev]].append(grp[i])
                    group_indeg[grp[i]] += 1

        def topo_sort(graph: list[list[int]], indeg: list[int], size: int) -> list[int]:
            q = deque(i for i in range(size) if indeg[i] == 0)
            order = []
            while q:
                u = q.popleft()
                order.append(u)
                for v in graph[u]:
                    indeg[v] -= 1
                    if indeg[v] == 0:
                        q.append(v)
            return order if len(order) == size else []

        item_order = topo_sort(item_graph, item_indeg, n)
        group_order = topo_sort(group_graph, group_indeg, group_id)

        if not item_order or not group_order:
            return []

        by_group = [[] for _ in range(group_id)]
        for item in item_order:
            by_group[grp[item]].append(item)

        res = []
        for g in group_order:
            res.extend(by_group[g])
        return res
```

### C++ (C++20)
```cpp
/**
 * Problem: LeetCode 1203 - Sort Items by Groups Respecting Dependencies
 * Difficulty: Hard
 * Language: C++
 * Author: CodeByTushu
 */
#include <queue>
#include <vector>

using namespace std;

class Solution {
private:
    vector<int> topoSort(const vector<vector<int>>& graph, vector<int>& indeg, int size) {
        queue<int> q;
        for (int i = 0; i < size; i++) {
            if (indeg[i] == 0) q.push(i);
        }

        vector<int> order;
        order.reserve(size);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            order.push_back(u);
            for (int v : graph[u]) {
                if (--indeg[v] == 0) q.push(v);
            }
        }
        return static_cast<int>(order.size()) == size ? order : vector<int>{};
    }

public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        int groupId = m;
        for (int i = 0; i < n; i++) {
            if (group[i] == -1) group[i] = groupId++;
        }

        vector<vector<int>> itemGraph(n);
        vector<vector<int>> groupGraph(groupId);
        vector<int> itemIndeg(n, 0);
        vector<int> groupIndeg(groupId, 0);

        for (int i = 0; i < n; i++) {
            for (int prev : beforeItems[i]) {
                itemGraph[prev].push_back(i);
                itemIndeg[i]++;
                if (group[prev] != group[i]) {
                    groupGraph[group[prev]].push_back(group[i]);
                    groupIndeg[group[i]]++;
                }
            }
        }

        vector<int> itemOrder = topoSort(itemGraph, itemIndeg, n);
        vector<int> groupOrder = topoSort(groupGraph, groupIndeg, groupId);

        if (itemOrder.empty() || groupOrder.empty()) return {};

        vector<vector<int>> byGroup(groupId);
        for (int item : itemOrder) {
            byGroup[group[item]].push_back(item);
        }

        vector<int> res;
        res.reserve(n);
        for (int g : groupOrder) {
            for (int item : byGroup[g]) res.push_back(item);
        }
        return res;
    }
};
```

### JavaScript (Node.js ES2022)
```javascript
/**
 * Problem: LeetCode 1203 - Sort Items by Groups Respecting Dependencies
 * Difficulty: Hard
 * Language: JavaScript
 * Author: CodeByTushu
 */
/**
 * @param {number} n
 * @param {number} m
 * @param {number[]} group
 * @param {number[][]} beforeItems
 * @return {number[]}
 */
var sortItems = function(n, m, group, beforeItems) {
    let groupId = m;
    const grp = group.slice();
    for (let i = 0; i < n; i++) {
        if (grp[i] === -1) grp[i] = groupId++;
    }

    const itemGraph = Array.from({ length: n }, () => []);
    const groupGraph = Array.from({ length: groupId }, () => []);
    const itemIndeg = new Int32Array(n);
    const groupIndeg = new Int32Array(groupId);

    for (let i = 0; i < n; i++) {
        for (const prev of beforeItems[i]) {
            itemGraph[prev].push(i);
            itemIndeg[i]++;
            if (grp[prev] !== grp[i]) {
                groupGraph[grp[prev]].push(grp[i]);
                groupIndeg[grp[i]]++;
            }
        }
    }

    const topoSort = (graph, indeg, size) => {
        const q = [];
        for (let i = 0; i < size; i++) {
            if (indeg[i] === 0) q.push(i);
        }
        const order = [];
        let head = 0;
        while (head < q.length) {
            const u = q[head++];
            order.push(u);
            for (const v of graph[u]) {
                if (--indeg[v] === 0) q.push(v);
            }
        }
        return order.length === size ? order : [];
    };

    const itemOrder = topoSort(itemGraph, itemIndeg, n);
    const groupOrder = topoSort(groupGraph, groupIndeg, groupId);

    if (itemOrder.length === 0 || groupOrder.length === 0) return [];

    const byGroup = Array.from({ length: groupId }, () => []);
    for (const item of itemOrder) {
        byGroup[grp[item]].push(item);
    }

    const res = [];
    for (const g of groupOrder) {
        for (const item of byGroup[g]) res.push(item);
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
