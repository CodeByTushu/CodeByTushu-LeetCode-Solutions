/**
 * Problem: LeetCode 1961 - Check If String Is a Prefix of Array
 * Difficulty: Easy
 * Language: Java
 * Author: CodeByTushu
 */
class Solution {
    public boolean isPrefixString(String s, String[] words) {
        StringBuilder sb = new StringBuilder();

        for (String word : words) {
            sb.append(word);

            if (sb.length() > s.length()) return false;
            if (sb.length() == s.length()) return sb.toString().equals(s);
        }

        return false;
    }
}
