# 3. Longest Substring Without Repeating Characters (Medium)

Issue: #3 · https://leetcode.com/problems/longest-substring-without-repeating-characters/

| Language | Solution | Tests | Run |
|----------|----------|-------|-----|
| Java | `java/Solution.java` | `java/SolutionTest.java` | `cd java && javac *.java && java SolutionTest` |
| Python | `python/solution.py` | `python/test_solution.py` | `cd python && python3 -m unittest -v` |
| C++ | `cpp/solution.h` | `cpp/solution_test.cpp` | `cd cpp && g++ -std=c++17 solution_test.cpp -o solution_test && ./solution_test` |

## Approach: sliding window

Keep a window `[left, right]` that never contains a repeated character, and a map from each character to the last index where it was seen.

1. Move `right` forward one character at a time.
2. If the character was seen before, move `left` to just past its last position: `left = max(left, lastSeen[c] + 1)`.
3. Record `lastSeen[c] = right` and update the best length with `right - left + 1`.

Once a repeat appears, no window starting at or before its earlier copy can be valid again, so jumping `left` past it never skips an answer.

## Complexity

- **Time:** O(n). Both `left` and `right` only move forward, so each character is handled at most twice.
- **Space:** O(k), where k is the number of distinct characters (the alphabet size).
- Brute force, checking every substring, is O(n²) or worse.

## Edge case: `"abba"`

At index 2 (the second `b`), `left` jumps to 2. At index 3 we read `a`, last seen at index 0, so `lastSeen + 1` is 1. Moving `left` back to 1 would put the duplicate `b` back in the window, which is why the update uses `max(left, ...)`. The left end never moves backward. Expected answer: 2 (`"ab"` or `"ba"`).

## Test cases

| Input | Expected | Why it's included |
|-------|----------|-------------------|
| `"abcabcbb"` | 3 | LeetCode example |
| `"bbbbb"` | 1 | all the same character |
| `"pwwkew"` | 3 | answer is in the middle (`"wke"`) |
| `""` | 0 | empty string |
| `" "` | 1 | a space counts as a character |
| `"abba"` | 2 | `left` must not move backward |
| `"abcdbef"` | 5 | worked example from the issue notes |
| `"dvdf"` | 3 | jump lands mid-string |
