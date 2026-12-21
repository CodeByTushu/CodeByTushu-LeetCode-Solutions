"""
Problem: LeetCode 2060 - Check if an Original String Exists Given Two Encoded Strings
Difficulty: Hard
Language: Python 3
Author: CodeByTushu
"""
class Solution:
    def possiblyEquals(self, s1: str, s2: str) -> bool:
        n, m = len(s1), len(s2)
        failed = set()

        def dfs(i: int, j: int, diff: int) -> bool:
            if i == n and j == m:
                return diff == 0

            state = (i, j, diff)
            if state in failed:
                return False

            res = False

            if i < n and s1[i].isdigit():
                num = 0
                k = i
                while k < n and s1[k].isdigit():
                    num = num * 10 + int(s1[k])
                    if dfs(k + 1, j, diff + num):
                        res = True
                        break
                    k += 1
            elif j < m and s2[j].isdigit():
                num = 0
                k = j
                while k < m and s2[k].isdigit():
                    num = num * 10 + int(s2[k])
                    if dfs(i, k + 1, diff - num):
                        res = True
                        break
                    k += 1
            elif diff == 0:
                if i < n and j < m and s1[i] == s2[j]:
                    res = dfs(i + 1, j + 1, 0)
            elif diff > 0:
                if j < m:
                    res = dfs(i, j + 1, diff - 1)
            else:
                if i < n:
                    res = dfs(i + 1, j, diff + 1)

            if not res:
                failed.add(state)
            return res

        return dfs(0, 0, 0)
