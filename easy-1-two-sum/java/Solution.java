import java.util.Arrays;
import java.util.HashMap;
import java.util.Map;

class Solution {
    /*
     * 1. Brute force: check every pair.
     *
     * Idea: the answer is some pair (i, j). There are only n*(n-1)/2 pairs,
     * so try them all. Starting j at i + 1 means we never pair an element
     * with itself and never test the same pair twice.
     *
     * Time O(n^2), extra space O(1).
     */
    public int[] twoSumBruteForce(int[] nums, int target) {
        for (int i = 0; i < nums.length; i++) {
            for (int j = i + 1; j < nums.length; j++) {
                if (nums[i] + nums[j] == target) {
                    return new int[] {i, j};
                }
            }
        }
        return new int[0];
    }

    /*
     * 2. Two-pass hash map.
     *
     * Idea: for each x, its only possible partner is target - x (the
     * "complement"). Brute force is slow because finding the complement is
     * a linear scan. Pass 1 builds a map value -> index so pass 2 can find
     * any complement in O(1).
     *
     * Catch: the map also contains x itself, so when x == target - x we
     * must make sure the index we find is a *different* element. With
     * duplicates ([3, 3]) the map keeps the last index, so the first 3
     * still finds the second one.
     *
     * Time O(n), extra space O(n).
     */
    public int[] twoSumTwoPass(int[] nums, int target) {
        Map<Integer, Integer> indexOf = new HashMap<>();
        for (int i = 0; i < nums.length; i++) {
            indexOf.put(nums[i], i); // later duplicates overwrite earlier ones
        }
        for (int i = 0; i < nums.length; i++) {
            Integer j = indexOf.get(target - nums[i]);
            if (j != null && j != i) { // j != i: don't use nums[i] twice
                return new int[] {i, j};
            }
        }
        return new int[0];
    }

    /*
     * 3. One-pass hash map (the standard answer).
     *
     * Idea: same complement lookup, but merge the two passes. While walking,
     * the map only holds numbers *before* i. When we reach the second
     * element of the answer pair, the first one is already in the map, so
     * one pass is enough.
     *
     * Looking up BEFORE inserting nums[i] is what stops it from matching
     * itself, so no j != i check is needed.
     *
     * Note: |target - nums[i]| <= 2 * 10^9 < 2^31, so int never overflows here.
     *
     * Time O(n), extra space O(n).
     */
    public int[] twoSum(int[] nums, int target) {
        Map<Integer, Integer> seen = new HashMap<>(); // value -> index where we saw it
        for (int i = 0; i < nums.length; i++) {
            int need = target - nums[i];
            Integer j = seen.get(need);
            if (j != null) {
                return new int[] {j, i};
            }
            seen.put(nums[i], i);
        }
        return new int[0];
    }

    /** Original indices, sorted by their value. Sorting loses positions, so we sort indices instead. */
    private static Integer[] indicesSortedByValue(int[] nums) {
        Integer[] idx = new Integer[nums.length];
        for (int i = 0; i < nums.length; i++) {
            idx[i] = i;
        }
        Arrays.sort(idx, (a, b) -> Integer.compare(nums[a], nums[b]));
        return idx;
    }

    /*
     * 4. Sort + two pointers.
     *
     * Idea: in a sorted list, the sum of the two ends tells us which way to
     * move. Put left at the smallest value and right at the largest:
     *   - sum too small -> the smallest value can't be in the answer with
     *     ANY remaining number (right is already the biggest), so left++
     *   - sum too big   -> the biggest value can't be in the answer, so right--
     * Each step safely throws away one number, so we never skip the answer.
     *
     * If the input were already sorted (LeetCode 167), this would be
     * O(n) time and O(1) space.
     *
     * Time O(n log n) for the sort, extra space O(n) for the index array.
     */
    public int[] twoSumTwoPointers(int[] nums, int target) {
        Integer[] idx = indicesSortedByValue(nums);
        int left = 0;
        int right = idx.length - 1;
        while (left < right) {
            int sum = nums[idx[left]] + nums[idx[right]];
            if (sum == target) {
                return new int[] {idx[left], idx[right]};
            }
            if (sum < target) {
                left++;  // need a bigger sum
            } else {
                right--; // need a smaller sum
            }
        }
        return new int[0];
    }

    /*
     * 5. Sort + binary search.
     *
     * Idea: brute force's inner loop asks "is target - x anywhere to my
     * right?". On a sorted list that question can be answered with binary
     * search in O(log n) instead of a linear scan.
     *
     * Searching only to the RIGHT of i (lo = i + 1) means x never matches
     * itself, and duplicates like [3, 3] still work.
     *
     * Time O(n log n), extra space O(n) for the index array.
     */
    public int[] twoSumBinarySearch(int[] nums, int target) {
        Integer[] idx = indicesSortedByValue(nums);
        int n = idx.length;
        for (int i = 0; i < n; i++) {
            int need = target - nums[idx[i]];
            int lo = i + 1;
            int hi = n - 1;
            while (lo <= hi) {
                int mid = lo + (hi - lo) / 2;
                int value = nums[idx[mid]];
                if (value == need) {
                    return new int[] {idx[i], idx[mid]};
                }
                if (value < need) {
                    lo = mid + 1;
                } else {
                    hi = mid - 1;
                }
            }
        }
        return new int[0];
    }
}
