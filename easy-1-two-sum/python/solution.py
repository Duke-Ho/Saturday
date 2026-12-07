from typing import List


class Solution:
    # ------------------------------------------------------------------
    # 1. Brute force: check every pair.
    #
    # Idea: the answer is some pair (i, j). There are only n*(n-1)/2 pairs,
    # so try them all. Starting j at i + 1 means we never pair an element
    # with itself and never test the same pair twice.
    #
    # Time O(n^2), extra space O(1).
    # ------------------------------------------------------------------
    def twoSumBruteForce(self, nums: List[int], target: int) -> List[int]:
        n = len(nums)
        for i in range(n):
            for j in range(i + 1, n):
                if nums[i] + nums[j] == target:
                    return [i, j]
        return []

    # ------------------------------------------------------------------
    # 2. Two-pass hash map.
    #
    # Idea: for each x, its only possible partner is target - x (the
    # "complement"). Brute force is slow because finding the complement is
    # a linear scan. Pass 1 builds a map value -> index so pass 2 can find
    # any complement in O(1).
    #
    # Catch: the map also contains x itself, so when x == target - x we
    # must make sure the index we find is a *different* element. With
    # duplicates ([3, 3]) the map keeps the last index, so the first 3
    # still finds the second one.
    #
    # Time O(n), extra space O(n).
    # ------------------------------------------------------------------
    def twoSumTwoPass(self, nums: List[int], target: int) -> List[int]:
        index_of = {}
        for i, x in enumerate(nums):
            index_of[x] = i  # later duplicates overwrite earlier ones
        for i, x in enumerate(nums):
            j = index_of.get(target - x)
            if j is not None and j != i:  # j != i: don't use x twice
                return [i, j]
        return []

    # ------------------------------------------------------------------
    # 3. One-pass hash map (the standard answer).
    #
    # Idea: same complement lookup, but merge the two passes. While walking,
    # the map only holds numbers *before* i. When we reach the second
    # element of the answer pair, the first one is already in the map, so
    # one pass is enough.
    #
    # Looking up BEFORE inserting x is what stops x from matching itself,
    # so no j != i check is needed.
    #
    # Time O(n), extra space O(n).
    # ------------------------------------------------------------------
    def twoSum(self, nums: List[int], target: int) -> List[int]:
        seen = {}  # value -> index where we saw it
        for i, x in enumerate(nums):
            need = target - x
            if need in seen:
                return [seen[need], i]
            seen[x] = i
        return []

    # ------------------------------------------------------------------
    # 4. Sort + two pointers.
    #
    # Idea: in a sorted list, the sum of the two ends tells us which way to
    # move. Put left at the smallest value and right at the largest:
    #   - sum too small -> the smallest value can't be in the answer with
    #     ANY remaining number (right is already the biggest), so left += 1
    #   - sum too big   -> the biggest value can't be in the answer, so
    #     right -= 1
    # Each step safely throws away one number, so we never skip the answer.
    #
    # Sorting loses the original positions, so we sort (value, index) pairs.
    # If the input were already sorted (LeetCode 167), this would be
    # O(n) time and O(1) space.
    #
    # Time O(n log n) for the sort, extra space O(n) for the pairs.
    # ------------------------------------------------------------------
    def twoSumTwoPointers(self, nums: List[int], target: int) -> List[int]:
        pairs = sorted((x, i) for i, x in enumerate(nums))
        left, right = 0, len(pairs) - 1
        while left < right:
            total = pairs[left][0] + pairs[right][0]
            if total == target:
                return [pairs[left][1], pairs[right][1]]
            if total < target:
                left += 1   # need a bigger sum
            else:
                right -= 1  # need a smaller sum
        return []

    # ------------------------------------------------------------------
    # 5. Sort + binary search.
    #
    # Idea: brute force's inner loop asks "is target - x anywhere to my
    # right?". On a sorted list that question can be answered with binary
    # search in O(log n) instead of a linear scan.
    #
    # Searching only to the RIGHT of i (lo = i + 1) means x never matches
    # itself, and duplicates like [3, 3] still work.
    #
    # Time O(n log n), extra space O(n) for the (value, index) pairs.
    # ------------------------------------------------------------------
    def twoSumBinarySearch(self, nums: List[int], target: int) -> List[int]:
        pairs = sorted((x, i) for i, x in enumerate(nums))
        n = len(pairs)
        for i in range(n):
            need = target - pairs[i][0]
            lo, hi = i + 1, n - 1
            while lo <= hi:
                mid = (lo + hi) // 2
                if pairs[mid][0] == need:
                    return [pairs[i][1], pairs[mid][1]]
                if pairs[mid][0] < need:
                    lo = mid + 1
                else:
                    hi = mid - 1
        return []
