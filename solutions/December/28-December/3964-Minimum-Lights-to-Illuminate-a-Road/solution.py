"""
Problem: LeetCode 3964 - Minimum Lights to Illuminate a Road
Difficulty: Medium
Language: Python 3
Author: CodeByTushu
"""
from typing import List


class Solution:
    def minLights(self, lights: List[int]) -> int:
        n = len(lights)
        diff = [0] * (n + 1)

        for i, v in enumerate(lights):
            if v > 0:
                l = max(0, i - v)
                r = min(n - 1, i + v)
                diff[l] += 1
                diff[r + 1] -= 1

        covered = [False] * n
        run = 0
        for i in range(n):
            run += diff[i]
            covered[i] = run > 0

        count = 0
        i = 0
        while i < n:
            if covered[i]:
                i += 1
            else:
                count += 1
                i += 3

        return count
