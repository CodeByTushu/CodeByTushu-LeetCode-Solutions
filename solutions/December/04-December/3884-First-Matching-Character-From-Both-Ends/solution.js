/**
 * Problem: LeetCode 3884 - First Matching Character From Both Ends
 * Difficulty: Easy
 * Language: JavaScript
 * Author: CodeByTushu
 */
/**
 * @param {string} s
 * @return {number}
 */
var firstMatchingIndex = function(s) {
    const n = s.length;
    for (let i = 0; i < n; i++) {
        if (s[i] === s[n - i - 1]) {
            return i;
        }
    }
    return -1;
};
