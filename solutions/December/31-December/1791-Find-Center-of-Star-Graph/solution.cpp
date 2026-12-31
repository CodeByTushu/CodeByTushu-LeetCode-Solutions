/**
 * Problem: LeetCode 1791 - Find Center of Star Graph
 * Difficulty: Easy
 * Language: C++
 * Author: CodeByTushu
 */
#include <vector>

using namespace std;

class Solution {
public:
    int findCenter(vector<vector<int>>& edges) {
        int a = edges[0][0], b = edges[0][1];

        if (a == edges[1][0] || a == edges[1][1]) return a;
        return b;
    }
};
