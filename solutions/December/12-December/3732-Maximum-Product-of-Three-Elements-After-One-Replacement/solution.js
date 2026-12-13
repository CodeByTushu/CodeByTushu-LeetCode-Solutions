/**
 * Problem: LeetCode 3732 - Maximum Product of Three Elements After One Replacement
 * Difficulty: Medium
 * Language: JavaScript
 * Author: CodeByTushu
 */
/**
 * @param {number[]} nums
 * @return {number}
 */
var maxProduct = function(nums) {
    let first = 0;
    let second = 0;

    for (const num of nums) {
        const x = Math.abs(num);
        if (x > first) {
            second = first;
            first = x;
        } else if (x > second) {
            second = x;
        }
    }

    return first * second * 100000;
};
