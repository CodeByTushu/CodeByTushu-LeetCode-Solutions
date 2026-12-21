/**
 * Problem: LeetCode 2060 - Check if an Original String Exists Given Two Encoded Strings
 * Difficulty: Hard
 * Language: Java
 * Author: CodeByTushu
 */
import java.util.HashSet;
import java.util.Set;

class Solution {
    private String a, b;
    private int n, m;
    private Set<Long> failed = new HashSet<>();

    public boolean possiblyEquals(String s1, String s2) {
        a = s1;
        b = s2;
        n = s1.length();
        m = s2.length();
        return dfs(0, 0, 0);
    }

    private boolean dfs(int i, int j, int diff) {
        if (i == n && j == m) return diff == 0;

        long key = ((long) i * 41 + j) * 40001L + (diff + 20000);
        if (failed.contains(key)) return false;

        boolean res = false;

        if (i < n && Character.isDigit(a.charAt(i))) {
            int num = 0;
            for (int k = i; k < n && Character.isDigit(a.charAt(k)); k++) {
                num = num * 10 + (a.charAt(k) - '0');
                if (dfs(k + 1, j, diff + num)) { res = true; break; }
            }
        } else if (j < m && Character.isDigit(b.charAt(j))) {
            int num = 0;
            for (int k = j; k < m && Character.isDigit(b.charAt(k)); k++) {
                num = num * 10 + (b.charAt(k) - '0');
                if (dfs(i, k + 1, diff - num)) { res = true; break; }
            }
        } else if (diff == 0) {
            if (i < n && j < m && a.charAt(i) == b.charAt(j)) {
                res = dfs(i + 1, j + 1, 0);
            }
        } else if (diff > 0) {
            // s1 aage hai, s2 ka letter diff mein se ek position kha lega
            if (j < m) res = dfs(i, j + 1, diff - 1);
        } else {
            // s2 aage hai, s1 ka letter ek position kha lega
            if (i < n) res = dfs(i + 1, j, diff + 1);
        }

        if (!res) failed.add(key);
        return res;
    }
}
