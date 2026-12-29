/**
 * Problem: LeetCode 3530 - Maximum Profit from Valid Topological Order in DAG
 * Difficulty: Hard
 * Language: C++
 * Author: CodeByTushu
 */
#include <vector>
#include <algorithm>
using namespace std;

class Solution {
public:
    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        vector<int> pre(n, 0);
        for (const auto& e : edges) {
            pre[e[1]] |= (1 << e[0]);
        }

        int full = 1 << n;
        vector<int> dp(full, -1);
        dp[0] = 0;

        for (int mask = 0; mask < full; mask++) {
            if (dp[mask] < 0) continue;

            int pos = __builtin_popcount(mask) + 1;

            for (int v = 0; v < n; v++) {
                if ((mask & (1 << v)) != 0) continue;
                if ((pre[v] & mask) != pre[v]) continue;

                int next = mask | (1 << v);
                dp[next] = max(dp[next], dp[mask] + score[v] * pos);
            }
        }

        return dp[full - 1];
    }
};
