// Run: g++ -std=c++17 solution_test.cpp -o solution_test && ./solution_test
#include <iostream>
#include <string>
#include <utility>
#include <vector>

#include "solution.h"

int main() {
    std::vector<std::pair<std::string, int>> cases = {
        {"abcabcbb", 3},
        {"bbbbb", 1},
        {"pwwkew", 3},
        {"", 0},
        {" ", 1},
        {"abba", 2},
        {"abcdbef", 5},
        {"dvdf", 3},
    };

    int failures = 0;
    Solution solution;
    for (const auto& [text, expected] : cases) {
        int actual = solution.lengthOfLongestSubstring(text);
        if (actual == expected) {
            std::cout << "PASS \"" << text << "\" -> " << actual << "\n";
        } else {
            failures++;
            std::cout << "FAIL \"" << text << "\" expected=" << expected
                      << " actual=" << actual << "\n";
        }
    }

    if (failures > 0) {
        return 1;
    }
    std::cout << "All tests passed.\n";
    return 0;
}
