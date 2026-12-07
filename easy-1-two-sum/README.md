# 1. Two Sum (Easy)

Issue: #8 · https://leetcode.com/problems/two-sum/

| Language | Solution | Tests | Run |
|----------|----------|-------|-----|
| Java | `java/Solution.java` | `java/SolutionTest.java` | `cd java && javac *.java && java SolutionTest` |
| Python | `python/solution.py` | `python/test_solution.py` | `cd python && python3 -m unittest -v` |
| C++ | `cpp/solution.h` | `cpp/solution_test.cpp` | `cd cpp && g++ -std=c++17 solution_test.cpp -o solution_test && ./solution_test` |

Each language has five methods, and each method has a comment in the code explaining the idea behind it. The tests run every case against all five.

| # | Method | Approach | Time | Extra space |
|---|--------|----------|------|-------------|
| 1 | `twoSumBruteForce` | check every pair | O(n²) | O(1) |
| 2 | `twoSumTwoPass` | hash map, build then look up | O(n) | O(n) |
| 3 | `twoSum` | hash map, one pass (the standard answer) | O(n) | O(n) |
| 4 | `twoSumTwoPointers` | sort, then walk in from both ends | O(n log n) | O(n) |
| 5 | `twoSumBinarySearch` | sort, then binary search for each complement | O(n log n) | O(n) |

## The key insight

For each number `x`, the only partner that works is `target - x` (its **complement**). So the question isn't "which pair adds up?" but "**where is the complement?**" Every approach below is a different way of answering that question faster than a linear scan:

- brute force scans for it (O(n) per number),
- a hash map looks it up (O(1) per number),
- sorting lets you binary search for it (O(log n) per number), or rule out numbers two at a time with two pointers.

## 1. Brute force (check every pair)

Two nested loops: for every `i`, try every `j > i` and check `nums[i] + nums[j] == target`. Starting `j` at `i + 1` means an element is never paired with itself.

- **Time:** O(n²). About n²/2 pairs. For n = 10⁴ that's ~50 million checks.
- **Space:** O(1) extra.
- **Good for:** being obviously correct; a baseline to check the faster versions against.

## 2. Two-pass hash map

Pass 1 stores every value in a map `value → index`. Pass 2 looks up `target - nums[i]` for each `i`.

The catch: the map contains `nums[i]` itself, so for `[3, 2, 4]`, target 6, the `3` would find itself. You must check that the index you get back is **not `i`**. Duplicates still work: for `[3, 3]` the map keeps the last index (1), so the first `3` finds the second.

- **Time:** O(n), two passes. **Space:** O(n).
- **Good for:** being easy to reason about: build the lookup table, then use it.

## 3. One-pass hash map

Merge the two passes: walk once, and before inserting `nums[i]`, look up its complement among the numbers **already seen**.

1. `need = target - nums[i]`
2. If `need` is in the map, return `[map[need], i]`.
3. Otherwise store `map[nums[i]] = i` and move on.

Walk-through, `nums = [3, 2, 4]`, `target = 6`:

| i | x | need | in map? | map after |
|---|---|------|---------|-----------|
| 0 | 3 | 3 | no (map is empty, so 3 can't match itself) | {3: 0} |
| 1 | 2 | 4 | no | {3: 0, 2: 1} |
| 2 | 4 | 2 | **yes, index 1** | return `[1, 2]` |

- **Why one pass is enough:** when we reach the second element of the answer pair, the first one is already in the map.
- **Why "look up, then insert":** if you inserted first, `3` with target 6 would find itself and return `[0, 0]`. Looking up first means any match is an earlier index, so no `!= i` check is needed.
- **Time:** O(n), and it can stop early. **Space:** O(n).

## 4. Sort + two pointers

Sort the numbers (keeping each one's original index, because the problem wants indices). Put `left` on the smallest value and `right` on the largest.

- **Sum too small:** `nums[left]` can't be in the answer with *any* remaining number, because `right` is already the biggest one left. So `left++`.
- **Sum too big:** `nums[right]` can't be in the answer with any remaining number, because `left` is already the smallest. So `right--`.
- **Sum equal:** done.

Every step throws away one number that provably isn't in the answer, so the pointers can't skip past it.

Walk-through, sorted `[2, 7, 11, 15]`, `target = 18`: 2 + 15 = 17 (too small, left++), 7 + 15 = 22 (too big, right--), 7 + 11 = 18 ✓.

- **Time:** O(n log n) for the sort, then O(n) for the walk. **Space:** O(n) for the (value, index) pairs.
- **Good for:** sorted input. On LeetCode 167 (Two Sum II, input already sorted) you skip the sort and get **O(n) time and O(1) space**, beating the hash map. It's also the core of 3Sum.

## 5. Sort + binary search

Brute force's inner loop asks "is `target - x` anywhere to my right?". On a sorted list you can answer that with binary search in O(log n) instead of scanning. Searching only to the right of `i` (`lo = i + 1`) stops a number from matching itself and still handles duplicates.

- **Time:** O(n log n). **Space:** O(n) for the pairs.
- **Good for:** seeing how sorting speeds up brute force. Two pointers does the same job more simply, so this one is mostly a stepping stone.

## Trade-offs

| | Brute force | Two-pass map | One-pass map | Two pointers | Binary search |
|---|---|---|---|---|---|
| Time | O(n²) | O(n) | O(n) | O(n log n) | O(n log n) |
| Extra space | O(1) | O(n) | O(n) | O(n)* | O(n)* |
| Self-match guard | `j = i + 1` | `j != i` | look up before insert | `left < right` | `lo = i + 1` |

\* O(1) if the input is already sorted and you don't need original indices.

**Which to use:**

- **Unsorted input, need indices** (this problem): the one-pass hash map.
- **Sorted input, or memory is tight:** two pointers.
- **Tiny input, or checking your work:** brute force.

The big lesson: **trading O(n) memory for O(1) lookups** cuts time from O(n²) to O(n). The same idea powers 3Sum, 4Sum, Subarray Sum Equals K, and #3 Longest Substring Without Repeating Characters.

## Overflow note (Java / C++)
Values and target are in `[-10⁹, 10⁹]`, so every sum and every `target - x` stay within `±2·10⁹`, which still fits in a 32-bit `int` (max ≈ 2.147·10⁹). No `long` needed here, but it's worth checking every time.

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
