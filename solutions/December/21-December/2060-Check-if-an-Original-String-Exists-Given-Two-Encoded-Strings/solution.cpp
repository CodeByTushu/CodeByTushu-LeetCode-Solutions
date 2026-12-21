/**
 * Problem: LeetCode 2060 - Check if an Original String Exists Given Two Encoded Strings
 * Difficulty: Hard
 * Language: C++
 * Author: CodeByTushu
 */
#include <string>
#include <unordered_set>
#include <cctype>
using namespace std;

class Solution {
public:
    bool possiblyEquals(string s1, string s2) {
        a = move(s1);
        b = move(s2);
        n = static_cast<int>(a.size());
        m = static_cast<int>(b.size());
        failed.clear();
        return dfs(0, 0, 0);
    }

private:
    string a, b;
    int n, m;
    unordered_set<long long> failed;

    bool dfs(int i, int j, int diff) {
        if (i == n && j == m) return diff == 0;

        long long key = (static_cast<long long>(i) * 41 + j) * 40001LL + (diff + 20000);
        if (failed.count(key)) return false;

        bool res = false;

        if (i < n && isdigit(static_cast<unsigned char>(a[i]))) {
            int num = 0;
            for (int k = i; k < n && isdigit(static_cast<unsigned char>(a[k])); k++) {
                num = num * 10 + (a[k] - '0');
                if (dfs(k + 1, j, diff + num)) {
                    res = true;
                    break;
                }
            }
        } else if (j < m && isdigit(static_cast<unsigned char>(b[j]))) {
            int num = 0;
            for (int k = j; k < m && isdigit(static_cast<unsigned char>(b[k])); k++) {
                num = num * 10 + (b[k] - '0');
                if (dfs(i, k + 1, diff - num)) {
                    res = true;
                    break;
                }
            }
        } else if (diff == 0) {
            if (i < n && j < m && a[i] == b[j]) {
                res = dfs(i + 1, j + 1, 0);
            }
        } else if (diff > 0) {
            if (j < m) res = dfs(i, j + 1, diff - 1);
        } else {
            if (i < n) res = dfs(i + 1, j, diff + 1);
        }

        if (!res) failed.insert(key);
        return res;
    }
};
