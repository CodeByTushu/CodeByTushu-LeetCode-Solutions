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
