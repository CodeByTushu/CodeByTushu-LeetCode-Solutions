/**
 * Problem: LeetCode 1202 - Smallest String With Swaps
 * Difficulty: Medium
 * Language: JavaScript
 * Author: CodeByTushu
 */
/**
 * @param {string} s
 * @param {number[][]} pairs
 * @return {string}
 */
var smallestStringWithSwaps = function(s, pairs) {
    const n = s.length;
    const parent = new Int32Array(n);
    for (let i = 0; i < n; i++) parent[i] = i;

    const find = (x) => {
        while (parent[x] !== x) {
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    };

    for (let i = 0; i < pairs.length; i++) {
        const a = find(pairs[i][0]);
        const b = find(pairs[i][1]);
        if (a !== b) parent[a] = b;
    }

    const freq = new Array(n);
    for (let i = 0; i < n; i++) {
        const root = find(i);
        if (!freq[root]) freq[root] = new Int32Array(26);
        freq[root][s.charCodeAt(i) - 97]++;
    }

    const ptr = new Int32Array(n);
    const res = new Array(n);
    for (let i = 0; i < n; i++) {
        const root = find(i);
        let c = ptr[root];
        while (freq[root][c] === 0) c++;
        res[i] = String.fromCharCode(97 + c);
        freq[root][c]--;
        ptr[root] = c;
    }

    return res.join("");
};
