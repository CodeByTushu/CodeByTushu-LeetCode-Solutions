/**
 * Problem: LeetCode 3732 - Maximum Product of Three Elements After One Replacement
 * Difficulty: Medium
 * Language: C++
 * Author: CodeByTushu
 */
#include <vector>
#include <cstdlib>
using namespace std;

class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        long long first = 0, second = 0;

        for (int num : nums) {
            long long x = llabs(static_cast<long long>(num));
            if (x > first) {
                second = first;
                first = x;
            } else if (x > second) {
                second = x;
            }
        }

        return first * second * 100000LL;
    }
};
