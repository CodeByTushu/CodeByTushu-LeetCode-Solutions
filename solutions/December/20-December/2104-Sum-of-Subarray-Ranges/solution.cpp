/**
 * Problem: LeetCode 2104 - Sum of Subarray Ranges
 * Difficulty: Medium
 * Language: C++
 * Author: CodeByTushu
 */
#include <vector>
#include <stack>
using namespace std;

class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        return sumOfMax(nums) - sumOfMin(nums);
    }

private:
    long long sumOfMax(const vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        vector<int> left(n), right(n);
        vector<int> st;

        for (int i = 0; i < n; i++) {
            while (!st.empty() && nums[st.back()] <= nums[i]) st.pop_back();
            left[i] = st.empty() ? i + 1 : i - st.back();
            st.push_back(i);
        }

        st.clear();

        for (int i = n - 1; i >= 0; i--) {
            while (!st.empty() && nums[st.back()] < nums[i]) st.pop_back();
            right[i] = st.empty() ? n - i : st.back() - i;
            st.push_back(i);
        }

        long long sum = 0;
        for (int i = 0; i < n; i++) {
            sum += static_cast<long long>(nums[i]) * left[i] * right[i];
        }
        return sum;
    }

    long long sumOfMin(const vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        vector<int> left(n), right(n);
        vector<int> st;

        for (int i = 0; i < n; i++) {
            while (!st.empty() && nums[st.back()] >= nums[i]) st.pop_back();
            left[i] = st.empty() ? i + 1 : i - st.back();
            st.push_back(i);
        }

        st.clear();

        for (int i = n - 1; i >= 0; i--) {
            while (!st.empty() && nums[st.back()] > nums[i]) st.pop_back();
            right[i] = st.empty() ? n - i : st.back() - i;
            st.push_back(i);
        }

        long long sum = 0;
        for (int i = 0; i < n; i++) {
            sum += static_cast<long long>(nums[i]) * left[i] * right[i];
        }
        return sum;
    }
};
