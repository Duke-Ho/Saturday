#pragma once

#include <unordered_map>
#include <vector>

class Solution {
public:
    // Try every pair. O(n^2) time, O(1) extra space.
    std::vector<int> twoSumBruteForce(const std::vector<int>& nums, int target) {
        int n = static_cast<int>(nums.size());
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {  // j > i: never pair an element with itself
                if (nums[i] + nums[j] == target) {
                    return {i, j};
                }
            }
        }
        return {};
    }

    // One pass with a hash map. O(n) time, O(n) extra space.
    std::vector<int> twoSum(const std::vector<int>& nums, int target) {
        std::unordered_map<int, int> seen;  // value -> index where we saw it
        for (int i = 0; i < static_cast<int>(nums.size()); i++) {
            int need = target - nums[i];  // fits in int: |need| <= 2 * 10^9 < 2^31
            auto it = seen.find(need);
            // Look up BEFORE inserting nums[i], so it can't match itself.
            if (it != seen.end()) {
                return {it->second, i};
            }
            seen[nums[i]] = i;
        }
        return {};
    }
};
