/**
 * Problem: LeetCode 2104 - Sum of Subarray Ranges
 * Difficulty: Medium
 * Language: JavaScript
 * Author: CodeByTushu
 */
/**
 * @param {number[]} nums
 * @return {number}
 */
var subArrayRanges = function(nums) {
    return sumOfMax(nums) - sumOfMin(nums);
};

function sumOfMax(nums) {
    const n = nums.length;
    const left = new Int32Array(n);
    const right = new Int32Array(n);
    const stack = [];

    for (let i = 0; i < n; i++) {
        while (stack.length && nums[stack[stack.length - 1]] <= nums[i]) {
            stack.pop();
        }
        left[i] = stack.length === 0 ? i + 1 : i - stack[stack.length - 1];
        stack.push(i);
    }

    stack.length = 0;

    for (let i = n - 1; i >= 0; i--) {
        while (stack.length && nums[stack[stack.length - 1]] < nums[i]) {
            stack.pop();
        }
        right[i] = stack.length === 0 ? n - i : stack[stack.length - 1] - i;
        stack.push(i);
    }

    let sum = 0;
    for (let i = 0; i < n; i++) {
        sum += nums[i] * left[i] * right[i];
    }
    return sum;
}

function sumOfMin(nums) {
    const n = nums.length;
    const left = new Int32Array(n);
    const right = new Int32Array(n);
    const stack = [];

    for (let i = 0; i < n; i++) {
        while (stack.length && nums[stack[stack.length - 1]] >= nums[i]) {
            stack.pop();
        }
        left[i] = stack.length === 0 ? i + 1 : i - stack[stack.length - 1];
        stack.push(i);
    }

    stack.length = 0;

    for (let i = n - 1; i >= 0; i--) {
        while (stack.length && nums[stack[stack.length - 1]] > nums[i]) {
            stack.pop();
        }
        right[i] = stack.length === 0 ? n - i : stack[stack.length - 1] - i;
        stack.push(i);
    }

    let sum = 0;
    for (let i = 0; i < n; i++) {
        sum += nums[i] * left[i] * right[i];
    }
    return sum;
}
