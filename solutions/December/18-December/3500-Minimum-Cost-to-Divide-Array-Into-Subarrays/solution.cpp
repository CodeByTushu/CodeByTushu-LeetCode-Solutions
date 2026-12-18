/**
 * Problem: LeetCode 3500 - Minimum Cost to Divide Array Into Subarrays
 * Difficulty: Hard
 * Language: C++
 * Author: CodeByTushu
 */
#include <vector>
#include <algorithm>
#include <climits>
using namespace std;

class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = static_cast<int>(nums.size());
        vector<long long> P(n + 1, 0), C(n + 1, 0);

        for (int i = 0; i < n; i++) {
            P[i + 1] = P[i] + nums[i];
            C[i + 1] = C[i] + cost[i];
        }

        vector<long long> dp(n + 1, LLONG_MAX);
        dp[n] = 0;

        for (int j = n - 1; j >= 0; j--) {
            long long suffixCost = static_cast<long long>(k) * (C[n] - C[j]);
            for (int r = j + 1; r <= n; r++) {
                long long cur = P[r] * (C[r] - C[j]) + suffixCost + dp[r];
                dp[j] = min(dp[j], cur);
            }
        }

        return dp[0];
    }
};
