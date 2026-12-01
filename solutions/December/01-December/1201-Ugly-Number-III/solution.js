/**
 * Problem: LeetCode 1201 - Ugly Number III
 * Difficulty: Medium
 * Language: JavaScript
 * Author: CodeByTushu
 */
/**
 * @param {number} n
 * @param {number} a
 * @param {number} b
 * @param {number} c
 * @return {number}
 */
var nthUglyNumber = function(n, a, b, c) {
    const gcd = (x, y) => (y === 0n ? x : gcd(y, x % y));
    const lcm = (x, y) => (x / gcd(x, y)) * y;

    const A = BigInt(a);
    const B = BigInt(b);
    const C = BigInt(c);
    const N = BigInt(n);

    const ab = lcm(A, B);
    const ac = lcm(A, C);
    const bc = lcm(B, C);
    const abc = lcm(ab, C);

    let lo = 1n;
    let hi = 2000000000n;

    while (lo < hi) {
        const mid = lo + (hi - lo) / 2n;
        const count = mid / A + mid / B + mid / C
                    - mid / ab - mid / ac - mid / bc
                    + mid / abc;
        if (count >= N) {
            hi = mid;
        } else {
            lo = mid + 1n;
        }
    }

    return Number(lo);
};
