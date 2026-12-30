/**
 * Problem: LeetCode 2053 - Kth Distinct String in an Array
 * Difficulty: Easy
 * Language: C++
 * Author: CodeByTushu
 */
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

class Solution {
public:
    string kthDistinct(vector<string>& arr, int k) {
        unordered_map<string, int> freq;

        for (const string& s : arr) {
            freq[s]++;
        }

        for (const string& s : arr) {
            if (freq[s] == 1) {
                k--;
                if (k == 0) return s;
            }
        }

        return "";
    }
};
