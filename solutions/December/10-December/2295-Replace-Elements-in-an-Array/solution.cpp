/**
 * Problem: LeetCode 2295 - Replace Elements in an Array
 * Difficulty: Medium
 * Language: C++
 * Author: CodeByTushu
 */
#include <vector>
#include <unordered_map>
using namespace std;

class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        unordered_map<int, int> pos;
        pos.reserve(nums.size() * 2);
        for (int i = 0; i < static_cast<int>(nums.size()); i++) {
            pos[nums[i]] = i;
        }

        for (const auto& op : operations) {
            int oldVal = op[0];
            int newVal = op[1];

            auto it = pos.find(oldVal);
            int idx = it->second;
            pos.erase(it);
            nums[idx] = newVal;
            pos[newVal] = idx;
        }

        return nums;
    }
};
