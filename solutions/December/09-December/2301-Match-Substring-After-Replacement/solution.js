/**
 * Problem: LeetCode 2301 - Match Substring After Replacement
 * Difficulty: Hard
 * Language: JavaScript
 * Author: CodeByTushu
 */
/**
 * @param {string} s
 * @param {string} sub
 * @param {character[][]} mappings
 * @return {boolean}
 */
var matchReplacement = function(s, sub, mappings) {
    const can = Array.from({ length: 128 }, () => new Uint8Array(128));
    for (const [oldCh, newCh] of mappings) {
        can[oldCh.charCodeAt(0)][newCh.charCodeAt(0)] = 1;
    }

    const n = s.length;
    const k = sub.length;

    for (let i = 0; i + k <= n; i++) {
        let match = true;
        for (let j = 0; j < k; j++) {
            const a = sub.charCodeAt(j);
            const b = s.charCodeAt(i + j);
            if (a !== b && !can[a][b]) {
                match = false;
                break;
            }
        }
        if (match) return true;
    }

    return false;
};
