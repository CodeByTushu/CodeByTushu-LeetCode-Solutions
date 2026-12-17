"""
Problem: LeetCode 3872 - Longest Arithmetic Sequence After Changing At Most One Element
Difficulty: Medium
Language: Python 3
Author: CodeByTushu
"""
from typing import List


class Solution:
    def longestArithmetic(self, nums: List[int]) -> int:
        n = len(nums)
        left = [1] * n
        right = [1] * n

        left[1] = 2
        for i in range(2, n):
            if nums[i] - nums[i - 1] == nums[i - 1] - nums[i - 2]:
                left[i] = left[i - 1] + 1
            else:
                left[i] = 2

        right[n - 2] = 2
        for i in range(n - 3, -1, -1):
            if nums[i + 1] - nums[i] == nums[i + 2] - nums[i + 1]:
                right[i] = right[i + 1] + 1
            else:
                right[i] = 2

        ans = 2
        for i in range(n):
            if i > 0:
                ans = max(ans, left[i - 1] + 1)
            if i < n - 1:
                ans = max(ans, right[i + 1] + 1)

            if 0 < i < n - 1:
                diff = nums[i + 1] - nums[i - 1]
                if diff % 2 == 0:
                    d = diff // 2
                    len_l = left[i - 1] if (left[i - 1] >= 2 and nums[i - 1] - nums[i - 2] == d) else 1
                    len_r = right[i + 1] if (right[i + 1] >= 2 and nums[i + 2] - nums[i + 1] == d) else 1
                    ans = max(ans, len_l + 1 + len_r)

        return min(ans, n)
