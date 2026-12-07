import java.util.HashMap;
import java.util.Map;

class Solution {
    /** Try every pair. O(n^2) time, O(1) extra space. */
    public int[] twoSumBruteForce(int[] nums, int target) {
        for (int i = 0; i < nums.length; i++) {
            for (int j = i + 1; j < nums.length; j++) { // j > i: never pair an element with itself
                if (nums[i] + nums[j] == target) {
                    return new int[] {i, j};
                }
            }
        }
        return new int[0];
    }

    /** One pass with a hash map. O(n) time, O(n) extra space. */
    public int[] twoSum(int[] nums, int target) {
        Map<Integer, Integer> seen = new HashMap<>(); // value -> index where we saw it
        for (int i = 0; i < nums.length; i++) {
            int need = target - nums[i]; // fits in int: |need| <= 2 * 10^9 < 2^31
            Integer j = seen.get(need);
            // Look up BEFORE inserting nums[i], so it can't match itself.
            if (j != null) {
                return new int[] {j, i};
            }
            seen.put(nums[i], i);
        }
        return new int[0];
    }
}
