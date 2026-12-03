class Solution:
    def countSubstrings(self, s: str) -> int:
        n = len(s)

        def expand(left: int, right: int) -> int:
            # Grow outward while the ends match.
            # Each successful step is one more palindrome with this center.
            found = 0
            while left >= 0 and right < n and s[left] == s[right]:
                found += 1
                left -= 1
                right += 1
            return found

        # 2n - 1 centers: n letters (odd length) and n - 1 gaps (even length).
        count = 0
        for center in range(n):
            count += expand(center, center)      # odd:  "aba"
            count += expand(center, center + 1)  # even: "abba"
        return count
