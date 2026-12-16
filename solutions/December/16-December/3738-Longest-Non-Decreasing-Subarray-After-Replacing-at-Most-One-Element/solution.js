/**
 * Problem: LeetCode 3738 - Longest Non-Decreasing Subarray After Replacing at Most One Element
 * Difficulty: Medium
 * Language: JavaScript
 * Author: CodeByTushu
 */
/**
 * @param {number[]} nums
 * @return {number}
 */
var longestSubarray = function(nums) {
    const n = nums.length;
    const left = new Int32Array(n).fill(1);
    const right = new Int32Array(n).fill(1);

    for (let i = 1; i < n; i++) {
        if (nums[i - 1] <= nums[i]) {
            left[i] = left[i - 1] + 1;
        }
    }

    for (let i = n - 2; i >= 0; i--) {
        if (nums[i] <= nums[i + 1]) {
            right[i] = right[i + 1] + 1;
        }
    }

    let ans = 1;
    for (let i = 0; i < n; i++) {
        if (i > 0) ans = Math.max(ans, left[i - 1] + 1);
        if (i < n - 1) ans = Math.max(ans, right[i + 1] + 1);
        if (i > 0 && i < n - 1 && nums[i - 1] <= nums[i + 1]) {
            ans = Math.max(ans, left[i - 1] + 1 + right[i + 1]);
        }
    }

    return ans;
};
