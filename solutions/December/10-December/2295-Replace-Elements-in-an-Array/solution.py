"""
Problem: LeetCode 2295 - Replace Elements in an Array
Difficulty: Medium
Language: Python 3
Author: CodeByTushu
"""
from typing import List


class Solution:
    def arrayChange(self, nums: List[int], operations: List[List[int]]) -> List[int]:
        pos = {val: idx for idx, val in enumerate(nums)}

        for old_val, new_val in operations:
            idx = pos.pop(old_val)
            nums[idx] = new_val
            pos[new_val] = idx

        return nums
