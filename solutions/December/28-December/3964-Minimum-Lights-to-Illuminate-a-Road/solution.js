/**
 * Problem: LeetCode 3964 - Minimum Lights to Illuminate a Road
 * Difficulty: Medium
 * Language: JavaScript
 * Author: CodeByTushu
 */
/**
 * @param {number[]} lights
 * @return {number}
 */
var minLights = function(lights) {
    const n = lights.length;
    const diff = new Int32Array(n + 1);

    for (let i = 0; i < n; i++) {
        if (lights[i] > 0) {
            const l = Math.max(0, i - lights[i]);
            const r = Math.min(n - 1, i + lights[i]);
            diff[l]++;
            diff[r + 1]--;
        }
    }

    const covered = new Uint8Array(n);
    let run = 0;
    for (let i = 0; i < n; i++) {
        run += diff[i];
        covered[i] = run > 0 ? 1 : 0;
    }

    let count = 0;
    let i = 0;
    while (i < n) {
        if (covered[i]) {
            i++;
        } else {
            count++;
            i += 3;
        }
    }

    return count;
};
