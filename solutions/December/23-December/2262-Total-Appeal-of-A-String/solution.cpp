/**
 * Problem: LeetCode 2262 - Total Appeal of A String
 * Difficulty: Hard
 * Language: C++
 * Author: CodeByTushu
 */
#include <string>
#include <array>
using namespace std;

class Solution {
public:
    long long appealSum(string s) {
        int n = static_cast<int>(s.size());
        array<int, 26> last;
        last.fill(-1);

        long long ans = 0;
        for (int i = 0; i < n; i++) {
            int c = s[i] - 'a';
            ans += static_cast<long long>(i - last[c]) * (n - i);
            last[c] = i;
        }

        return ans;
    }
};
