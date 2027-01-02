/**
 * Problem: LeetCode 1796 - Second Largest Digit in a String
 * Difficulty: Easy
 * Language: JavaScript
 * Author: CodeByTushu
 */
/**
 * @param {string} s
 * @return {number}
 */
var secondHighest = function(s) {
    let first = -1, second = -1;

    for (const c of s) {
        if (c >= '0' && c <= '9') {
            const d = c.charCodeAt(0) - 48;

            if (d > first) {
                second = first;
                first = d;
            } else if (d < first && d > second) {
                second = d;
            }
        }
    }

    return second;
};
