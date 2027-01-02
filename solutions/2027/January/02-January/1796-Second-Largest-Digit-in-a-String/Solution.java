/**
 * Problem: LeetCode 1796 - Second Largest Digit in a String
 * Difficulty: Easy
 * Language: Java
 * Author: CodeByTushu
 */
class Solution {
    public int secondHighest(String s) {
        int first = -1, second = -1;

        for (char c : s.toCharArray()) {
            if (Character.isDigit(c)) {
                int d = c - '0';

                if (d > first) {
                    second = first;
                    first = d;
                } else if (d < first && d > second) {
                    second = d;
                }
            }
        }

        return second;
    }
}
