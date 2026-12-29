/**
 * Problem: LeetCode 3530 - Maximum Profit from Valid Topological Order in DAG
 * Difficulty: Hard
 * Language: JavaScript
 * Author: CodeByTushu
 */
/**
 * @param {number} n
 * @param {number[][]} edges
 * @param {number[]} score
 * @return {number}
 */
var maxProfit = function(n, edges, score) {
    const pre = new Int32Array(n);
    for (const [u, v] of edges) {
        pre[v] |= (1 << u);
    }

    const full = 1 << n;
    const dp = new Int32Array(full).fill(-1);
    dp[0] = 0;

    const popcount = (x) => {
        let c = 0;
        while (x) {
            x &= x - 1;
            c++;
        }
        return c;
    };

    for (let mask = 0; mask < full; mask++) {
        const cur = dp[mask];
        if (cur < 0) continue;

        const pos = popcount(mask) + 1;

        for (let v = 0; v < n; v++) {
            const bit = 1 << v;
            if ((mask & bit) !== 0) continue;
            if ((pre[v] & mask) !== pre[v]) continue;

            const next = mask | bit;
            const val = cur + score[v] * pos;
            if (val > dp[next]) {
                dp[next] = val;
            }
        }
    }

    return dp[full - 1];
};
