/**
 * Problem: LeetCode 2088 - Count Fertile Pyramids in a Land
 * Difficulty: Hard
 * Language: Java
 * Author: CodeByTushu
 */
class Solution {
    public int countPyramids(int[][] grid) {
        return count(grid, false) + count(grid, true);
    }

    private int count(int[][] grid, boolean bottomUp) {
        int m = grid.length, n = grid[0].length;
        int[] prev = new int[n + 2];   // 0-padding on both left and right
        int total = 0;

        for (int k = 0; k < m; k++) {
            int i = bottomUp ? m - 1 - k : k;
            int[] curr = new int[n + 2];

            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 1) {
                    curr[j + 1] = 1 + Math.min(prev[j + 1], Math.min(prev[j], prev[j + 2]));
                    total += curr[j + 1] - 1;
                }
            }
            prev = curr;
        }

        return total;
    }
}
