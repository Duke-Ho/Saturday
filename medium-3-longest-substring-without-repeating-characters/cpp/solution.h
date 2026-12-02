#pragma once

#include <algorithm>
#include <string>
#include <unordered_map>

class Solution {
public:
    int lengthOfLongestSubstring(const std::string& s) {
        // Last index where each character was seen.
        std::unordered_map<char, int> lastSeen;
        int left = 0;
        int best = 0;

        for (int right = 0; right < static_cast<int>(s.size()); right++) {
            char c = s[right];
            auto it = lastSeen.find(c);
            if (it != lastSeen.end()) {
                // max() keeps left from moving backward (see "abba").
                left = std::max(left, it->second + 1);
            }
            lastSeen[c] = right;
            best = std::max(best, right - left + 1);
        }

        return best;
    }
};
