/**
 * Problem: LeetCode 2060 - Check if an Original String Exists Given Two Encoded Strings
 * Difficulty: Hard
 * Language: JavaScript
 * Author: CodeByTushu
 */
/**
 * @param {string} s1
 * @param {string} s2
 * @return {boolean}
 */
var possiblyEquals = function(s1, s2) {
    const n = s1.length;
    const m = s2.length;
    const failed = new Set();

    const isDigit = (ch) => ch >= '0' && ch <= '9';

    function dfs(i, j, diff) {
        if (i === n && j === m) return diff === 0;

        const key = (i * 41 + j) * 40001 + (diff + 20000);
        if (failed.has(key)) return false;

        let res = false;

        if (i < n && isDigit(s1[i])) {
            let num = 0;
            for (let k = i; k < n && isDigit(s1[k]); k++) {
                num = num * 10 + (s1.charCodeAt(k) - 48);
                if (dfs(k + 1, j, diff + num)) {
                    res = true;
                    break;
                }
            }
        } else if (j < m && isDigit(s2[j])) {
            let num = 0;
            for (let k = j; k < m && isDigit(s2[k]); k++) {
                num = num * 10 + (s2.charCodeAt(k) - 48);
                if (dfs(i, k + 1, diff - num)) {
                    res = true;
                    break;
                }
            }
        } else if (diff === 0) {
            if (i < n && j < m && s1[i] === s2[j]) {
                res = dfs(i + 1, j + 1, 0);
            }
        } else if (diff > 0) {
            if (j < m) res = dfs(i, j + 1, diff - 1);
        } else {
            if (i < n) res = dfs(i + 1, j, diff + 1);
        }

        if (!res) failed.add(key);
        return res;
    }

    return dfs(0, 0, 0);
};
