from typing import List


class Solution:
    def generate(self, numRows: int) -> List[List[int]]:
        """1. Row-by-row DP from the previous row (the standard answer).

        Idea: every row starts and ends with 1, and every inner number is the
        sum of the two numbers directly above it:
            row[j] = prev[j - 1] + prev[j]
        So build each row from the one before it. Filling the row with 1s
        first takes care of both edges, and the inner loop fills the middle.

        Time O(n^2) (the output itself has n(n+1)/2 numbers),
        extra space O(1) beyond the output.
        """
        triangle = []
        for i in range(numRows):
            row = [1] * (i + 1)
            for j in range(1, i):
                row[j] = triangle[i - 1][j - 1] + triangle[i - 1][j]
            triangle.append(row)
        return triangle

    def generateFormula(self, numRows: int) -> List[List[int]]:
        """2. Binomial formula: build each row on its own.

        Idea: the number at row r, position k is C(r, k) ("r choose k"), and
        neighbours in a row are related by
            C(r, k) = C(r, k - 1) * (r - k + 1) / k
        So start each row at 1 and walk right, multiplying then dividing.
        Multiply FIRST: C(r, k-1) * (r-k+1) is always a multiple of k, so the
        division is exact. (Python ints never overflow; Java/C++ use 64 bits.)

        No row needs the row above it, which is why this is the go-to for
        LeetCode 119 (just row k).

        Time O(n^2), extra space O(1) beyond the output.
        """
        triangle = []
        for r in range(numRows):
            row = [1]
            for k in range(1, r + 1):
                row.append(row[-1] * (r - k + 1) // k)
            triangle.append(row)
        return triangle

    def generateRecursive(self, numRows: int) -> List[List[int]]:
        """3. Recursion.

        Idea: "the first n rows" = "the first n - 1 rows" plus one new row
        built from the last of them. Base case: one row is [[1]].

        Each call builds a whole row from the previous row, so every number is
        computed once. (A naive recursion that computes each single entry as
        value(r-1, k-1) + value(r-1, k) with no memo would be exponential.)

        Time O(n^2), extra space O(n) for the call stack.
        """
        if numRows == 1:
            return [[1]]
        triangle = self.generateRecursive(numRows - 1)
        prev = triangle[-1]
        row = [1] + [prev[j - 1] + prev[j] for j in range(1, len(prev))] + [1]
        triangle.append(row)
        return triangle
