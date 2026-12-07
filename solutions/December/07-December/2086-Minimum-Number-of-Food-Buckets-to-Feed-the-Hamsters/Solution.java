/**
 * Problem: LeetCode 2086 - Minimum Number of Food Buckets to Feed the Hamsters
 * Difficulty: Medium
 * Language: Java
 * Author: CodeByTushu
 */
class Solution {
    public int minimumBuckets(String hamsters) {
        char[] s = hamsters.toCharArray();
        int n = s.length;
        int count = 0;

        for (int i = 0; i < n; i++) {
            if (s[i] != 'H') continue;

            // Pehle se left mein bucket hai toh yeh hamster fed hai
            if (i > 0 && s[i - 1] == 'B') continue;

            // Pehle right mein bucket rakhne ki koshish
            if (i + 1 < n && s[i + 1] == '.') {
                s[i + 1] = 'B';
                count++;
            }
            // Warna left mein
            else if (i > 0 && s[i - 1] == '.') {
                s[i - 1] = 'B';
                count++;
            }
            // Dono taraf jagah nahi, feed karna impossible
            else {
                return -1;
            }
        }

        return count;
    }
}
