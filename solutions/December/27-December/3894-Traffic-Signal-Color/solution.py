"""
Problem: LeetCode 3894 - Traffic Signal Color
Difficulty: Easy
Language: Python 3
Author: CodeByTushu
"""
class Solution:
    def trafficSignal(self, timer: int) -> str:
        if timer == 0:
            return "Green"
        if timer == 30:
            return "Orange"
        if 30 < timer <= 90:
            return "Red"
        return "Invalid"
