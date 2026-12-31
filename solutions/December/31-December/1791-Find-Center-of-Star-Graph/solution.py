"""
Problem: LeetCode 1791 - Find Center of Star Graph
Difficulty: Easy
Language: Python 3
Author: CodeByTushu
"""
from typing import List


class Solution:
    def findCenter(self, edges: List[List[int]]) -> int:
        a, b = edges[0]

        if a == edges[1][0] or a == edges[1][1]:
            return a
        return b
