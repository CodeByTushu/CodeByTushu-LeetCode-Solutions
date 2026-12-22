/**
 * Problem: LeetCode 3545 - Minimum Deletions for At Most K Distinct Characters
 * Difficulty: Easy
 * Language: JavaScript
 * Author: CodeByTushu
 */
/**
 * @param {string} s
 * @param {number} k
 * @return {number}
 */
var minDeletion = function(s, k) {
    const freq = new Array(26).fill(0);
    for (let i = 0; i < s.length; i++) {
        freq[s.charCodeAt(i) - 97]++;
    }

    const present = [];
    for (const f of freq) {
        if (f > 0) present.push(f);
    }

    present.sort((a, b) => a - b);

    const removeCount = present.length - k;
    let deletions = 0;

    for (let i = 0; i < removeCount; i++) {
        deletions += present[i];
    }

    return deletions;
};
