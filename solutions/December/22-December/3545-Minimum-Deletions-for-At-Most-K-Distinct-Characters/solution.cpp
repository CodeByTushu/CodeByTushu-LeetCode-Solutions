/**
 * Problem: LeetCode 3545 - Minimum Deletions for At Most K Distinct Characters
 * Difficulty: Easy
 * Language: C++
 * Author: CodeByTushu
 */
#include <algorithm>
#include <string>
#include <vector>
using namespace std;

class Solution {
public:
    int minDeletion(string s, int k) {
        int freq[26] = {0};
        for (char c : s) {
            freq[c - 'a']++;
        }

        vector<int> present;
        for (int f : freq) {
            if (f > 0) present.push_back(f);
        }

        sort(present.begin(), present.end());

        int removeCount = static_cast<int>(present.size()) - k;
        int deletions = 0;
        for (int i = 0; i < removeCount; i++) {
            deletions += present[i];
        }

        return deletions;
    }
};
