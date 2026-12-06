/**
 * Problem: LeetCode 2097 - Valid Arrangement of Pairs
 * Difficulty: Hard
 * Language: JavaScript
 * Author: CodeByTushu
 */
/**
 * @param {number[][]} pairs
 * @return {number[][]}
 */
var validArrangement = function(pairs) {
    const graph = new Map();
    const outDeg = new Map();
    const inDeg = new Map();

    for (const [u, v] of pairs) {
        if (!graph.has(u)) graph.set(u, []);
        graph.get(u).push(v);
        outDeg.set(u, (outDeg.get(u) || 0) + 1);
        inDeg.set(v, (inDeg.get(v) || 0) + 1);
    }

    let start = pairs[0][0];
    for (const [node, od] of outDeg.entries()) {
        if (od - (inDeg.get(node) || 0) === 1) {
            start = node;
            break;
        }
    }

    const path = [];
    const stack = [start];
    while (stack.length > 0) {
        const u = stack[stack.length - 1];
        const edges = graph.get(u);
        if (edges && edges.length > 0) {
            stack.push(edges.pop());
        } else {
            path.push(stack.pop());
        }
    }

    path.reverse();
    const res = new Array(pairs.length);
    for (let i = 0; i < pairs.length; i++) {
        res[i] = [path[i], path[i + 1]];
    }
    return res;
};
