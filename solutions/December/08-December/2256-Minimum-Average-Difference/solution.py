"""
Problem: LeetCode 2256 - Minimum Average Difference
Difficulty: Medium
Language: Python 3
Author: CodeByTushu
"""
from typing import List


class Solution:
    def minimumAverageDifference(self, nums: List[int]) -> int:
        n = len(nums)
        total = sum(nums)

        left_sum = 0
        min_diff = float("inf")
        ans = 0

        for i, val in enumerate(nums):
            left_sum += val
            right_sum = total - left_sum

            left_avg = left_sum // (i + 1)
            right_avg = 0 if i == n - 1 else right_sum // (n - i - 1)

            diff = abs(left_avg - right_avg)
            if diff < min_diff:
                min_diff = diff
                ans = i

        return ans
