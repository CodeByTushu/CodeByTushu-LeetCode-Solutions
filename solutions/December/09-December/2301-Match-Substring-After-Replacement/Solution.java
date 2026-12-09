/**
 * Problem: LeetCode 2301 - Match Substring After Replacement
 * Difficulty: Hard
 * Language: Java
 * Author: CodeByTushu
 */
class Solution {
    public boolean matchReplacement(String s, String sub, char[][] mappings) {
        // can[a][b] = true if character a can be replaced with b
        boolean[][] can = new boolean[128][128];
        for (char[] m : mappings) {
            can[m[0]][m[1]] = true;
        }

        int n = s.length();
        int k = sub.length();

        for (int i = 0; i + k <= n; i++) {
            boolean match = true;

            for (int j = 0; j < k; j++) {
                char a = sub.charAt(j);
                char b = s.charAt(i + j);

                // Either already equal, or a can be replaced with b
                if (a != b && !can[a][b]) {
                    match = false;
                    break;
                }
            }

            if (match) return true;
        }

        return false;
    }
}
