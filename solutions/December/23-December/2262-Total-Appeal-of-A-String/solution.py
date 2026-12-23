"""
Problem: LeetCode 2262 - Total Appeal of A String
Difficulty: Hard
Language: Python 3
Author: CodeByTushu
"""
class Solution:
    def appealSum(self, s: str) -> int:
        n = len(s)
        last = [-1] * 26
        ans = 0

        for i, ch in enumerate(s):
            c = ord(ch) - ord('a')
            ans += (i - last[c]) * (n - i)
            last[c] = i

        return ans
