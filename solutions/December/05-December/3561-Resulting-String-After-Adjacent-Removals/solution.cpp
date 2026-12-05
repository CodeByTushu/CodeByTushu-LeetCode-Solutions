/**
 * Problem: LeetCode 3561 - Resulting String After Adjacent Removals
 * Difficulty: Medium
 * Language: C++
 * Author: CodeByTushu
 */
#include <cmath>
#include <string>

using namespace std;

class Solution {
public:
    string resultingString(string s) {
        string res;
        res.reserve(s.size());

        for (char c : s) {
            if (!res.empty()) {
                int diff = abs(res.back() - c);
                if (diff == 1 || diff == 25) {
                    res.pop_back();
                    continue;
                }
            }
            res.push_back(c);
        }

        return res;
    }
};
