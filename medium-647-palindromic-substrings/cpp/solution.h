#pragma once

#include <string>

class Solution {
public:
    int countSubstrings(const std::string& s) {
        int n = static_cast<int>(s.size());
        int count = 0;

        // 2n - 1 centers: n letters (odd length) and n - 1 gaps (even length).
        for (int center = 0; center < n; center++) {
            count += expand(s, center, center);     // odd:  "aba"
            count += expand(s, center, center + 1); // even: "abba"
        }

        return count;
    }

private:
    // Grow outward from [left, right] while the ends match.
    // Each successful step is one more palindrome with this center.
    int expand(const std::string& s, int left, int right) {
        int n = static_cast<int>(s.size());
        int found = 0;
        while (left >= 0 && right < n && s[left] == s[right]) {
            found++;
            left--;
            right++;
        }
        return found;
    }
};
