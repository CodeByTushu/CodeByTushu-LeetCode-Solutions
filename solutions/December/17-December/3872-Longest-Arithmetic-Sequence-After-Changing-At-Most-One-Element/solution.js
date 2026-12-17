/**
 * Problem: LeetCode 3872 - Longest Arithmetic Sequence After Changing At Most One Element
 * Difficulty: Medium
 * Language: JavaScript
 * Author: CodeByTushu
 */
/**
 * @param {number[]} nums
 * @return {number}
 */
var longestArithmetic = function(nums) {
    const n = nums.length;
    const left = new Int32Array(n).fill(1);
    const right = new Int32Array(n).fill(1);

    left[1] = 2;
    for (let i = 2; i < n; i++) {
        if (nums[i] - nums[i - 1] === nums[i - 1] - nums[i - 2]) {
            left[i] = left[i - 1] + 1;
        } else {
            left[i] = 2;
        }
    }

    right[n - 2] = 2;
    for (let i = n - 3; i >= 0; i--) {
        if (nums[i + 1] - nums[i] === nums[i + 2] - nums[i + 1]) {
            right[i] = right[i + 1] + 1;
        } else {
            right[i] = 2;
        }
    }

    let ans = 2;
    for (let i = 0; i < n; i++) {
        if (i > 0) ans = Math.max(ans, left[i - 1] + 1);
        if (i < n - 1) ans = Math.max(ans, right[i + 1] + 1);

        if (i > 0 && i < n - 1) {
            const diff = nums[i + 1] - nums[i - 1];
            if (diff % 2 === 0) {
                const d = diff / 2;
                const lenL = (left[i - 1] >= 2 && nums[i - 1] - nums[i - 2] === d) ? left[i - 1] : 1;
                const lenR = (right[i + 1] >= 2 && nums[i + 2] - nums[i + 1] === d) ? right[i + 1] : 1;
                ans = Math.max(ans, lenL + 1 + lenR);
            }
        }
    }

    return Math.min(ans, n);
};
