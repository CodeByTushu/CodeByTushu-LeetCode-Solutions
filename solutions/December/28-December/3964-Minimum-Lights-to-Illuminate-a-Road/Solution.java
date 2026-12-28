/**
 * Problem: LeetCode 3964 - Minimum Lights to Illuminate a Road
 * Difficulty: Medium
 * Language: Java
 * Author: CodeByTushu
 */
class Solution {
    public int minLights(int[] lights) {
        int n = lights.length;
        int[] diff = new int[n + 1];

        // existing bulbs ka coverage difference array mein mark karo
        for (int i = 0; i < n; i++) {
            if (lights[i] > 0) {
                int l = Math.max(0, i - lights[i]);
                int r = Math.min(n - 1, i + lights[i]);
                diff[l]++;
                diff[r + 1]--;
            }
        }

        boolean[] covered = new boolean[n];
        int run = 0;
        for (int i = 0; i < n; i++) {
            run += diff[i];
            covered[i] = run > 0;
        }

        int count = 0;
        int i = 0;
        while (i < n) {
            if (covered[i]) {
                i++;
            } else {
                count++;
                i += 3;   // bulb i+1 par lagao, [i, i+2] cover ho gaye
            }
        }

        return count;
    }
}
