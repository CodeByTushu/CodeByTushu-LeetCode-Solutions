/**
 * Problem: LeetCode 2256 - Minimum Average Difference
 * Difficulty: Medium
 * Language: Java
 * Author: CodeByTushu
 */
class Solution {
    public int minimumAverageDifference(int[] nums) {
        int n = nums.length;

        long total = 0;
        for (int x : nums) total += x;

        long leftSum = 0;
        long minDiff = Long.MAX_VALUE;
        int ans = 0;

        for (int i = 0; i < n; i++) {
            leftSum += nums[i];
            long rightSum = total - leftSum;

            long leftAvg = leftSum / (i + 1);
            // At the last index, there are 0 elements on the right, so its average is 0
            long rightAvg = (i == n - 1) ? 0 : rightSum / (n - i - 1);

            long diff = Math.abs(leftAvg - rightAvg);

            // Update only when strictly smaller so ties keep the smallest index
            if (diff < minDiff) {
                minDiff = diff;
                ans = i;
            }
        }

        return ans;
    }
}
