"""
Problem: LeetCode 2301 - Match Substring After Replacement
Difficulty: Hard
Language: Python 3
Author: CodeByTushu
"""
from typing import List


class Solution:
    def matchReplacement(self, s: str, sub: str, mappings: List[List[str]]) -> bool:
        can = [[False] * 128 for _ in range(128)]
        for old_ch, new_ch in mappings:
            can[ord(old_ch)][ord(new_ch)] = True

        n = len(s)
        k = len(sub)

        for i in range(n - k + 1):
            match = True
            for j in range(k):
                a = sub[j]
                b = s[i + j]
                if a != b and not can[ord(a)][ord(b)]:
                    match = False
                    break
            if match:
                return True

        return False
