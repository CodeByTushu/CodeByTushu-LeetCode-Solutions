/**
 * Problem: LeetCode 2256 - Minimum Average Difference
 * Difficulty: Medium
 * Language: C++
 * Author: CodeByTushu
 */
#include <vector>
#include <climits>
#include <cstdlib>
using namespace std;

class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        int n = static_cast<int>(nums.size());

        long long total = 0;
        for (int x : nums) total += x;

        long long leftSum = 0;
        long long minDiff = LLONG_MAX;
        int ans = 0;

        for (int i = 0; i < n; i++) {
            leftSum += nums[i];
            long long rightSum = total - leftSum;

            long long leftAvg = leftSum / (i + 1);
            long long rightAvg = (i == n - 1) ? 0 : rightSum / (n - i - 1);

            long long diff = llabs(leftAvg - rightAvg);
            if (diff < minDiff) {
                minDiff = diff;
                ans = i;
            }
        }

        return ans;
    }
};
