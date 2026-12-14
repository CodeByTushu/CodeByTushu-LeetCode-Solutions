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
