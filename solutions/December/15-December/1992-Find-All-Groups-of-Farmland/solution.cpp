/**
 * Problem: LeetCode 1992 - Find All Groups of Farmland
 * Difficulty: Medium
 * Language: C++
 * Author: CodeByTushu
 */
#include <vector>
using namespace std;

class Solution {
public:
    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        int m = static_cast<int>(land.size());
        int n = static_cast<int>(land[0].size());
        vector<vector<int>> result;

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (land[i][j] == 0) continue;
                if (i > 0 && land[i - 1][j] == 1) continue;
                if (j > 0 && land[i][j - 1] == 1) continue;

                int r = i, c = j;
                while (r + 1 < m && land[r + 1][j] == 1) r++;
                while (c + 1 < n && land[i][c + 1] == 1) c++;

                result.push_back({i, j, r, c});
            }
        }

        return result;
    }
};
