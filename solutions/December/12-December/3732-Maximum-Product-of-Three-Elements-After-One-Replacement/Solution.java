/**
 * Problem: LeetCode 3732 - Maximum Product of Three Elements After One Replacement
 * Difficulty: Medium
 * Language: Java
 * Author: CodeByTushu
 */
class Solution {
    public long maxProduct(int[] nums) {
        long first = 0, second = 0;

        for (int num : nums) {
            long x = Math.abs(num);
            if (x > first) {
                second = first;
                first = x;
            } else if (x > second) {
                second = x;
            }
        }

        return first * second * 100000L;
    }
}
