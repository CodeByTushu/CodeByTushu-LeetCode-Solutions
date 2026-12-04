/**
 * Problem: LeetCode 3884 - First Matching Character From Both Ends
 * Difficulty: Easy
 * Language: C++
 * Author: CodeByTushu
 */
#include <string>

using namespace std;

class Solution {
public:
    int firstMatchingIndex(string s) {
        int n = static_cast<int>(s.size());
        for (int i = 0; i < n; i++) {
            if (s[i] == s[n - i - 1]) {
                return i;
            }
        }
        return -1;
    }
};
