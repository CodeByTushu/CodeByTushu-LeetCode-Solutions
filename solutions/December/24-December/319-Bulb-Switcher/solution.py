"""
Problem: LeetCode 319 - Bulb Switcher
Difficulty: Medium
Language: Python 3
Author: CodeByTushu
"""
import math


class Solution:
    def bulbSwitch(self, n: int) -> int:
        return math.isqrt(n)
