# 647. Palindromic Substrings (Medium)

Issue: #6 · https://leetcode.com/problems/palindromic-substrings/

| Language | Solution | Tests | Run |
|----------|----------|-------|-----|
| Java | `java/Solution.java` | `java/SolutionTest.java` | `cd java && javac *.java && java SolutionTest` |
| Python | `python/solution.py` | `python/test_solution.py` | `cd python && python3 -m unittest -v` |
| C++ | `cpp/solution.h` | `cpp/solution_test.cpp` | `cd cpp && g++ -std=c++17 solution_test.cpp -o solution_test && ./solution_test` |

## Approach: expand around center

Every palindrome is symmetric around its middle. So instead of generating every substring and checking it, pick each possible middle and grow outward while the two ends match.

1. For each center, put `left` and `right` on it.
2. While `s[left] == s[right]`, that window is a palindrome: count it, then `left--`, `right++`.
3. Stop at the first mismatch. Any longer window with the same center contains this mismatched pair, so it can't be a palindrome either.

### Two kinds of center

- **Odd length** (`"aba"`): the center is one letter, so start with `left = right = i`.
- **Even length** (`"abba"`): the center is the gap between two letters, so start with `left = i, right = i + 1`.

A string of length n has n letters and n − 1 gaps, so **2n − 1 centers**. Every palindromic substring has exactly one center, so each one is counted exactly once.

### Walkthrough: `"aaa"`

| Center | Expansions that match | Count |
|--------|-----------------------|-------|
| letter 0 | `a` | 1 |
| gap 0/1 | `aa` | 1 |
| letter 1 | `a`, `aaa` | 2 |
| gap 1/2 | `aa` | 1 |
| letter 2 | `a` | 1 |
| | **Total** | **6** |

## Complexity

- **Time: O(n²).** There are 2n − 1 centers and each expansion runs at most about n/2 steps. The worst case is a string of one repeated letter like `"aaaa…"`, where every expansion runs to the edge. Note the answer itself can be n(n+1)/2, so any method that counts palindromes one at a time can't beat O(n²).
- **Space: O(1).** Only a few integer indices; no table and no substring copies.

## Trade-offs vs. other approaches

| Approach | Time | Space | Notes |
|----------|------|-------|-------|
| Brute force: check every substring | O(n³) | O(1) | n² substrings × O(n) check each. Used as the reference in the Python random test. |
| DP table `dp[i][j]` | O(n²) | O(n²) | Same time, but 1,000,000 cells for n = 1000. Useful if you need to ask "is `s[i..j]` a palindrome?" many times later. |
| **Expand around center** | **O(n²)** | **O(1)** | Simplest to write in an interview; the one implemented here. |
| Manacher's algorithm | O(n) | O(n) | Reuses mirrored work (see the issue notes). Rarely expected in interviews. |

## Test cases

| Input | Expected | Why it's included |
|-------|----------|-------------------|
| `"abc"` | 3 | LeetCode example 1: only single letters |
| `"aaa"` | 6 | LeetCode example 2: overlapping palindromes count separately |
| `"a"` | 1 | smallest input |
| `"ab"` | 2 | even center that fails right away |
| `"aa"` | 3 | even center that succeeds |
| `"abba"` | 6 | even-length palindrome in the middle |
| `"aba"` | 4 | odd-length palindrome in the middle |
| `"racecar"` | 10 | one long odd palindrome with nested ones |
| `"aaaaa"` | 15 | worst case for time: n(n+1)/2 = 15 |
| `"abacdfgdcaba"` | 14 | mixed string; looks symmetric but isn't as a whole |

The Python tests also compare against an O(n³) brute force on 200 random strings of `a`/`b`.
