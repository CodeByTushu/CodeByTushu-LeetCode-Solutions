"""
Problem: LeetCode 1961 - Check If String Is a Prefix of Array
Difficulty: Easy
Language: Python 3
Author: CodeByTushu
"""
from typing import List


class Solution:
    def isPrefixString(self, s: str, words: List[str]) -> bool:
        parts = []
        total_len = 0
        target_len = len(s)

        for word in words:
            parts.append(word)
            total_len += len(word)

            if total_len > target_len:
                return False
            if total_len == target_len:
                return "".join(parts) == s

        return False
