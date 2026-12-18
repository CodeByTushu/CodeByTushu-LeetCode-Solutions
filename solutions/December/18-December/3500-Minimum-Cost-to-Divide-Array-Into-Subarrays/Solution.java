/**
 * Problem: LeetCode 3500 - Minimum Cost to Divide Array Into Subarrays
 * Difficulty: Hard
 * Language: Java
 * Author: CodeByTushu
 */
import java.util.Arrays;

class Solution {
    public long minimumCost(int[] nums, int[] cost, int k) {
        int n = nums.length;
        long[] P = new long[n + 1];
        long[] C = new long[n + 1];

        for (int i = 0; i < n; i++) {
            P[i + 1] = P[i] + nums[i];
            C[i + 1] = C[i] + cost[i];
        }

        // dp[j] = j se n tak ke elements ko divide karne ka minimum cost
        long[] dp = new long[n + 1];
        Arrays.fill(dp, Long.MAX_VALUE);
        dp[n] = 0;

        for (int j = n - 1; j >= 0; j--) {
            for (int r = j + 1; r <= n; r++) {
                long cur = P[r] * (C[r] - C[j])      // nums prefix ka hissa
                         + (long) k * (C[n] - C[j])  // k * i wala hissa (suffix cost)
                         + dp[r];
                dp[j] = Math.min(dp[j], cur);
            }
        }

        return dp[0];
    }
}
