/**
 * Problem: LeetCode 3983 - Subsequence After One Replacement
 * Difficulty: Medium
 * Language: C++
 * Author: CodeByTushu
 */
#include <string>
#include <vector>
using namespace std;

class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = static_cast<int>(s.size());
        int m = static_cast<int>(t.size());
        if (n > m) return false;

        vector<int> pre(n + 1, 0);
        for (int i = 0; i < n; i++) {
            if (pre[i] > m) {
                pre[i + 1] = m + 1;
                continue;
            }
            int j = pre[i];
            while (j < m && t[j] != s[i]) j++;
            pre[i + 1] = (j < m) ? j + 1 : m + 1;
        }

        if (pre[n] <= m) return true;

        vector<int> suf(n + 1, 0);
        suf[n] = m;
        for (int i = n - 1; i >= 0; i--) {
            if (suf[i + 1] < 0) {
                suf[i] = -1;
                continue;
            }
            int j = suf[i + 1] - 1;
            while (j >= 0 && t[j] != s[i]) j--;
            suf[i] = j;
        }

        for (int i = 0; i < n; i++) {
            if (pre[i] > m) break;
            if (suf[i + 1] < 0) continue;
            if (pre[i] < suf[i + 1]) return true;
        }

        return false;
    }
};
