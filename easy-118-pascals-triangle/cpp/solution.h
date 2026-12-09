#pragma once

#include <vector>

class Solution {
public:
    /*
     * 1. Row-by-row DP from the previous row (the standard answer).
     *
     * Idea: every row starts and ends with 1, and every inner number is the
     * sum of the two numbers directly above it:
     *     row[j] = prev[j - 1] + prev[j]
     * Creating the row filled with 1s takes care of both edges, and the
     * inner loop fills the middle.
     *
     * Time O(n^2) (the output itself has n(n+1)/2 numbers),
     * extra space O(1) beyond the output.
     */
    std::vector<std::vector<int>> generate(int numRows) {
        std::vector<std::vector<int>> triangle;
        triangle.reserve(numRows);
        for (int i = 0; i < numRows; i++) {
            std::vector<int> row(i + 1, 1);
            for (int j = 1; j < i; j++) {
                row[j] = triangle[i - 1][j - 1] + triangle[i - 1][j];
            }
            triangle.push_back(std::move(row));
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
     * 1.16 billion, just under INT_MAX (2.147 billion). long long keeps it
     * safe with no thinking required.
     *
     * Time O(n^2), extra space O(1) beyond the output.
     */
    std::vector<std::vector<int>> generateFormula(int numRows) {
        std::vector<std::vector<int>> triangle;
        triangle.reserve(numRows);
        for (int r = 0; r < numRows; r++) {
            std::vector<int> row;
            row.reserve(r + 1);
            long long value = 1;
            row.push_back(1);
            for (int k = 1; k <= r; k++) {
                value = value * (r - k + 1) / k;
                row.push_back(static_cast<int>(value));
            }
            triangle.push_back(std::move(row));
        }
        return triangle;
    }

    /*
     * 3. Recursion.
     *
     * Idea: "the first n rows" = "the first n - 1 rows" plus one new row
     * built from the last of them. Base case: one row is {{1}}.
     *
     * Each call builds a whole row from the previous one, so every number is
     * computed once. (Computing each single entry recursively with no memo
     * would be exponential.)
     *
     * Time O(n^2), extra space O(n) for the call stack.
     */
    std::vector<std::vector<int>> generateRecursive(int numRows) {
        if (numRows == 1) {
            return {{1}};
        }
        std::vector<std::vector<int>> triangle = generateRecursive(numRows - 1);
        const std::vector<int>& prev = triangle.back();
        std::vector<int> row(prev.size() + 1, 1);
        for (size_t j = 1; j < prev.size(); j++) {
            row[j] = prev[j - 1] + prev[j];
        }
        triangle.push_back(std::move(row));  // prev is not used after this
        return triangle;
    }
};
