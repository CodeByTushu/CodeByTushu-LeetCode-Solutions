"""
Problem: LeetCode 2053 - Kth Distinct String in an Array
Difficulty: Easy
Language: Python 3
Author: CodeByTushu
"""
from collections import Counter
from typing import List


class Solution:
    def kthDistinct(self, arr: List[str], k: int) -> str:
        freq = Counter(arr)

        for s in arr:
            if freq[s] == 1:
                k -= 1
                if k == 0:
                    return s

        return ""
