class Solution:
    def lengthOfLongestSubstring(self, s: str) -> int:
        last_seen = {}  # last index where each character was seen
        left = 0
        best = 0

        for right, c in enumerate(s):
            if c in last_seen:
                # max() keeps left from moving backward (see "abba").
                left = max(left, last_seen[c] + 1)
            last_seen[c] = right
            best = max(best, right - left + 1)

        return best
