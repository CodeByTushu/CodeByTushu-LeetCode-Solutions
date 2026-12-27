/**
 * Problem: LeetCode 3894 - Traffic Signal Color
 * Difficulty: Easy
 * Language: C++
 * Author: CodeByTushu
 */
#include <string>
using namespace std;

class Solution {
public:
    string trafficSignal(int timer) {
        if (timer == 0) return "Green";
        if (timer == 30) return "Orange";
        if (timer > 30 && timer <= 90) return "Red";
        return "Invalid";
    }
};
