// Run: javac Solution.java SolutionTest.java && java SolutionTest
public class SolutionTest {
    private static int failures = 0;

    private static void check(String s, int expected) {
        int actual = new Solution().countSubstrings(s);
        if (actual == expected) {
            System.out.println("PASS \"" + s + "\" -> " + actual);
        } else {
            failures++;
            System.out.println("FAIL \"" + s + "\" expected=" + expected + " actual=" + actual);
        }
    }

    public static void main(String[] args) {
        check("abc", 3);
        check("aaa", 6);
        check("a", 1);
        check("ab", 2);
        check("aa", 3);
        check("abba", 6);
        check("aba", 4);
        check("racecar", 10);
        check("aaaaa", 15);
        check("abacdfgdcaba", 14);

        if (failures > 0) {
            System.exit(1);
        }
        System.out.println("All tests passed.");
    }
}
