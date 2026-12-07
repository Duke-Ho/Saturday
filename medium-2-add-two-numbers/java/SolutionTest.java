import java.util.Arrays;
import java.util.List;
import java.util.function.BinaryOperator;

/** Dependency-free tests: javac *.java && java SolutionTest */
public class SolutionTest {

    private static int passed = 0;
    private static int failed = 0;

    private static int[] repeat(int digit, int times) {
        int[] out = new int[times];
        Arrays.fill(out, digit);
        return out;
    }

    private static int[] thirtyDigitExpected() {
        int[] out = repeat(1, 31);
        out[0] = 0;
        return out;
    }

    // { l1, l2, expected }, with a description for each
    private static final int[][][] CASES = {
        {{2, 4, 3}, {5, 6, 4}, {7, 0, 8}},
        {{0}, {0}, {0}},
        {{9, 9, 9, 9, 9, 9, 9}, {9, 9, 9, 9}, {8, 9, 9, 9, 0, 0, 0, 1}},
        {{5}, {5}, {0, 1}},
        {{1, 8}, {0}, {1, 8}},
        {{0}, {7, 3}, {7, 3}},
        {{9, 9}, {1}, {0, 0, 1}},
        {repeat(1, 30), repeat(9, 30), thirtyDigitExpected()},
    };

    private static final String[] DESCRIPTIONS = {
        "example 1: 342 + 465 = 807",
        "example 2: 0 + 0 = 0",
        "example 3: carry ripples to a new node",
        "final carry needs its own node",
        "add zero",
        "zero on the left, l2 longer",
        "short list causes a ripple carry",
        "30 digits, too big for a 64-bit long",
    };

    private static void check(String name, BinaryOperator<ListNode> method) {
        for (int i = 0; i < CASES.length; i++) {
            List<Integer> expected = ListNode.toList(ListNode.fromArray(CASES[i][2]));
            ListNode a = ListNode.fromArray(CASES[i][0]);
            ListNode b = ListNode.fromArray(CASES[i][1]);
            List<Integer> actual = ListNode.toList(method.apply(a, b));
            boolean inputsIntact = ListNode.toList(a).equals(ListNode.toList(ListNode.fromArray(CASES[i][0])))
                    && ListNode.toList(b).equals(ListNode.toList(ListNode.fromArray(CASES[i][1])));
            if (actual.equals(expected) && inputsIntact) {
                passed++;
            } else {
                failed++;
                System.out.println("FAIL " + name + " [" + DESCRIPTIONS[i] + "]: expected "
                        + expected + " got " + actual + (inputsIntact ? "" : " (input modified)"));
            }
        }
    }

    public static void main(String[] args) {
        Solution s = new Solution();
        check("addTwoNumbers", s::addTwoNumbers);
        check("addTwoNumbersRecursive", s::addTwoNumbersRecursive);
        check("addTwoNumbersConvert", s::addTwoNumbersConvert);
        System.out.println(passed + " passed, " + failed + " failed");
        if (failed > 0) {
            System.exit(1);
        }
    }
}
