/**
 * Problem: LeetCode 2097 - Valid Arrangement of Pairs
 * Difficulty: Hard
 * Language: C++
 * Author: CodeByTushu
 */
#include <algorithm>
#include <unordered_map>
#include <vector>

using namespace std;

class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>> graph;
        unordered_map<int, int> outDeg, inDeg;
        graph.reserve(pairs.size());

        for (const auto& p : pairs) {
            graph[p[0]].push_back(p[1]);
            outDeg[p[0]]++;
            inDeg[p[1]]++;
        }

        int start = pairs[0][0];
        for (const auto& kv : outDeg) {
            if (kv.second - inDeg[kv.first] == 1) {
                start = kv.first;
                break;
            }
        }

        vector<int> path;
        path.reserve(pairs.size() + 1);
        vector<int> st;
        st.push_back(start);

        while (!st.empty()) {
            int u = st.back();
            auto it = graph.find(u);
            if (it != graph.end() && !it->second.empty()) {
                int v = it->second.back();
                it->second.pop_back();
                st.push_back(v);
            } else {
                path.push_back(u);
                st.pop_back();
            }
        }

        reverse(path.begin(), path.end());
        vector<vector<int>> res(pairs.size(), vector<int>(2));
        for (size_t i = 0; i < pairs.size(); i++) {
            res[i][0] = path[i];
            res[i][1] = path[i + 1];
        }
        return res;
    }
};
