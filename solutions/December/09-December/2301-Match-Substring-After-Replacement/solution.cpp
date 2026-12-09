/**
 * Problem: LeetCode 2301 - Match Substring After Replacement
 * Difficulty: Hard
 * Language: C++
 * Author: CodeByTushu
 */
#include <string>
#include <vector>
#include <array>
using namespace std;

class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        array<array<bool, 128>, 128> can{};
        for (const auto& m : mappings) {
            can[static_cast<unsigned char>(m[0])][static_cast<unsigned char>(m[1])] = true;
        }

        int n = static_cast<int>(s.size());
        int k = static_cast<int>(sub.size());

        for (int i = 0; i + k <= n; i++) {
            bool match = true;
            for (int j = 0; j < k; j++) {
                unsigned char a = static_cast<unsigned char>(sub[j]);
                unsigned char b = static_cast<unsigned char>(s[i + j]);
                if (a != b && !can[a][b]) {
                    match = false;
                    break;
                }
            }
            if (match) return true;
        }

        return false;
    }
};
