/**
 * Problem: LeetCode 3983 - Subsequence After One Replacement
 * Difficulty: Medium
 * Language: JavaScript
 * Author: CodeByTushu
 */
/**
 * @param {string} s
 * @param {string} t
 * @return {boolean}
 */
var canMakeSubsequence = function(s, t) {
    const n = s.length;
    const m = t.length;
    if (n > m) return false;

    const pre = new Int32Array(n + 1);
    for (let i = 0; i < n; i++) {
        if (pre[i] > m) {
            pre[i + 1] = m + 1;
            continue;
        }
        let j = pre[i];
        while (j < m && t.charCodeAt(j) !== s.charCodeAt(i)) j++;
        pre[i + 1] = (j < m) ? j + 1 : m + 1;
    }

    if (pre[n] <= m) return true;

    const suf = new Int32Array(n + 1);
    suf[n] = m;
    for (let i = n - 1; i >= 0; i--) {
        if (suf[i + 1] < 0) {
            suf[i] = -1;
            continue;
        }
        let j = suf[i + 1] - 1;
        while (j >= 0 && t.charCodeAt(j) !== s.charCodeAt(i)) j--;
        suf[i] = j;
    }

    for (let i = 0; i < n; i++) {
        if (pre[i] > m) break;
        if (suf[i + 1] < 0) continue;
        if (pre[i] < suf[i + 1]) return true;
    }

    return false;
};
