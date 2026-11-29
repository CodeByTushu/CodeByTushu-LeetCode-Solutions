/**
 * Problem: LeetCode 2076 - Process Restricted Friend Requests
 * Difficulty: Hard
 * Language: C++
 * Author: CodeByTushu
 */

#include <vector>

using namespace std;

class Solution {
private:
    vector<int> parent;

    int find(int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]]; // path compression
            x = parent[x];
        }
        return x;
    }

public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        parent.resize(n);
        for (int i = 0; i < n; i++) parent[i] = i;

        int m = requests.size();
        vector<bool> result(m, false);

        for (int i = 0; i < m; i++) {
            int pu = find(requests[i][0]);
            int pv = find(requests[i][1]);

            // If already in the same component, request succeeds automatically
            if (pu == pv) {
                result[i] = true;
                continue;
            }

            // Check if merging pu and pv violates any existing restriction
            bool ok = true;
            for (const auto& r : restrictions) {
                int px = find(r[0]);
                int py = find(r[1]);
                if ((px == pu && py == pv) || (px == pv && py == pu)) {
                    ok = false;
                    break;
                }
            }

            if (ok) {
                parent[pu] = pv; // merge components
                result[i] = true;
            }
        }

        return result;
    }
};
