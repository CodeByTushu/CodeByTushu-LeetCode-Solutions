/**
 * Problem: LeetCode 3738 - Longest Non-Decreasing Subarray After Replacing at Most One Element
 * Difficulty: Medium
 * Language: Java
 * Author: CodeByTushu
 */
class Solution {
    public int longestSubarray(int[] nums) {
        int n = nums.length;
        int[] left = new int[n];
        int[] right = new int[n];

        left[0] = 1;
        for (int i = 1; i < n; i++) {
            left[i] = nums[i - 1] <= nums[i] ? left[i - 1] + 1 : 1;
        }

        right[n - 1] = 1;
        for (int i = n - 2; i >= 0; i--) {
            right[i] = nums[i] <= nums[i + 1] ? right[i + 1] + 1 : 1;
        }

        int ans = 1;
        for (int i = 0; i < n; i++) {
            // Replace i to extend the left non-decreasing run
            if (i > 0) ans = Math.max(ans, left[i - 1] + 1);
            // Replace i to extend the right non-decreasing run
            if (i < n - 1) ans = Math.max(ans, right[i + 1] + 1);
            // Replace i to bridge both left and right runs
            if (i > 0 && i < n - 1 && nums[i - 1] <= nums[i + 1]) {
                ans = Math.max(ans, left[i - 1] + 1 + right[i + 1]);
            }
        }

        return ans;
    }
}
