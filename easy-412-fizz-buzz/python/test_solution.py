# Run: python3 -m unittest test_solution.py
import unittest

from solution import Solution


class TestFizzBuzz(unittest.TestCase):
    def setUp(self):
        self.s = Solution()

    def test_n_1(self):
        self.assertEqual(self.s.fizzBuzz(1), ["1"])

    def test_n_3(self):
        self.assertEqual(self.s.fizzBuzz(3), ["1", "2", "Fizz"])

    def test_n_5(self):
        self.assertEqual(self.s.fizzBuzz(5), ["1", "2", "Fizz", "4", "Buzz"])

    def test_n_15(self):
        self.assertEqual(
            self.s.fizzBuzz(15),
            ["1", "2", "Fizz", "4", "Buzz", "Fizz", "7", "8",
             "Fizz", "Buzz", "11", "Fizz", "13", "14", "FizzBuzz"],
        )


if __name__ == "__main__":
    unittest.main()
