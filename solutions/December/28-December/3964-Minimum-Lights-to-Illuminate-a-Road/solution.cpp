/**
 * Problem: LeetCode 3964 - Minimum Lights to Illuminate a Road
 * Difficulty: Medium
 * Language: C++
 * Author: CodeByTushu
 */
#include <vector>
#include <algorithm>
using namespace std;

class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = static_cast<int>(lights.size());
        vector<int> diff(n + 1, 0);

        for (int i = 0; i < n; i++) {
            if (lights[i] > 0) {
                int l = max(0, i - lights[i]);
                int r = min(n - 1, i + lights[i]);
                diff[l]++;
                diff[r + 1]--;
            }
        }

        vector<bool> covered(n, false);
        int run = 0;
        for (int i = 0; i < n; i++) {
            run += diff[i];
            covered[i] = (run > 0);
        }

        int count = 0;
        int i = 0;
        while (i < n) {
            if (covered[i]) {
                i++;
            } else {
                count++;
                i += 3;
            }
        }

        return count;
    }
};
