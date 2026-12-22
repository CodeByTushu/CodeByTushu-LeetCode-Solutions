"""
Problem: LeetCode 3545 - Minimum Deletions for At Most K Distinct Characters
Difficulty: Easy
Language: Python 3
Author: CodeByTushu
"""
class Solution:
    def minDeletion(self, s: str, k: int) -> int:
        freq = [0] * 26
        for ch in s:
            freq[ord(ch) - ord('a')] += 1

        # collect frequencies of present characters only
        present = sorted(f for f in freq if f > 0)

        remove_count = len(present) - k
        if remove_count <= 0:
            return 0

        return sum(present[:remove_count])
