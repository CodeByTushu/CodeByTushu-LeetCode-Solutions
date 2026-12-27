/**
 * Problem: LeetCode 3842 - Toggle Light Bulbs
 * Difficulty: Easy
 * Language: C++
 * Author: CodeByTushu
 */
#include <vector>
using namespace std;

class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {
        bool on[101] = {false};

        for (int b : bulbs) {
            on[b] = !on[b];
        }

        vector<int> result;
        for (int i = 1; i <= 100; i++) {
            if (on[i]) result.push_back(i);
        }

        return result;
    }
};
