# Run: python3 -m unittest test_solution.py
import unittest

from solution import Solution


class TestLengthOfLongestSubstring(unittest.TestCase):
    CASES = [
        ("abcabcbb", 3),
        ("bbbbb", 1),
        ("pwwkew", 3),
        ("", 0),
        (" ", 1),
        ("abba", 2),
        ("abcdbef", 5),
        ("dvdf", 3),
    ]

    def test_cases(self):
        s = Solution()
        for text, expected in self.CASES:
            with self.subTest(text=text):
                self.assertEqual(s.lengthOfLongestSubstring(text), expected)


if __name__ == "__main__":
    unittest.main()
