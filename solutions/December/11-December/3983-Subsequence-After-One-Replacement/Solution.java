/**
 * Problem: LeetCode 3983 - Subsequence After One Replacement
 * Difficulty: Medium
 * Language: Java
 * Author: CodeByTushu
 */
class Solution {
    public boolean canMakeSubsequence(String s, String t) {
        int n = s.length();
        int m = t.length();

        if (n > m) return false;

        // pre[i] = next free index in t after greedily matching s[0..i-1] from left (m + 1 if impossible)
        int[] pre = new int[n + 1];
        pre[0] = 0;
        for (int i = 0; i < n; i++) {
            if (pre[i] > m) {
                pre[i + 1] = m + 1;
                continue;
            }
            int j = pre[i];
            while (j < m && t.charAt(j) != s.charAt(i)) j++;
            pre[i + 1] = (j < m) ? j + 1 : m + 1;
        }

        // Already a subsequence without any replacement
        if (pre[n] <= m) return true;

        // suf[i] = smallest index in t where greedy right-to-left match of s[i..n-1] starts (-1 if impossible)
        int[] suf = new int[n + 1];
        suf[n] = m;
        for (int i = n - 1; i >= 0; i--) {
            if (suf[i + 1] < 0) {
                suf[i] = -1;
                continue;
            }
            int j = suf[i + 1] - 1;
            while (j >= 0 && t.charAt(j) != s.charAt(i)) j--;
            suf[i] = j;
        }

        // Treat index i as a wildcard: s[0..i-1] prefix + any char at s[i] + s[i+1..n-1] suffix
        for (int i = 0; i < n; i++) {
            if (pre[i] > m) break;
            if (suf[i + 1] < 0) continue;
            if (pre[i] < suf[i + 1]) return true;
        }

        return false;
    }
}
