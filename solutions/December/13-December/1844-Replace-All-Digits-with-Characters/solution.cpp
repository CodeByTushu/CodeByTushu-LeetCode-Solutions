/**
 * Problem: LeetCode 1844 - Replace All Digits with Characters
 * Difficulty: Easy
 * Language: C++
 * Author: CodeByTushu
 */
#include <string>
using namespace std;

class Solution {
public:
    string replaceDigits(string s) {
        for (size_t i = 1; i < s.size(); i += 2) {
            s[i] = static_cast<char>(s[i - 1] + (s[i] - '0'));
        }
        return s;
    }
};
