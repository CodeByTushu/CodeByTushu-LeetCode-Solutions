"""
Problem: LeetCode 3983 - Subsequence After One Replacement
Difficulty: Medium
Language: Python 3
Author: CodeByTushu
"""
class Solution:
    def canMakeSubsequence(self, s: str, t: str) -> bool:
        n, m = len(s), len(t)
        if n > m:
            return False

        pre = [0] * (n + 1)
        for i in range(n):
            if pre[i] > m:
                pre[i + 1] = m + 1
                continue
            j = pre[i]
            while j < m and t[j] != s[i]:
                j += 1
            pre[i + 1] = j + 1 if j < m else m + 1

        if pre[n] <= m:
            return True

        suf = [0] * (n + 1)
        suf[n] = m
        for i in range(n - 1, -1, -1):
            if suf[i + 1] < 0:
                suf[i] = -1
                continue
            j = suf[i + 1] - 1
            while j >= 0 and t[j] != s[i]:
                j -= 1
            suf[i] = j

        for i in range(n):
            if pre[i] > m:
                break
            if suf[i + 1] < 0:
                continue
            if pre[i] < suf[i + 1]:
                return True

        return False
