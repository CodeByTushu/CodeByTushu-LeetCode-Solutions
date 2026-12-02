"""
Problem: LeetCode 1202 - Smallest String With Swaps
Difficulty: Medium
Language: Python 3
Author: CodeByTushu
"""
class Solution:
    def smallestStringWithSwaps(self, s: str, pairs: list[list[int]]) -> str:
        n = len(s)
        parent = list(range(n))

        def find(x: int) -> int:
            while parent[x] != x:
                parent[x] = parent[parent[x]]
                x = parent[x]
            return x

        for u, v in pairs:
            ru, rv = find(u), find(v)
            if ru != rv:
                parent[ru] = rv

        freq = {}
        for i, ch in enumerate(s):
            root = find(i)
            if root not in freq:
                freq[root] = [0] * 26
            freq[root][ord(ch) - 97] += 1

        ptr = {}
        res = []
        for i in range(n):
            root = find(i)
            c = ptr.get(root, 0)
            counts = freq[root]
            while counts[c] == 0:
                c += 1
            res.append(chr(97 + c))
            counts[c] -= 1
            ptr[root] = c

        return "".join(res)
