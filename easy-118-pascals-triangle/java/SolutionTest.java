// Run: javac Solution.java SolutionTest.java && java SolutionTest
import java.util.ArrayList;
import java.util.List;
import java.util.function.IntFunction;

public class SolutionTest {
    private static int passed = 0;
    private static int failures = 0;

    private static void expect(String name, String what, boolean ok, Object detail) {
        if (ok) {
            passed++;
            System.out.println("PASS " + name + " " + what);
        } else {
            failures++;
            System.out.println("FAIL " + name + " " + what + " got=" + detail);
        }
    }

    private static List<List<Integer>> rows(int[][] data) {
        List<List<Integer>> out = new ArrayList<>();
        for (int[] r : data) {
            List<Integer> row = new ArrayList<>();
            for (int v : r) row.add(v);
            out.add(row);
        }
        return out;
    }

    // Row r must be C(r, 0..r) and sum to 2^r. Computed independently with
    // Pascal's rule on longs, so it is not the code under test.
    private static boolean matchesBinomials(List<List<Integer>> tri, int n) {
        if (tri.size() != n) return false;
        long[] ref = new long[n];
        for (int r = 0; r < n; r++) {
            for (int k = r; k >= 0; k--) ref[k] = (k == 0 || k == r) ? 1 : ref[k] + ref[k - 1];
            List<Integer> row = tri.get(r);
            if (row.size() != r + 1) return false;
            long sum = 0;
            for (int k = 0; k <= r; k++) {
                if (row.get(k) != ref[k]) return false;
                sum += row.get(k);
            }
            if (sum != (1L << r)) return false;
        }
        return true;
    }

    private static void check(String name, IntFunction<List<List<Integer>>> f) {
        List<List<Integer>> five = rows(new int[][] {{1}, {1, 1}, {1, 2, 1}, {1, 3, 3, 1}, {1, 4, 6, 4, 1}});
        List<List<Integer>> six = rows(new int[][] {{1}, {1, 1}, {1, 2, 1}, {1, 3, 3, 1}, {1, 4, 6, 4, 1},
                {1, 5, 10, 10, 5, 1}});

        List<List<Integer>> got = f.apply(5);
        expect(name, "numRows=5 (example 1)", got.equals(five), got);
        got = f.apply(1);
        expect(name, "numRows=1 (example 2)", got.equals(rows(new int[][] {{1}})), got);
        got = f.apply(2);
        expect(name, "numRows=2 (edges only)", got.equals(rows(new int[][] {{1}, {1, 1}})), got);
        got = f.apply(6);
        expect(name, "numRows=6", got.equals(six), got);
        got = f.apply(30);
        expect(name, "numRows=30 matches C(r,k), rows sum to 2^r",
                matchesBinomials(got, 30), "mismatch");
        expect(name, "numRows=30 largest entry C(29,14)=77558760",
                got.get(29).get(14) == 77558760, got.get(29).get(14));
    }

    public static void main(String[] args) {
        Solution s = new Solution();
        check("generate         ", s::generate);
        check("generateFormula  ", s::generateFormula);
        check("generateRecursive", s::generateRecursive);

        for (int n = 1; n <= 30; n++) {
            boolean agree = s.generate(n).equals(s.generateFormula(n))
                    && s.generate(n).equals(s.generateRecursive(n));
            if (!agree) expect("all methods agree", "numRows=" + n, false, "differs");
        }
        expect("all methods agree", "numRows=1..30", failures == 0, "see above");

        System.out.println(passed + " passed, " + failures + " failed");
        if (failures > 0) System.exit(1);
    }
}
