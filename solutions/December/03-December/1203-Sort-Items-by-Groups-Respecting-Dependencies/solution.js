/**
 * Problem: LeetCode 1203 - Sort Items by Groups Respecting Dependencies
 * Difficulty: Hard
 * Language: JavaScript
 * Author: CodeByTushu
 */
/**
 * @param {number} n
 * @param {number} m
 * @param {number[]} group
 * @param {number[][]} beforeItems
 * @return {number[]}
 */
var sortItems = function(n, m, group, beforeItems) {
    let groupId = m;
    const grp = group.slice();
    for (let i = 0; i < n; i++) {
        if (grp[i] === -1) grp[i] = groupId++;
    }

    const itemGraph = Array.from({ length: n }, () => []);
    const groupGraph = Array.from({ length: groupId }, () => []);
    const itemIndeg = new Int32Array(n);
    const groupIndeg = new Int32Array(groupId);

    for (let i = 0; i < n; i++) {
        for (const prev of beforeItems[i]) {
            itemGraph[prev].push(i);
            itemIndeg[i]++;
            if (grp[prev] !== grp[i]) {
                groupGraph[grp[prev]].push(grp[i]);
                groupIndeg[grp[i]]++;
            }
        }
    }

    const topoSort = (graph, indeg, size) => {
        const q = [];
        for (let i = 0; i < size; i++) {
            if (indeg[i] === 0) q.push(i);
        }
        const order = [];
        let head = 0;
        while (head < q.length) {
            const u = q[head++];
            order.push(u);
            for (const v of graph[u]) {
                if (--indeg[v] === 0) q.push(v);
            }
        }
        return order.length === size ? order : [];
    };

    const itemOrder = topoSort(itemGraph, itemIndeg, n);
    const groupOrder = topoSort(groupGraph, groupIndeg, groupId);

    if (itemOrder.length === 0 || groupOrder.length === 0) return [];

    const byGroup = Array.from({ length: groupId }, () => []);
    for (const item of itemOrder) {
        byGroup[grp[item]].push(item);
    }

    const res = [];
    for (const g of groupOrder) {
        for (const item of byGroup[g]) res.push(item);
    }
    return res;
};
