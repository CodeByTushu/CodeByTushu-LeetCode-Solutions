"""
Problem: LeetCode 2076 - Process Restricted Friend Requests
Difficulty: Hard
Language: Python 3
Author: CodeByTushu
"""

class Solution:
    def friendRequests(self, n: int, restrictions: list[list[int]], requests: list[list[int]]) -> list[bool]:
        parent = list(range(n))

        def find(x: int) -> int:
            while parent[x] != x:
                parent[x] = parent[parent[x]]  # path compression
                x = parent[x]
            return x

        result = []
        for u, v in requests:
            pu = find(u)
            pv = find(v)

            # Already in the same group -> request is already satisfied
            if pu == pv:
                result.append(True)
                continue

            # Verify if merging components pu and pv violates any restriction
            ok = True
            for x, y in restrictions:
                px = find(x)
                py = find(y)
                if (px == pu and py == pv) or (px == pv and py == pu):
                    ok = False
                    break

            if ok:
                parent[pu] = pv  # merge components
                result.append(True)
            else:
                result.append(False)

        return result
