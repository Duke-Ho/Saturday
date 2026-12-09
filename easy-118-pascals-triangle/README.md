# 118. Pascal's Triangle (Easy)

Issue: #12 · https://leetcode.com/problems/pascals-triangle/

| Language | Solution | Tests | Run |
|----------|----------|-------|-----|
| Java | `java/Solution.java` | `java/SolutionTest.java` | `cd java && javac *.java && java SolutionTest` |
| Python | `python/solution.py` | `python/test_solution.py` | `cd python && python3 -m unittest -v` |
| C++ | `cpp/solution.h` | `cpp/solution_test.cpp` | `cd cpp && g++ -std=c++17 solution_test.cpp -o solution_test && ./solution_test` |

Each language has the top 3 approaches, each as its own method with a comment explaining the idea. The tests run every case against all three. Two more approaches (one row updated in place, and shift-and-add) are explained in the issue notes but not coded.

| # | Method | Approach | Time | Extra space |
|---|--------|----------|------|-------------|
| 1 | `generate` | build each row from the previous row (DP) | O(n²) | O(1) |
| 2 | `generateFormula` | binomial formula, each row on its own | O(n²) | O(1) |
| 3 | `generateRecursive` | recursion: n rows = n−1 rows + one more | O(n²) | O(n) stack |

"Extra space" means beyond the output. The output has n(n+1)/2 numbers, so **no approach can beat O(n²) time**. They differ in style and in what else they're useful for.

## The key insight

Every row starts and ends with 1, and every inner number is the sum of the two above it:

```text
prev:      1   3   3   1
            \ / \ / \ /
row:     1   4   6   4   1
```

The number at row `r`, position `k` is the **binomial coefficient C(r, k)**, "r choose k". That's why the addition rule works: to choose `k` from `r` items, the last item is either in (choose `k-1` from `r-1`) or out (choose `k` from `r-1`).

## 1. Row-by-row DP

Make a row of `i + 1` ones, then fill positions `1..i-1` with `prev[j-1] + prev[j]`. Starting with all ones handles both edges, so the inner loop never reads outside `prev`.

- **Good for:** the default interview answer. Simple, no overflow worries, matches the definition.

## 2. Binomial formula

Neighbours in a row satisfy `C(r, k) = C(r, k-1) × (r - k + 1) / k`. Start at 1 and walk right. Row 4: `1 → 4 → 6 → 4 → 1` (`1×4/1`, `4×3/2`, `6×2/3`, `4×1/4`).

- **Multiply before dividing.** `C(r, k-1) × (r-k+1)` is always a multiple of `k`, so the division is exact. Dividing first would lose the remainder.
- **Overflow:** for 30 rows the product before dividing gets to 1,163,381,400, under `INT_MAX` (2,147,483,647) but with less than 2× headroom. Java and C++ use a 64-bit `long` / `long long` for it.
- **Good for:** a single row or a single entry without the rows above it, e.g. **LeetCode 119 Pascal's Triangle II**.

## 3. Recursion

`generateRecursive(n)` asks for the first `n - 1` rows, then appends one row built from the last of them. Base case `n == 1` → `[[1]]`.

- **Good for:** practising recursion. Same work as approach 1, driven by the call stack.
- **Trap:** computing each *entry* recursively, `value(r, k) = value(r-1, k-1) + value(r-1, k)`, with no memo, is exponential because it recomputes the same entries again and again. Building whole rows avoids that.

## Trade-offs

| | Row-by-row DP | Formula | Recursion |
|---|---|---|---|
| Time | O(n²) | O(n²) | O(n²) |
| Extra space | O(1) | O(1) | O(n) stack |
| Needs previous row | yes | **no** | yes |
| Overflow care | none | 64-bit intermediate | none |
| Best for | this problem | LC 119, one entry | learning recursion |

## Test cases

| `numRows` | Checked | Why it's included |
|-----------|---------|-------------------|
| 5 | full triangle | LeetCode example 1 |
| 1 | `[[1]]` | LeetCode example 2, smallest input (recursion base case) |
| 2 | `[[1],[1,1]]` | only edges, inner loop never runs |
| 6 | full triangle | first row with a two-digit number (`1 5 10 10 5 1`) |
| 30 | every entry equals C(r, k), each row sums to 2ʳ, `C(29,14) = 77,558,760` | the maximum input; catches overflow in the formula |
| 1..30 | all three methods return the same triangle | cross-check |

## Related problems

119 Pascal's Triangle II · 62 Unique Paths · 120 Triangle
