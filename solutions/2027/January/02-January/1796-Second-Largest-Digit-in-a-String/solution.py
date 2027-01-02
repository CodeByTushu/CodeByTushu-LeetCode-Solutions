"""
Problem: LeetCode 1796 - Second Largest Digit in a String
Difficulty: Easy
Language: Python 3
Author: CodeByTushu
"""


class Solution:
    def secondHighest(self, s: str) -> int:
        first, second = -1, -1

        for c in s:
            if c.isdigit():
                d = int(c)

                if d > first:
                    second = first
                    first = d
                elif second < d < first:
                    second = d

        return second
