/**
 * Problem: LeetCode 2262 - Total Appeal of A String
 * Difficulty: Hard
 * Language: JavaScript
 * Author: CodeByTushu
 */
/**
 * @param {string} s
 * @return {number}
 */
var appealSum = function(s) {
    const n = s.length;
    const last = new Int32Array(26).fill(-1);
    let ans = 0;

    for (let i = 0; i < n; i++) {
        const c = s.charCodeAt(i) - 97;
        ans += (i - last[c]) * (n - i);
        last[c] = i;
    }

    return ans;
};
