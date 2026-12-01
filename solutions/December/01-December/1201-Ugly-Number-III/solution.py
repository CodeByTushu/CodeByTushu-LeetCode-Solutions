"""
Problem: LeetCode 1201 - Ugly Number III
Difficulty: Medium
Language: Python 3
Author: CodeByTushu
"""
import math


class Solution:
    def nthUglyNumber(self, n: int, a: int, b: int, c: int) -> int:
        def lcm(x: int, y: int) -> int:
            return x * y // math.gcd(x, y)

        ab = lcm(a, b)
        ac = lcm(a, c)
        bc = lcm(b, c)
        abc = lcm(ab, c)

        lo, hi = 1, 2_000_000_000
        while lo < hi:
            mid = lo + (hi - lo) // 2
            count = (
                mid // a + mid // b + mid // c
                - mid // ab - mid // ac - mid // bc
                + mid // abc
            )
            if count >= n:
                hi = mid
            else:
                lo = mid + 1
        return lo
