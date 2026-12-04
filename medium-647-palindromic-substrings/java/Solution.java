class Solution {
    public int countSubstrings(String s) {
        int n = s.length();
        int count = 0;

        // Every palindrome has a center. There are 2n - 1 of them:
        // n single letters (odd length) and n - 1 gaps (even length).
        for (int center = 0; center < n; center++) {
            count += expand(s, center, center);     // odd:  "aba"
            count += expand(s, center, center + 1); // even: "abba"
        }

        return count;
    }

    // Grow outward from [left, right] while the ends match.
    // Each successful step is one more palindrome with this center.
    private int expand(String s, int left, int right) {
        int found = 0;
        while (left >= 0 && right < s.length() && s.charAt(left) == s.charAt(right)) {
            found++;
            left--;
            right++;
        }
        return found;
    }
}
