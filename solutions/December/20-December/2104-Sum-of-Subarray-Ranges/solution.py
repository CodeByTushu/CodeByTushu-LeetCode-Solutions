"""
Problem: LeetCode 2104 - Sum of Subarray Ranges
Difficulty: Medium
Language: Python 3
Author: CodeByTushu
"""
from typing import List


class Solution:
    def subArrayRanges(self, nums: List[int]) -> int:
        return self._sum_of_max(nums) - self._sum_of_min(nums)

    def _sum_of_max(self, nums: List[int]) -> int:
        n = len(nums)
        left = [0] * n
        right = [0] * n
        stack: List[int] = []

        for i in range(n):
            while stack and nums[stack[-1]] <= nums[i]:
                stack.pop()
            left[i] = i + 1 if not stack else i - stack[-1]
            stack.append(i)

        stack.clear()

        for i in range(n - 1, -1, -1):
            while stack and nums[stack[-1]] < nums[i]:
                stack.pop()
            right[i] = n - i if not stack else stack[-1] - i
            stack.append(i)

        return sum(nums[i] * left[i] * right[i] for i in range(n))

    def _sum_of_min(self, nums: List[int]) -> int:
        n = len(nums)
        left = [0] * n
        right = [0] * n
        stack: List[int] = []

        for i in range(n):
            while stack and nums[stack[-1]] >= nums[i]:
                stack.pop()
            left[i] = i + 1 if not stack else i - stack[-1]
            stack.append(i)

        stack.clear()

        for i in range(n - 1, -1, -1):
            while stack and nums[stack[-1]] > nums[i]:
                stack.pop()
            right[i] = n - i if not stack else stack[-1] - i
            stack.append(i)

        return sum(nums[i] * left[i] * right[i] for i in range(n))
