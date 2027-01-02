/**
 * Problem: LeetCode 1796 - Second Largest Digit in a String
 * Difficulty: Easy
 * Language: C++
 * Author: CodeByTushu
 */
#include <cctype>
#include <string>

using namespace std;

class Solution {
public:
    int secondHighest(string s) {
        int first = -1, second = -1;

        for (char c : s) {
            if (isdigit(static_cast<unsigned char>(c))) {
                int d = c - '0';

                if (d > first) {
                    second = first;
                    first = d;
                } else if (d < first && d > second) {
                    second = d;
                }
            }
        }

        return second;
    }
};
