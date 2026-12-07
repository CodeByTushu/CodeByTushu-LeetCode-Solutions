/**
 * Problem: LeetCode 2086 - Minimum Number of Food Buckets to Feed the Hamsters
 * Difficulty: Medium
 * Language: C++
 * Author: CodeByTushu
 */
#include <string>

using namespace std;

class Solution {
public:
    int minimumBuckets(string hamsters) {
        int n = static_cast<int>(hamsters.size());
        int count = 0;

        for (int i = 0; i < n; i++) {
            if (hamsters[i] != 'H') continue;
            if (i > 0 && hamsters[i - 1] == 'B') continue;

            if (i + 1 < n && hamsters[i + 1] == '.') {
                hamsters[i + 1] = 'B';
                count++;
            } else if (i > 0 && hamsters[i - 1] == '.') {
                hamsters[i - 1] = 'B';
                count++;
            } else {
                return -1;
            }
        }

        return count;
    }
};
