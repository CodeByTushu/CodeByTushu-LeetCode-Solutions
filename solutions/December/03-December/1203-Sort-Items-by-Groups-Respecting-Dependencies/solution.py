"""
Problem: LeetCode 1203 - Sort Items by Groups Respecting Dependencies
Difficulty: Hard
Language: Python 3
Author: CodeByTushu
"""
from collections import deque


class Solution:
    def sortItems(
        self, n: int, m: int, group: list[int], beforeItems: list[list[int]]
    ) -> list[int]:
        group_id = m
        grp = list(group)
        for i in range(n):
            if grp[i] == -1:
                grp[i] = group_id
                group_id += 1

        item_graph = [[] for _ in range(n)]
        group_graph = [[] for _ in range(group_id)]
        item_indeg = [0] * n
        group_indeg = [0] * group_id

        for i in range(n):
            for prev in beforeItems[i]:
                item_graph[prev].append(i)
                item_indeg[i] += 1
                if grp[prev] != grp[i]:
                    group_graph[grp[prev]].append(grp[i])
                    group_indeg[grp[i]] += 1

        def topo_sort(graph: list[list[int]], indeg: list[int], size: int) -> list[int]:
            q = deque(i for i in range(size) if indeg[i] == 0)
            order = []
            while q:
                u = q.popleft()
                order.append(u)
                for v in graph[u]:
                    indeg[v] -= 1
                    if indeg[v] == 0:
                        q.append(v)
            return order if len(order) == size else []

        item_order = topo_sort(item_graph, item_indeg, n)
        group_order = topo_sort(group_graph, group_indeg, group_id)

        if not item_order or not group_order:
            return []

        by_group = [[] for _ in range(group_id)]
        for item in item_order:
            by_group[grp[item]].append(item)

        res = []
        for g in group_order:
            res.extend(by_group[g])
        return res
