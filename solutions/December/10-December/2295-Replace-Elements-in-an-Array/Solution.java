/**
 * Problem: LeetCode 2295 - Replace Elements in an Array
 * Difficulty: Medium
 * Language: Java
 * Author: CodeByTushu
 */
import java.util.*;

class Solution {
    public int[] arrayChange(int[] nums, int[][] operations) {
        // value -> index
        Map<Integer, Integer> pos = new HashMap<>();
        for (int i = 0; i < nums.length; i++) {
            pos.put(nums[i], i);
        }

        for (int[] op : operations) {
            int oldVal = op[0];
            int newVal = op[1];

            int idx = pos.remove(oldVal); // Retrieve and remove oldVal's index
            nums[idx] = newVal;           // Replace value in-place in nums
            pos.put(newVal, idx);         // Store updated index for newVal
        }

        return nums;
    }
}
