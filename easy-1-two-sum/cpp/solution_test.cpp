// Run: g++ -std=c++17 solution_test.cpp -o solution_test && ./solution_test
#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

#include "solution.h"

struct Case {
    std::vector<int> nums;
    int target;
    std::vector<int> expected;
};

static std::string show(const std::vector<int>& v) {
    std::string out = "[";
    for (size_t i = 0; i < v.size(); i++) {
        if (i > 0) out += ",";
        out += std::to_string(v[i]);
    }
    return out + "]";
}

static int failures = 0;

static void report(const std::string& name, const Case& c, std::vector<int> actual) {
    std::sort(actual.begin(), actual.end());
    std::string input = show(c.nums) + ", target=" + std::to_string(c.target);
    if (actual == c.expected) {
        std::cout << "PASS " << name << " " << input << " -> " << show(actual) << "\n";
    } else {
        failures++;
        std::cout << "FAIL " << name << " " << input << " expected=" << show(c.expected)
                  << " actual=" << show(actual) << "\n";
    }
}

int main() {
    std::vector<Case> cases = {
        {{2, 7, 11, 15}, 9, {0, 1}},
        {{3, 2, 4}, 6, {1, 2}},
        {{3, 3}, 6, {0, 1}},
        {{-3, 4, 3, 90}, 0, {0, 2}},
        {{0, 4, 3, 0}, 0, {0, 3}},
        {{1, 5, 9, 2}, 11, {2, 3}},
        {{350, 475, 950, 1100, 775}, 1250, {1, 4}},
        {{1000000000, -1000000000, 7}, 0, {0, 1}},
    };

    Solution solution;
    for (const auto& c : cases) {
        report("bruteForce  ", c, solution.twoSumBruteForce(c.nums, c.target));
        report("twoPassMap  ", c, solution.twoSumTwoPass(c.nums, c.target));
        report("onePassMap  ", c, solution.twoSum(c.nums, c.target));
        report("twoPointers ", c, solution.twoSumTwoPointers(c.nums, c.target));
        report("binarySearch", c, solution.twoSumBinarySearch(c.nums, c.target));
    }

    if (failures > 0) {
        return 1;
    }
    std::cout << "All tests passed.\n";
    return 0;
}
