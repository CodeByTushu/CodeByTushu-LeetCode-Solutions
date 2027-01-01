/**
 * Problem: LeetCode 278 - First Bad Version
 * Difficulty: Easy
 * Language: Java
 * Author: CodeByTushu
 */
/* The isBadVersion API is defined in the parent class VersionControl.
      boolean isBadVersion(int version); */

public class Solution extends VersionControl {
    public int firstBadVersion(int n) {
        int left = 1, right = n;

        while (left < right) {
            int mid = left + (right - left) / 2;

            if (isBadVersion(mid)) {
                right = mid;       // mid bad hai, pehla bad mid ya usse pehle hai
            } else {
                left = mid + 1;    // mid good hai, pehla bad iske baad hai
            }
        }

        return left;
    }
}
