import unittest

from solution import Solution, from_list, to_list

# (l1, l2, expected, description)
CASES = [
    ([2, 4, 3], [5, 6, 4], [7, 0, 8], "example 1: 342 + 465 = 807"),
    ([0], [0], [0], "example 2: 0 + 0 = 0"),
    ([9, 9, 9, 9, 9, 9, 9], [9, 9, 9, 9], [8, 9, 9, 9, 0, 0, 0, 1], "example 3: carry ripples to a new node"),
    ([5], [5], [0, 1], "final carry needs its own node"),
    ([1, 8], [0], [1, 8], "add zero"),
    ([0], [7, 3], [7, 3], "zero on the left, l2 longer"),
    ([9, 9], [1], [0, 0, 1], "short list causes a ripple carry"),
    ([1] * 30, [9] * 30, [0] + [1] * 29 + [1], "30 digits, too big for a 64-bit long"),
]

METHODS = ["addTwoNumbers", "addTwoNumbersRecursive", "addTwoNumbersConvert"]


class TestAddTwoNumbers(unittest.TestCase):
    def test_all_methods(self):
        for method in METHODS:
            for l1, l2, expected, desc in CASES:
                with self.subTest(method=method, case=desc):
                    result = getattr(Solution(), method)(from_list(l1), from_list(l2))
                    self.assertEqual(to_list(result), expected)

    def test_inputs_not_modified(self):
        for method in METHODS:
            with self.subTest(method=method):
                a, b = from_list([2, 4, 3]), from_list([5, 6, 4])
                getattr(Solution(), method)(a, b)
                self.assertEqual(to_list(a), [2, 4, 3])
                self.assertEqual(to_list(b), [5, 6, 4])


if __name__ == "__main__":
    unittest.main()
