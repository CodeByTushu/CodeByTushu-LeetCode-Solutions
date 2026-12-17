/**
 * Problem: LeetCode 3872 - Longest Arithmetic Sequence After Changing At Most One Element
 * Difficulty: Medium
 * Language: Java
 * Author: CodeByTushu
 */
class Solution {
    public int longestArithmetic(int[] nums) {
        int n = nums.length;
        int[] left = new int[n];
        int[] right = new int[n];

        left[0] = 1;
        left[1] = 2;
        for (int i = 2; i < n; i++) {
            if (nums[i] - nums[i - 1] == nums[i - 1] - nums[i - 2]) {
                left[i] = left[i - 1] + 1;
            } else {
                left[i] = 2;
            }
        }

        right[n - 1] = 1;
        right[n - 2] = 2;
        for (int i = n - 3; i >= 0; i--) {
            if (nums[i + 1] - nums[i] == nums[i + 2] - nums[i + 1]) {
                right[i] = right[i + 1] + 1;
            } else {
                right[i] = 2;
            }
        }

        int ans = 2;
        for (int i = 0; i < n; i++) {
            if (i > 0) ans = Math.max(ans, left[i - 1] + 1);
            if (i < n - 1) ans = Math.max(ans, right[i + 1] + 1);

            if (i > 0 && i < n - 1) {
                int diff = nums[i + 1] - nums[i - 1];
                if (diff % 2 == 0) {
                    int d = diff / 2;
                    int lenL = (left[i - 1] >= 2 && nums[i - 1] - nums[i - 2] == d) ? left[i - 1] : 1;
                    int lenR = (right[i + 1] >= 2 && nums[i + 2] - nums[i + 1] == d) ? right[i + 1] : 1;
                    ans = Math.max(ans, lenL + 1 + lenR);
                }
            }
        }

        return Math.min(ans, n);
    }
}
