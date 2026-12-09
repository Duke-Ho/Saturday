# Run: python3 -m unittest -v
import unittest
from math import comb

from solution import Solution

FIVE_ROWS = [[1], [1, 1], [1, 2, 1], [1, 3, 3, 1], [1, 4, 6, 4, 1]]


class TestPascalsTriangle(unittest.TestCase):
    METHODS = ["generate", "generateFormula", "generateRecursive"]

    def methods(self):
        s = Solution()
        return [(name, getattr(s, name)) for name in self.METHODS]

    def test_example_1_five_rows(self):
        for name, method in self.methods():
            with self.subTest(method=name):
                self.assertEqual(method(5), FIVE_ROWS)

    def test_example_2_one_row(self):
        for name, method in self.methods():
            with self.subTest(method=name):
                self.assertEqual(method(1), [[1]])

    def test_two_rows_edges_only(self):
        for name, method in self.methods():
            with self.subTest(method=name):
                self.assertEqual(method(2), [[1], [1, 1]])

    def test_six_rows(self):
        expected = FIVE_ROWS + [[1, 5, 10, 10, 5, 1]]
        for name, method in self.methods():
            with self.subTest(method=name):
                self.assertEqual(method(6), expected)

    def test_thirty_rows_matches_binomials(self):
        # Max constraint. Every entry must be C(r, k); the biggest is
        # C(29, 14) = 77,558,760, and row r must sum to 2^r.
        for name, method in self.methods():
            with self.subTest(method=name):
                tri = method(30)
                self.assertEqual(len(tri), 30)
                for r, row in enumerate(tri):
                    self.assertEqual(row, [comb(r, k) for k in range(r + 1)])
                    self.assertEqual(sum(row), 2 ** r)
                self.assertEqual(tri[29][14], 77558760)

    def test_all_methods_agree(self):
        for n in range(1, 31):
            results = [method(n) for _, method in self.methods()]
            self.assertTrue(all(r == results[0] for r in results), f"n={n}")


if __name__ == "__main__":
    unittest.main()
