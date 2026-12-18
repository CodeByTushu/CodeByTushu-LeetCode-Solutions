/**
 * Problem: LeetCode 3500 - Minimum Cost to Divide Array Into Subarrays
 * Difficulty: Hard
 * Language: JavaScript
 * Author: CodeByTushu
 */
/**
 * @param {number[]} nums
 * @param {number[]} cost
 * @param {number} k
 * @return {number}
 */
var minimumCost = function(nums, cost, k) {
    const n = nums.length;
    const P = new Array(n + 1).fill(0);
    const C = new Array(n + 1).fill(0);

    for (let i = 0; i < n; i++) {
        P[i + 1] = P[i] + nums[i];
        C[i + 1] = C[i] + cost[i];
    }

    const dp = new Array(n + 1).fill(Infinity);
    dp[n] = 0;

    for (let j = n - 1; j >= 0; j--) {
        const suffixCost = k * (C[n] - C[j]);
        for (let r = j + 1; r <= n; r++) {
            const cur = P[r] * (C[r] - C[j]) + suffixCost + dp[r];
            if (cur < dp[j]) {
                dp[j] = cur;
            }
        }
    }

    return dp[0];
};
