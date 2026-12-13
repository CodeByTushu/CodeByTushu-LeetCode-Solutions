"""
Problem: LeetCode 3732 - Maximum Product of Three Elements After One Replacement
Difficulty: Medium
Language: Python 3
Author: CodeByTushu
"""
from typing import List


class Solution:
    def maxProduct(self, nums: List[int]) -> int:
        first = 0
        second = 0

        for num in nums:
            x = abs(num)
            if x > first:
                second = first
                first = x
            elif x > second:
                second = x

        return first * second * 100000
