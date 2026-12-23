/**
 * Problem: LeetCode 2262 - Total Appeal of A String
 * Difficulty: Hard
 * Language: Java
 * Author: CodeByTushu
 */
import java.util.Arrays;

class Solution {
    public long appealSum(String s) {
        int n = s.length();
        int[] last = new int[26];
        Arrays.fill(last, -1);

        long ans = 0;
        for (int i = 0; i < n; i++) {
            int c = s.charAt(i) - 'a';
            ans += (long) (i - last[c]) * (n - i);
            last[c] = i;
        }

        return ans;
    }
}
