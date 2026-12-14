"""
Problem: LeetCode 2088 - Count Fertile Pyramids in a Land
Difficulty: Hard
Language: Python 3
Author: CodeByTushu
"""
from typing import List


class Solution:
    def countPyramids(self, grid: List[List[int]]) -> int:
        def count(bottom_up: bool) -> int:
            m, n = len(grid), len(grid[0])
            prev = [0] * (n + 2)
            total = 0

            for k in range(m):
                i = m - 1 - k if bottom_up else k
                curr = [0] * (n + 2)

                for j in range(n):
                    if grid[i][j] == 1:
                        curr[j + 1] = 1 + min(prev[j + 1], prev[j], prev[j + 2])
                        total += curr[j + 1] - 1
                prev = curr

            return total

        return count(False) + count(True)
