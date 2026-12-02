import java.util.Arrays;
import java.util.List;

// Run: javac Solution.java SolutionTest.java && java SolutionTest
public class SolutionTest {
    private static int failures = 0;

    private static void check(int n, List<String> expected) {
        List<String> actual = new Solution().fizzBuzz(n);
        if (actual.equals(expected)) {
            System.out.println("PASS n=" + n);
        } else {
            failures++;
            System.out.println("FAIL n=" + n + " expected=" + expected + " actual=" + actual);
        }
    }

    public static void main(String[] args) {
        check(1, Arrays.asList("1"));
        check(3, Arrays.asList("1", "2", "Fizz"));
        check(5, Arrays.asList("1", "2", "Fizz", "4", "Buzz"));
        check(15, Arrays.asList("1", "2", "Fizz", "4", "Buzz", "Fizz", "7", "8",
                "Fizz", "Buzz", "11", "Fizz", "13", "14", "FizzBuzz"));

        if (failures > 0) {
            System.exit(1);
        }
        System.out.println("All tests passed.");
    }
}
