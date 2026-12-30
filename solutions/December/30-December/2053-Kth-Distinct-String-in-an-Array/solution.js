/**
 * Problem: LeetCode 2053 - Kth Distinct String in an Array
 * Difficulty: Easy
 * Language: JavaScript
 * Author: CodeByTushu
 */
/**
 * @param {string[]} arr
 * @param {number} k
 * @return {string}
 */
var kthDistinct = function(arr, k) {
    const freq = new Map();

    for (const s of arr) {
        freq.set(s, (freq.get(s) || 0) + 1);
    }

    for (const s of arr) {
        if (freq.get(s) === 1) {
            k--;
            if (k === 0) return s;
        }
    }

    return "";
};
