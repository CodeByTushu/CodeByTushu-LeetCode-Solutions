/**
 * Problem: LeetCode 1791 - Find Center of Star Graph
 * Difficulty: Easy
 * Language: JavaScript
 * Author: CodeByTushu
 */
/**
 * @param {number[][]} edges
 * @return {number}
 */
var findCenter = function(edges) {
    const [a, b] = edges[0];

    if (a === edges[1][0] || a === edges[1][1]) return a;
    return b;
};
