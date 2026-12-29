/**
 * Problem: LeetCode 3530 - Maximum Profit from Valid Topological Order in DAG
 * Difficulty: Hard
 * Language: Java
 * Author: CodeByTushu
 */
import java.util.Arrays;

class Solution {
    public int maxProfit(int n, int[][] edges, int[] score) {
        int[] pre = new int[n];   // pre[v] = v ke saare parents ka bitmask
        for (int[] e : edges) {
            pre[e[1]] |= (1 << e[0]);
        }

        int full = 1 << n;
        int[] dp = new int[full];
        Arrays.fill(dp, -1);      // -1 = unreachable
        dp[0] = 0;

        for (int mask = 0; mask < full; mask++) {
            if (dp[mask] < 0) continue;

            int pos = Integer.bitCount(mask) + 1;

            for (int v = 0; v < n; v++) {
                if ((mask & (1 << v)) != 0) continue;       // already liya ja chuka
                if ((pre[v] & mask) != pre[v]) continue;    // parents pending hain

                int next = mask | (1 << v);
                dp[next] = Math.max(dp[next], dp[mask] + score[v] * pos);
            }
        }

        return dp[full - 1];
    }
}
