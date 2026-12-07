# 1. Two Sum (Easy)

Issue: #8 · https://leetcode.com/problems/two-sum/

| Language | Solution | Tests | Run |
|----------|----------|-------|-----|
| Java | `java/Solution.java` | `java/SolutionTest.java` | `cd java && javac *.java && java SolutionTest` |
| Python | `python/solution.py` | `python/test_solution.py` | `cd python && python3 -m unittest -v` |
| C++ | `cpp/solution.h` | `cpp/solution_test.cpp` | `cd cpp && g++ -std=c++17 solution_test.cpp -o solution_test && ./solution_test` |

Each language has two methods: `twoSumBruteForce` and `twoSum` (hash map). The tests run every case against both.

## The key insight

For each number `x`, the only partner that works is `target - x` (its **complement**). So the question isn't "which pair adds up?" but "**have I already seen the complement?**" That turns a search over pairs into a lookup.

## Approach 1: brute force (check every pair)

Two nested loops: for every `i`, try every `j > i` and check `nums[i] + nums[j] == target`. Starting `j` at `i + 1` means an element is never paired with itself.

- **Time:** O(n²). About n²/2 pairs. For n = 10⁴ that's ~50 million checks.
- **Space:** O(1) extra.
- **Good for:** being obviously correct; a baseline to check the fast version against.

## Approach 2: one-pass hash map

Walk the array once, keeping a map `value → index` of everything seen so far:

1. `need = target - nums[i]`
2. If `need` is in the map, return `[map[need], i]`.
3. Otherwise store `map[nums[i]] = i` and move on.

Walk-through, `nums = [3, 2, 4]`, `target = 6`:

| i | x | need | in map? | map after |
|---|---|------|---------|-----------|
| 0 | 3 | 3 | no (map is empty, so 3 can't match itself) | {3: 0} |
| 1 | 2 | 4 | no | {3: 0, 2: 1} |
| 2 | 4 | 2 | **yes, index 1** | return `[1, 2]` |

- **Time:** O(n). One pass; each lookup/insert is O(1) on average.
- **Space:** O(n) for the map.

### Why "look up, then insert" order matters
If you inserted `x` first, then `x = 3, target = 6` would find itself and return `[0, 0]`. Looking up first guarantees the match is an *earlier* index. Duplicates like `[3, 3]` still work: the first `3` is in the map when the second arrives.

### Why one pass is enough
When we reach the second element of the answer pair, the first one is already in the map, so we always find the pair at that moment. No second pass is needed.

## Trade-offs

| | Brute force | Hash map | Sort + two pointers |
|---|---|---|---|
| Time | O(n²) | O(n) | O(n log n) |
| Extra space | O(1) | O(n) | O(n) (to keep original indices) |
| Notes | simplest | the standard answer | great when the input is **already sorted** (LeetCode 167), then O(1) space |

The lesson: **trading O(n) memory for an O(1) lookup** cuts time from O(n²) to O(n). The same idea powers 3Sum, 4Sum, Subarray Sum Equals K, and #3 Longest Substring Without Repeating Characters.

Sorting is a valid alternative, but it destroys the original positions, so you have to sort `(value, index)` pairs. That's why the hash map is the usual choice when the problem asks for indices.

## Overflow note (Java / C++)
Values and target are in `[-10⁹, 10⁹]`, so `nums[i] + nums[j]` and `target - nums[i]` stay within `±2·10⁹`, which still fits in a 32-bit `int` (max ≈ 2.147·10⁹). No `long` needed here, but it's worth checking every time.

## Test cases

| `nums` | `target` | Expected | Why it's included |
|--------|----------|----------|-------------------|
| `[2,7,11,15]` | 9 | `[0,1]` | LeetCode example 1 |
| `[3,2,4]` | 6 | `[1,2]` | an element must not pair with itself (3 + 3) |
| `[3,3]` | 6 | `[0,1]` | duplicate values |
| `[-3,4,3,90]` | 0 | `[0,2]` | negative numbers |
| `[0,4,3,0]` | 0 | `[0,3]` | zeros, pair at the far ends |
| `[1,5,9,2]` | 11 | `[2,3]` | answer is the last two elements |
| `[350,475,950,1100,775]` | 1250 | `[1,4]` | invoice-matching example from the issue notes |
| `[1000000000,-1000000000,7]` | 0 | `[0,1]` | extreme values from the constraints |

Tests sort the returned pair before comparing, since any order is accepted.
