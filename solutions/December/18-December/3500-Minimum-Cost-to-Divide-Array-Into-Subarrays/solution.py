"""
Problem: LeetCode 3500 - Minimum Cost to Divide Array Into Subarrays
Difficulty: Hard
Language: Python 3
Author: CodeByTushu
"""
from typing import List


class Solution:
    def minimumCost(self, nums: List[int], cost: List[int], k: int) -> int:
        n = len(nums)
        P = [0] * (n + 1)
        C = [0] * (n + 1)

        for i in range(n):
            P[i + 1] = P[i] + nums[i]
            C[i + 1] = C[i] + cost[i]

        INF = 10**18
        dp = [INF] * (n + 1)
        dp[n] = 0

        for j in range(n - 1, -1, -1):
            suffix_cost = k * (C[n] - C[j])
            for r in range(j + 1, n + 1):
                cur = P[r] * (C[r] - C[j]) + suffix_cost + dp[r]
                if cur < dp[j]:
                    dp[j] = cur

        return dp[0]
