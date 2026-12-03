/**
 * Problem: LeetCode 1203 - Sort Items by Groups Respecting Dependencies
 * Difficulty: Hard
 * Language: C++
 * Author: CodeByTushu
 */
#include <queue>
#include <vector>

using namespace std;

class Solution {
private:
    vector<int> topoSort(const vector<vector<int>>& graph, vector<int>& indeg, int size) {
        queue<int> q;
        for (int i = 0; i < size; i++) {
            if (indeg[i] == 0) q.push(i);
        }

        vector<int> order;
        order.reserve(size);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            order.push_back(u);
            for (int v : graph[u]) {
                if (--indeg[v] == 0) q.push(v);
            }
        }
        return static_cast<int>(order.size()) == size ? order : vector<int>{};
    }

public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        int groupId = m;
        for (int i = 0; i < n; i++) {
            if (group[i] == -1) group[i] = groupId++;
        }

        vector<vector<int>> itemGraph(n);
        vector<vector<int>> groupGraph(groupId);
        vector<int> itemIndeg(n, 0);
        vector<int> groupIndeg(groupId, 0);

        for (int i = 0; i < n; i++) {
            for (int prev : beforeItems[i]) {
                itemGraph[prev].push_back(i);
                itemIndeg[i]++;
                if (group[prev] != group[i]) {
                    groupGraph[group[prev]].push_back(group[i]);
                    groupIndeg[group[i]]++;
                }
            }
        }

        vector<int> itemOrder = topoSort(itemGraph, itemIndeg, n);
        vector<int> groupOrder = topoSort(groupGraph, groupIndeg, groupId);

        if (itemOrder.empty() || groupOrder.empty()) return {};

        vector<vector<int>> byGroup(groupId);
        for (int item : itemOrder) {
            byGroup[group[item]].push_back(item);
        }

        vector<int> res;
        res.reserve(n);
        for (int g : groupOrder) {
            for (int item : byGroup[g]) res.push_back(item);
        }
        return res;
    }
};
