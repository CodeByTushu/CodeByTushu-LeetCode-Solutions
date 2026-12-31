/**
 * Problem: LeetCode 1791 - Find Center of Star Graph
 * Difficulty: Easy
 * Language: Java
 * Author: CodeByTushu
 */
class Solution {
    public int findCenter(int[][] edges) {
        int a = edges[0][0], b = edges[0][1];

        if (a == edges[1][0] || a == edges[1][1]) return a;
        return b;
    }
}
