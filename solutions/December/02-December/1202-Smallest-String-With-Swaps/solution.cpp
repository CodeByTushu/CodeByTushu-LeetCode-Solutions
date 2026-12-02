/**
 * Problem: LeetCode 1202 - Smallest String With Swaps
 * Difficulty: Medium
 * Language: C++
 * Author: CodeByTushu
 */
#include <string>
#include <vector>

using namespace std;

class Solution {
private:
    vector<int> parent;

    int find(int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    }

public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = static_cast<int>(s.size());
        parent.resize(n);
        for (int i = 0; i < n; i++) parent[i] = i;

        for (const auto& p : pairs) {
            int a = find(p[0]);
            int b = find(p[1]);
            if (a != b) parent[a] = b;
        }

        vector<vector<int>> freq(n);
        for (int i = 0; i < n; i++) {
            int root = find(i);
            if (freq[root].empty()) freq[root].assign(26, 0);
            freq[root][s[i] - 'a']++;
        }

        vector<int> ptr(n, 0);
        string res(n, ' ');
        for (int i = 0; i < n; i++) {
            int root = find(i);
            int c = ptr[root];
            while (freq[root][c] == 0) c++;
            res[i] = static_cast<char>('a' + c);
            freq[root][c]--;
            ptr[root] = c;
        }

        return res;
    }
};
