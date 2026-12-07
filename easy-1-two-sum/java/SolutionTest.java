// Run: javac Solution.java SolutionTest.java && java SolutionTest
import java.util.Arrays;

public class SolutionTest {
    private static int failures = 0;

    private static void report(String name, int[] nums, int target, int[] expected, int[] actual) {
        Arrays.sort(actual);
        String input = Arrays.toString(nums) + ", target=" + target;
        if (Arrays.equals(actual, expected)) {
            System.out.println("PASS " + name + " " + input + " -> " + Arrays.toString(actual));
        } else {
            failures++;
            System.out.println("FAIL " + name + " " + input + " expected=" + Arrays.toString(expected)
                    + " actual=" + Arrays.toString(actual));
        }
    }

    private static void check(int[] nums, int target, int[] expected) {
        Solution s = new Solution();
        report("bruteForce  ", nums, target, expected, s.twoSumBruteForce(nums, target));
        report("twoPassMap  ", nums, target, expected, s.twoSumTwoPass(nums, target));
        report("onePassMap  ", nums, target, expected, s.twoSum(nums, target));
        report("twoPointers ", nums, target, expected, s.twoSumTwoPointers(nums, target));
        report("binarySearch", nums, target, expected, s.twoSumBinarySearch(nums, target));
    }

    public static void main(String[] args) {
        check(new int[] {2, 7, 11, 15}, 9, new int[] {0, 1});
        check(new int[] {3, 2, 4}, 6, new int[] {1, 2});
        check(new int[] {3, 3}, 6, new int[] {0, 1});
        check(new int[] {-3, 4, 3, 90}, 0, new int[] {0, 2});
        check(new int[] {0, 4, 3, 0}, 0, new int[] {0, 3});
        check(new int[] {1, 5, 9, 2}, 11, new int[] {2, 3});
        check(new int[] {350, 475, 950, 1100, 775}, 1250, new int[] {1, 4});
        check(new int[] {1000000000, -1000000000, 7}, 0, new int[] {0, 1});

        if (failures > 0) {
            System.exit(1);
        }
        System.out.println("All tests passed.");
    }
}
