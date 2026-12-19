/**
 * Problem: LeetCode 1961 - Check If String Is a Prefix of Array
 * Difficulty: Easy
 * Language: C++
 * Author: CodeByTushu
 */
#include <string>
#include <vector>
using namespace std;

class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {
        string built;
        built.reserve(s.size());

        for (const string& word : words) {
            built += word;

            if (built.size() > s.size()) return false;
            if (built.size() == s.size()) return built == s;
        }

        return false;
    }
};
