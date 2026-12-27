"""
Problem: LeetCode 3842 - Toggle Light Bulbs
Difficulty: Easy
Language: Python 3
Author: CodeByTushu
"""
from typing import List


class Solution:
    def toggleLightBulbs(self, bulbs: List[int]) -> List[int]:
        on = [False] * 101

        for b in bulbs:
            on[b] = not on[b]

        return [i for i in range(1, 101) if on[i]]
