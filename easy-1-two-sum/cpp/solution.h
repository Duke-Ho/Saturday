#pragma once

#include <algorithm>
#include <unordered_map>
#include <utility>
#include <vector>

class Solution {
public:
    /*
     * 1. Brute force: check every pair.
     *
     * Idea: the answer is some pair (i, j). There are only n*(n-1)/2 pairs,
     * so try them all. Starting j at i + 1 means we never pair an element
     * with itself and never test the same pair twice.
     *
     * Time O(n^2), extra space O(1).
     */
    std::vector<int> twoSumBruteForce(const std::vector<int>& nums, int target) {
        int n = static_cast<int>(nums.size());
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                if (nums[i] + nums[j] == target) {
                    return {i, j};
                }
            }
        }
        return {};
    }

    /*
     * 2. Two-pass hash map.
     *
     * Idea: for each x, its only possible partner is target - x (the
     * "complement"). Brute force is slow because finding the complement is
     * a linear scan. Pass 1 builds a map value -> index so pass 2 can find
     * any complement in O(1).
     *
     * Catch: the map also contains x itself, so when x == target - x we
     * must make sure the index we find is a *different* element. With
     * duplicates ([3, 3]) the map keeps the last index, so the first 3
     * still finds the second one.
     *
     * Time O(n), extra space O(n).
     */
    std::vector<int> twoSumTwoPass(const std::vector<int>& nums, int target) {
        int n = static_cast<int>(nums.size());
        std::unordered_map<int, int> indexOf;
        for (int i = 0; i < n; i++) {
            indexOf[nums[i]] = i;  // later duplicates overwrite earlier ones
        }
        for (int i = 0; i < n; i++) {
            auto it = indexOf.find(target - nums[i]);
            if (it != indexOf.end() && it->second != i) {  // != i: don't use nums[i] twice
                return {i, it->second};
            }
        }
        return {};
    }

    /*
     * 3. One-pass hash map (the standard answer).
     *
     * Idea: same complement lookup, but merge the two passes. While walking,
     * the map only holds numbers *before* i. When we reach the second
     * element of the answer pair, the first one is already in the map, so
     * one pass is enough.
     *
     * Looking up BEFORE inserting nums[i] is what stops it from matching
     * itself, so no != i check is needed.
     *
     * Note: |target - nums[i]| <= 2 * 10^9 < 2^31, so int never overflows here.
     *
     * Time O(n), extra space O(n).
     */
    std::vector<int> twoSum(const std::vector<int>& nums, int target) {
        std::unordered_map<int, int> seen;  // value -> index where we saw it
        for (int i = 0; i < static_cast<int>(nums.size()); i++) {
            int need = target - nums[i];
            auto it = seen.find(need);
            if (it != seen.end()) {
                return {it->second, i};
            }
            seen[nums[i]] = i;
        }
        return {};
    }

    /*
     * 4. Sort + two pointers.
     *
     * Idea: in a sorted list, the sum of the two ends tells us which way to
     * move. Put left at the smallest value and right at the largest:
     *   - sum too small -> the smallest value can't be in the answer with
     *     ANY remaining number (right is already the biggest), so left++
     *   - sum too big   -> the biggest value can't be in the answer, so right--
     * Each step safely throws away one number, so we never skip the answer.
     *
     * If the input were already sorted (LeetCode 167), this would be
     * O(n) time and O(1) space.
     *
     * Time O(n log n) for the sort, extra space O(n) for the pairs.
     */
    std::vector<int> twoSumTwoPointers(const std::vector<int>& nums, int target) {
        std::vector<std::pair<int, int>> pairs = sortedWithIndex(nums);
        int left = 0;
        int right = static_cast<int>(pairs.size()) - 1;
        while (left < right) {
            int sum = pairs[left].first + pairs[right].first;
            if (sum == target) {
                return {pairs[left].second, pairs[right].second};
            }
            if (sum < target) {
                left++;   // need a bigger sum
            } else {
                right--;  // need a smaller sum
            }
        }
        return {};
    }

    /*
     * 5. Sort + binary search.
     *
     * Idea: brute force's inner loop asks "is target - x anywhere to my
     * right?". On a sorted list that question can be answered with binary
     * search in O(log n) instead of a linear scan.
     *
     * Searching only to the RIGHT of i (lo = i + 1) means x never matches
     * itself, and duplicates like [3, 3] still work.
     *
     * Time O(n log n), extra space O(n) for the pairs.
     */
    std::vector<int> twoSumBinarySearch(const std::vector<int>& nums, int target) {
        std::vector<std::pair<int, int>> pairs = sortedWithIndex(nums);
        int n = static_cast<int>(pairs.size());
        for (int i = 0; i < n; i++) {
            int need = target - pairs[i].first;
            int lo = i + 1;
            int hi = n - 1;
            while (lo <= hi) {
                int mid = lo + (hi - lo) / 2;
                if (pairs[mid].first == need) {
                    return {pairs[i].second, pairs[mid].second};
                }
                if (pairs[mid].first < need) {
                    lo = mid + 1;
                } else {
                    hi = mid - 1;
                }
            }
        }
        return {};
    }

private:
    // (value, original index) pairs sorted by value. Sorting loses positions,
    // so we carry each value's index along with it.
    static std::vector<std::pair<int, int>> sortedWithIndex(const std::vector<int>& nums) {
        std::vector<std::pair<int, int>> pairs;
        pairs.reserve(nums.size());
        for (int i = 0; i < static_cast<int>(nums.size()); i++) {
            pairs.push_back({nums[i], i});
        }
        std::sort(pairs.begin(), pairs.end());
        return pairs;
    }
};
