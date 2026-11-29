/**
 * Problem: LeetCode 2076 - Process Restricted Friend Requests
 * Difficulty: Hard
 * Language: JavaScript
 * Author: CodeByTushu
 */

/**
 * @param {number} n
 * @param {number[][]} restrictions
 * @param {number[][]} requests
 * @return {boolean[]}
 */
var friendRequests = function(n, restrictions, requests) {
    const parent = new Int32Array(n);
    for (let i = 0; i < n; i++) parent[i] = i;

    function find(x) {
        while (parent[x] !== x) {
            parent[x] = parent[parent[x]]; // path compression
            x = parent[x];
        }
        return x;
    }

    const m = requests.length;
    const result = new Array(m).fill(false);

    for (let i = 0; i < m; i++) {
        const pu = find(requests[i][0]);
        const pv = find(requests[i][1]);

        // If already in the same friend circle, request is valid
        if (pu === pv) {
            result[i] = true;
            continue;
        }

        // Verify that merging pu and pv does not violate any restriction
        let ok = true;
        for (let j = 0; j < restrictions.length; j++) {
            const px = find(restrictions[j][0]);
            const py = find(restrictions[j][1]);
            if ((px === pu && py === pv) || (px === pv && py === pu)) {
                ok = false;
                break;
            }
        }

        if (ok) {
            parent[pu] = pv; // merge groups
            result[i] = true;
        }
    }

    return result;
};
