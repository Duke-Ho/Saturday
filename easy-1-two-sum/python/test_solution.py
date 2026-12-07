# Run: python3 -m unittest test_solution.py
import unittest

from solution import Solution


class TestTwoSum(unittest.TestCase):
    CASES = [
        ([2, 7, 11, 15], 9, [0, 1]),
        ([3, 2, 4], 6, [1, 2]),
        ([3, 3], 6, [0, 1]),
        ([-3, 4, 3, 90], 0, [0, 2]),
        ([0, 4, 3, 0], 0, [0, 3]),
        ([1, 5, 9, 2], 11, [2, 3]),
        ([350, 475, 950, 1100, 775], 1250, [1, 4]),
        ([1000000000, -1000000000, 7], 0, [0, 1]),
    ]

    def check(self, method):
        for nums, target, expected in self.CASES:
            with self.subTest(nums=nums, target=target):
                self.assertEqual(sorted(method(nums, target)), expected)

    def test_hash_map(self):
        self.check(Solution().twoSum)

    def test_brute_force(self):
        self.check(Solution().twoSumBruteForce)


if __name__ == "__main__":
    unittest.main()
