import java.util.ArrayList;
import java.util.List;

public class Solution {

    /*
     * 1. Row-by-row DP from the previous row (the standard answer).
     *
     * Idea: every row starts and ends with 1, and every inner number is the
     * sum of the two numbers directly above it:
     *     row[j] = prev[j - 1] + prev[j]
     * Add the edge 1s, and fill the middle from the previous row.
     *
     * Time O(n^2) (the output itself has n(n+1)/2 numbers),
     * extra space O(1) beyond the output.
     */
    public List<List<Integer>> generate(int numRows) {
        List<List<Integer>> triangle = new ArrayList<>();
        for (int i = 0; i < numRows; i++) {
            List<Integer> row = new ArrayList<>(i + 1);
            for (int j = 0; j <= i; j++) {
                if (j == 0 || j == i) {
                    row.add(1);  // edges are always 1
                } else {
                    List<Integer> prev = triangle.get(i - 1);
                    row.add(prev.get(j - 1) + prev.get(j));
                }
            }
            triangle.add(row);
        }
        return triangle;
    }

    /*
     * 2. Binomial formula: build each row on its own.
     *
     * Idea: the number at row r, position k is C(r, k) ("r choose k"), and
     * neighbours in a row are related by
     *     C(r, k) = C(r, k - 1) * (r - k + 1) / k
     * Start each row at 1 and walk right, multiplying then dividing.
     * Multiply FIRST: the product is always a multiple of k, so the division
     * is exact.
     *
     * Overflow: for 30 rows the product before dividing reaches about
     * 1.16 billion, just under Integer.MAX_VALUE (2.147 billion). We use long
     * so it stays safe with no thinking required.
     *
     * Time O(n^2), extra space O(1) beyond the output.
     */
    public List<List<Integer>> generateFormula(int numRows) {
        List<List<Integer>> triangle = new ArrayList<>();
        for (int r = 0; r < numRows; r++) {
            List<Integer> row = new ArrayList<>(r + 1);
            long value = 1;
            row.add(1);
            for (int k = 1; k <= r; k++) {
                value = value * (r - k + 1) / k;
                row.add((int) value);
            }
            triangle.add(row);
        }
        return triangle;
    }

    /*
     * 3. Recursion.
     *
     * Idea: "the first n rows" = "the first n - 1 rows" plus one new row
     * built from the last of them. Base case: one row is [[1]].
     *
     * Each call builds a whole row from the previous one, so every number is
     * computed once. (Computing each single entry recursively with no memo
     * would be exponential.)
     *
     * Time O(n^2), extra space O(n) for the call stack.
     */
    public List<List<Integer>> generateRecursive(int numRows) {
        if (numRows == 1) {
            List<List<Integer>> base = new ArrayList<>();
            base.add(new ArrayList<>(List.of(1)));
            return base;
        }
        List<List<Integer>> triangle = generateRecursive(numRows - 1);
        List<Integer> prev = triangle.get(triangle.size() - 1);
        List<Integer> row = new ArrayList<>(prev.size() + 1);
        row.add(1);
        for (int j = 1; j < prev.size(); j++) {
            row.add(prev.get(j - 1) + prev.get(j));
        }
        row.add(1);
        triangle.add(row);
        return triangle;
    }
}
