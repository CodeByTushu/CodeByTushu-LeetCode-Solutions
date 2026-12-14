# 2088. Count Fertile Pyramids in a Land

**Difficulty:** 🔴 Hard  
**LeetCode Link:** [https://leetcode.com/problems/count-fertile-pyramids-in-a-land/](https://leetcode.com/problems/count-fertile-pyramids-in-a-land/)  
**Video Walkthrough:** [Watch on YouTube](https://youtu.be/DdbJKYknvHg)  
**Author:** CodeByTushu  

---

## 📝 Problem Statement

A farmer has a **rectangular grid** of land with `m` rows and `n` columns that can be divided into unit cells. Each cell is either **fertile** (represented by a `1`) or **barren** (represented by a `0`). All cells outside the grid are considered barren.

A **pyramidal plot** of land can be defined as a set of cells with the following criteria:
1. The number of cells in the set has to be **greater than `1`** and all cells must be **fertile**.
2. The **apex** of a pyramid is the **topmost** cell of the pyramid. The **height** of a pyramid is the number of rows it covers. Let `(r, c)` be the apex of the pyramid, and its height be `h`. Then, the plot comprises of cells `(i, j)` where `r <= i <= r + h - 1` and `c - (i - r) <= j <= c + (i - r)`.

An **inverse pyramidal plot** of land can be defined as a set of cells with similar criteria:
1. The number of cells in the set has to be **greater than `1`** and all cells must be **fertile**.
2. The **apex** of an inverse pyramid is the **bottommost** cell of the inverse pyramid. The **height** of an inverse pyramid is the number of rows it covers. Let `(r, c)` be the apex of the inverse pyramid, and its height be `h`. Then, the plot comprises of cells `(i, j)` where `r - h + 1 <= i <= r` and `c - (r - i) <= j <= c + (r - i)`.

Given a **0-indexed** `m x n` binary matrix `grid` representing the farmland, return *the **total number** of pyramidal and inverse pyramidal plots that can be found in `grid`*.

---

## 📌 Examples

### Example 1
```text
Input: grid = [[0,1,1,0],[1,1,1,1]]
Output: 2
Explanation: The 2 possible pyramidal plots are shown in blue and red respectively.
There are no inverse pyramidal plots in this grid.
Hence total number of pyramidal and inverse pyramidal plots is 2 + 0 = 2.
```

### Example 2
```text
Input: grid = [[1,1,1],[1,1,1]]
Output: 2
Explanation: The pyramidal plot is shown in blue, and the inverse pyramidal plot is shown in red.
Hence the total number of plots is 1 + 1 = 2.
```

### Example 3
```text
Input: grid = [[1,1,1,1,0],[1,1,1,1,1],[1,1,1,1,1],[0,1,0,0,1]]
Output: 13
Explanation: There are 7 pyramidal plots and 6 inverse pyramidal plots.
The total number of plots is 7 + 6 = 13.
```

---

## 🔒 Constraints

- `m == grid.length`
- `n == grid[i].length`
- `1 <= m, n <= 1000`
- `1 <= m * n <= 10^5`
- `grid[i][j]` is either `0` or `1`.

---

## 💡 Intuition & Approach

1. **Dynamic Programming Recurrence**:
   - For an upright pyramid with apex at `(i, j)` (`grid[i][j] == 1`), its maximum height `dp[i][j]` is `1 + min(dp[i + 1][j - 1], dp[i + 1][j], dp[i + 1][j + 1])`.
   - Every pyramid of height $h \ge 2$ rooted at `(i, j)` contributes $h - 1$ valid pyramidal plots (heights $2, 3, \dots, h$).
   - By symmetry, inverse pyramids use the exact same recurrence scanned top-to-bottom (`i` from `0` to `m - 1`).

2. **Rolling 1D DP with 0-Padding**:
   - Pad each 1D row array (`prev` and `curr`) with `n + 2` elements so boundary indices `j = 0` and `j = n - 1` never need explicit bounds checks.
   - This reduces space from $\mathcal{O}(m \cdot n)$ to $\mathcal{O}(n)$ while keeping `grid` unmodified.

---

## ⏱️ Complexity Analysis

- **Time Complexity:** $\mathcal{O}(m \cdot n)$ — Two linear passes over the $m \times n$ grid with $\mathcal{O}(1)$ transitions per cell.
- **Space Complexity:** $\mathcal{O}(n)$ — Rolling 1D DP rows `prev` and `curr` of length `n + 2`.

---

## 💻 Multi-Language Solutions

### ☕ Java (JDK 17)
```java
/**
 * Problem: LeetCode 2088 - Count Fertile Pyramids in a Land
 * Difficulty: Hard
 * Language: Java
 * Author: CodeByTushu
 */
class Solution {
    public int countPyramids(int[][] grid) {
        return count(grid, false) + count(grid, true);
    }

    private int count(int[][] grid, boolean bottomUp) {
        int m = grid.length, n = grid[0].length;
        int[] prev = new int[n + 2];   // 0-padding on both left and right
        int total = 0;

        for (int k = 0; k < m; k++) {
            int i = bottomUp ? m - 1 - k : k;
            int[] curr = new int[n + 2];

            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 1) {
                    curr[j + 1] = 1 + Math.min(prev[j + 1], Math.min(prev[j], prev[j + 2]));
                    total += curr[j + 1] - 1;
                }
            }
            prev = curr;
        }

        return total;
    }
}
```

### 🐍 Python 3
```python
"""
Problem: LeetCode 2088 - Count Fertile Pyramids in a Land
Difficulty: Hard
Language: Python 3
Author: CodeByTushu
"""
from typing import List


class Solution:
    def countPyramids(self, grid: List[List[int]]) -> int:
        def count(bottom_up: bool) -> int:
            m, n = len(grid), len(grid[0])
            prev = [0] * (n + 2)
            total = 0

            for k in range(m):
                i = m - 1 - k if bottom_up else k
                curr = [0] * (n + 2)

                for j in range(n):
                    if grid[i][j] == 1:
                        curr[j + 1] = 1 + min(prev[j + 1], prev[j], prev[j + 2])
                        total += curr[j + 1] - 1
                prev = curr

            return total

        return count(False) + count(True)
```

### ⚡ C++ (C++20)
```cpp
/**
 * Problem: LeetCode 2088 - Count Fertile Pyramids in a Land
 * Difficulty: Hard
 * Language: C++
 * Author: CodeByTushu
 */
#include <vector>
#include <algorithm>
using namespace std;

class Solution {
public:
    int countPyramids(vector<vector<int>>& grid) {
        return count(grid, false) + count(grid, true);
    }

private:
    int count(const vector<vector<int>>& grid, bool bottomUp) {
        int m = static_cast<int>(grid.size());
        int n = static_cast<int>(grid[0].size());
        vector<int> prev(n + 2, 0);
        int total = 0;

        for (int k = 0; k < m; k++) {
            int i = bottomUp ? m - 1 - k : k;
            vector<int> curr(n + 2, 0);

            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 1) {
                    curr[j + 1] = 1 + min(prev[j + 1], min(prev[j], prev[j + 2]));
                    total += curr[j + 1] - 1;
                }
            }
            prev.swap(curr);
        }

        return total;
    }
};
```

### 🌐 JavaScript (Node.js ES2022)
```javascript
/**
 * Problem: LeetCode 2088 - Count Fertile Pyramids in a Land
 * Difficulty: Hard
 * Language: JavaScript
 * Author: CodeByTushu
 */
/**
 * @param {number[][]} grid
 * @return {number}
 */
var countPyramids = function(grid) {
    const count = (bottomUp) => {
        const m = grid.length;
        const n = grid[0].length;
        let prev = new Int32Array(n + 2);
        let total = 0;

        for (let k = 0; k < m; k++) {
            const i = bottomUp ? m - 1 - k : k;
            const curr = new Int32Array(n + 2);

            for (let j = 0; j < n; j++) {
                if (grid[i][j] === 1) {
                    curr[j + 1] = 1 + Math.min(prev[j + 1], prev[j], prev[j + 2]);
                    total += curr[j + 1] - 1;
                }
            }
            prev = curr;
        }

        return total;
    };

    return count(false) + count(true);
};
```
