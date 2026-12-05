/**
 * Problem: LeetCode 3561 - Resulting String After Adjacent Removals
 * Difficulty: Medium
 * Language: Java
 * Author: CodeByTushu
 */
class Solution {
    public String resultingString(String s) {
        StringBuilder sb = new StringBuilder();

        for (char c : s.toCharArray()) {
            int len = sb.length();

            if (len > 0) {
                int diff = Math.abs(sb.charAt(len - 1) - c);

                // consecutive: diff 1 ya circular ('a' aur 'z', diff 25)
                if (diff == 1 || diff == 25) {
                    sb.deleteCharAt(len - 1); // pair hata do
                    continue;
                }
            }

            sb.append(c);
        }

        return sb.toString();
    }
}
