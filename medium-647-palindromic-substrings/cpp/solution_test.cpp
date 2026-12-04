// Run: g++ -std=c++17 solution_test.cpp -o solution_test && ./solution_test
#include <iostream>
#include <string>
#include <utility>
#include <vector>

#include "solution.h"

int main() {
    std::vector<std::pair<std::string, int>> cases = {
        {"abc", 3},
        {"aaa", 6},
        {"a", 1},
        {"ab", 2},
        {"aa", 3},
        {"abba", 6},
        {"aba", 4},
        {"racecar", 10},
        {"aaaaa", 15},
        {"abacdfgdcaba", 14},
    };

    int failures = 0;
    Solution solution;
    for (const auto& [text, expected] : cases) {
        int actual = solution.countSubstrings(text);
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
