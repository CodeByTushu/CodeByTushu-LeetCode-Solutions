"""
Problem: LeetCode 3530 - Maximum Profit from Valid Topological Order in DAG
Difficulty: Hard
Language: Python 3
Author: CodeByTushu
"""
from typing import List


class Solution:
    def maxProfit(self, n: int, edges: List[List[int]], score: List[int]) -> int:
        pre = [0] * n
        for u, v in edges:
            pre[v] |= (1 << u)

        full = 1 << n
        dp = [-1] * full
        dp[0] = 0

        for mask in range(full):
            cur = dp[mask]
            if cur < 0:
                continue

            pos = mask.bit_count() + 1

            for v in range(n):
                bit = 1 << v
                if mask & bit:
                    continue
                if (pre[v] & mask) != pre[v]:
                    continue

                nxt = mask | bit
                val = cur + score[v] * pos
                if val > dp[nxt]:
                    dp[nxt] = val

        return dp[full - 1]
