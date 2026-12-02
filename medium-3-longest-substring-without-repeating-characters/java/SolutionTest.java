// Run: javac Solution.java SolutionTest.java && java SolutionTest
public class SolutionTest {
    private static int failures = 0;

    private static void check(String s, int expected) {
        int actual = new Solution().lengthOfLongestSubstring(s);
        if (actual == expected) {
            System.out.println("PASS \"" + s + "\" -> " + actual);
        } else {
            failures++;
            System.out.println("FAIL \"" + s + "\" expected=" + expected + " actual=" + actual);
        }
    }

    public static void main(String[] args) {
        check("abcabcbb", 3);
        check("bbbbb", 1);
        check("pwwkew", 3);
        check("", 0);
        check(" ", 1);
        check("abba", 2);
        check("abcdbef", 5);
        check("dvdf", 3);

        if (failures > 0) {
            System.exit(1);
        }
        System.out.println("All tests passed.");
    }
}
