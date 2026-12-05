"""
Problem: LeetCode 3561 - Resulting String After Adjacent Removals
Difficulty: Medium
Language: Python 3
Author: CodeByTushu
"""
class Solution:
    def resultingString(self, s: str) -> str:
        stack = []
        for ch in s:
            if stack:
                diff = abs(ord(stack[-1]) - ord(ch))
                if diff == 1 or diff == 25:
                    stack.pop()
                    continue
            stack.append(ch)
        return "".join(stack)
