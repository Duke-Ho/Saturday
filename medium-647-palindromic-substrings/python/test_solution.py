# Run: python3 -m unittest test_solution.py
import random
import unittest

from solution import Solution


def brute_force(s: str) -> int:
    """O(n^3) reference: check every substring directly."""
    return sum(
        1
        for i in range(len(s))
        for j in range(i + 1, len(s) + 1)
        if s[i:j] == s[i:j][::-1]
    )


class TestCountSubstrings(unittest.TestCase):
    CASES = [
        ("abc", 3),
        ("aaa", 6),
        ("a", 1),
        ("ab", 2),
        ("aa", 3),
        ("abba", 6),
        ("aba", 4),
        ("racecar", 10),
        ("aaaaa", 15),
        ("abacdfgdcaba", 14),
    ]

    def test_cases(self):
        s = Solution()
        for text, expected in self.CASES:
            with self.subTest(text=text):
                self.assertEqual(s.countSubstrings(text), expected)

    def test_matches_brute_force(self):
        rng = random.Random(647)
        s = Solution()
        for _ in range(200):
            text = "".join(rng.choice("ab") for _ in range(rng.randint(1, 12)))
            with self.subTest(text=text):
                self.assertEqual(s.countSubstrings(text), brute_force(text))


if __name__ == "__main__":
    unittest.main()
