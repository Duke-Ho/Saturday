from typing import List


class Solution:
    def twoSumBruteForce(self, nums: List[int], target: int) -> List[int]:
        """Try every pair. O(n^2) time, O(1) extra space."""
        n = len(nums)
        for i in range(n):
            for j in range(i + 1, n):  # j > i, so an element never pairs with itself
                if nums[i] + nums[j] == target:
                    return [i, j]
        return []

    def twoSum(self, nums: List[int], target: int) -> List[int]:
        """One pass with a hash map. O(n) time, O(n) extra space."""
        seen = {}  # value -> index where we saw it
        for i, x in enumerate(nums):
            need = target - x
            # Look up BEFORE inserting x, so x can't match itself.
            if need in seen:
                return [seen[need], i]
            seen[x] = i
        return []
