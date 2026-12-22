/**
 * Problem: LeetCode 3545 - Minimum Deletions for At Most K Distinct Characters
 * Difficulty: Easy
 * Language: Java
 * Author: CodeByTushu
 */
import java.util.ArrayList;
import java.util.Collections;
import java.util.List;

class Solution {
    public int minDeletion(String s, int k) {
        int[] freq = new int[26];
        for (char c : s.toCharArray()) {
            freq[c - 'a']++;
        }

        // sirf jo characters maujood hain unki frequency collect karo
        List<Integer> list = new ArrayList<>();
        for (int f : freq) {
            if (f > 0) list.add(f);
        }

        Collections.sort(list);

        int removeCount = list.size() - k;
        int deletions = 0;

        for (int i = 0; i < removeCount; i++) {
            deletions += list.get(i);
        }

        return deletions;
    }
}
