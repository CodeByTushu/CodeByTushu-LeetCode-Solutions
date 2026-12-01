/**
 * Problem: LeetCode 1201 - Ugly Number III
 * Difficulty: Medium
 * Language: Java
 * Author: CodeByTushu
 */
class Solution {
    public int nthUglyNumber(int n, int a, int b, int c) {
        long A = a, B = b, C = c;

        long ab = lcm(A, B);
        long ac = lcm(A, C);
        long bc = lcm(B, C);
        long abc = lcm(ab, C);

        long lo = 1, hi = 2_000_000_000L;

        while (lo < hi) {
            long mid = lo + (hi - lo) / 2;

            // mid tak kitne ugly numbers hain (inclusion-exclusion)
            long count = mid / A + mid / B + mid / C
                       - mid / ab - mid / ac - mid / bc
                       + mid / abc;

            if (count >= n) hi = mid;
            else lo = mid + 1;
        }

        return (int) lo;
    }

    private long gcd(long x, long y) {
        return y == 0 ? x : gcd(y, x % y);
    }

    private long lcm(long x, long y) {
        return x / gcd(x, y) * y;
    }
}
