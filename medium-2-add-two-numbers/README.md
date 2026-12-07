# 2. Add Two Numbers (Medium)

Issue: #10 · https://leetcode.com/problems/add-two-numbers/

| Language | Solution | Tests | Run |
|----------|----------|-------|-----|
| Java | `java/Solution.java`, `java/ListNode.java` | `java/SolutionTest.java` | `cd java && javac *.java && java SolutionTest` |
| Python | `python/solution.py` | `python/test_solution.py` | `cd python && python3 -m unittest -v` |
| C++ | `cpp/solution.h`, `cpp/list_node.h` | `cpp/solution_test.cpp` | `cd cpp && g++ -std=c++17 solution_test.cpp -o solution_test && ./solution_test` |

Each language has the same three methods, each with a comment in the code explaining the idea. The tests run every case against all three (and check that the input lists are not modified).

| # | Method | Approach | Time | Extra space |
|---|--------|----------|------|-------------|
| 1 | `addTwoNumbers` | iterative, carry + dummy head (the standard answer) | O(max(m, n)) | O(1) beyond the output |
| 2 | `addTwoNumbersRecursive` | recursion, one call per column | O(max(m, n)) | O(max(m, n)) call stack |
| 3 | `addTwoNumbersConvert` | list → number, add, number → list | O(m + n) | big int: O(m + n) |

A fourth approach (in place, reusing `l1`'s nodes) is explained in the issue but not coded, since it modifies the input.

## The key insight

This is **column addition from grade school**. The lists store the digits in **reverse** (`[2,4,3]` is 342), so the head of each list is the **ones** column, exactly where you start adding by hand. Walk both lists together and for each column:

```text
sum   = (l1 digit or 0) + (l2 digit or 0) + carry
digit = sum % 10    → new node
carry = sum / 10    → 0 or 1, into the next column
```

Keep going while **either list has digits or there's a carry left**. That one loop condition handles both tricky cases: lists of different lengths, and a final carry that needs its own node (`[5] + [5] = [0,1]`).

## 1. Iterative with a carry and a dummy head

```text
dummy → (result nodes get appended here)
tail = dummy
while l1 or l2 or carry:
    sum = carry + val(l1) + val(l2);  advance l1, l2
    tail.next = Node(sum % 10);  tail = tail.next
    carry = sum / 10
return dummy.next
```

Walk-through, `[2,4,3] + [5,6,4]`:

| column | l1 | l2 | carry in | sum | write | carry out |
|---|---|---|---|---|---|---|
| ones | 2 | 5 | 0 | 7 | 7 | 0 |
| tens | 4 | 6 | 0 | 10 | 0 | 1 |
| hundreds | 3 | 4 | 1 | 8 | 8 | 0 |

Result `[7,0,8]` = 807.

- **Why a dummy head:** without it, the first node needs special handling (`if head is null: head = node else tail.next = node`). The dummy is a fake first node so every append looks the same. Return `dummy.next`. This trick shows up in almost every "build a new linked list" problem (merge two sorted lists, partition list, ...).
- **Time:** O(max(m, n)), one pass. **Space:** O(1) beyond the answer list.

## 2. Recursive

"Add two lists" = "make one node for this column" + "add the rest of the lists, passing the carry down".

```text
add(l1, l2, carry):
    if no l1, no l2, carry == 0: return null      ← base case
    sum  = carry + val(l1) + val(l2)
    node = Node(sum % 10)
    node.next = add(next(l1), next(l2), sum / 10)
    return node
```

- Same algorithm as #1, but the call stack does the looping. No dummy head needed, because each call returns the head of its own piece.
- **Space:** one stack frame per column, so O(max(m, n)). At most 101 frames here, which is fine. For million-digit numbers it could overflow the stack, which is why the iterative version is the default.
- **Good for:** practicing linked-list recursion; very close to how you'd describe the problem in words.

## 3. Convert to numbers, add, convert back

Digit `i` is worth `10^i`, so `[2,4,3]` = 2·1 + 4·10 + 3·100 = 342. Read both lists into numbers, add them, then peel the sum apart with `% 10` and `/ 10` to build the answer (use a do-while so a sum of 0 still gives `[0]`).

**The catch is size.** Lists can be 100 digits long; a 64-bit integer holds about 19.

| Language | What we use | Works for 100 digits? |
|---|---|---|
| Python | built-in `int` (unlimited size) | ✅ yes |
| Java | `java.math.BigInteger` | ✅ yes |
| C++ | `unsigned long long` (no big int in the standard library) | ❌ no, wraps silently past ~19 digits |

The C++ test suite runs approach 3 only on cases that fit in 64 bits, and has one extra check that **shows it giving a wrong answer on 30 digits**. That's the lesson: the "obvious" solution breaks, and a big-integer library is just approach #1 done for you on bigger chunks.

## Trade-offs at a glance

| | Iterative | Recursive | Convert |
|---|---|---|---|
| Handles 100 digits | yes | yes | only with a big-int type |
| Extra memory | O(1) | O(n) stack | O(n) big ints |
| Interview answer | ⭐ yes | good follow-up | explain why it fails |

## Test cases

| # | l1 | l2 | Expected | What it checks |
|---|----|----|----------|----------------|
| 1 | `[2,4,3]` | `[5,6,4]` | `[7,0,8]` | example 1: 342 + 465 = 807 |
| 2 | `[0]` | `[0]` | `[0]` | example 2: zero still makes one node |
| 3 | `[9,9,9,9,9,9,9]` | `[9,9,9,9]` | `[8,9,9,9,0,0,0,1]` | example 3: carry ripples through, adds a node |
| 4 | `[5]` | `[5]` | `[0,1]` | final carry needs its own node |
| 5 | `[1,8]` | `[0]` | `[1,8]` | adding zero |
| 6 | `[0]` | `[7,3]` | `[7,3]` | second list longer |
| 7 | `[9,9]` | `[1]` | `[0,0,1]` | short list, carry ripples past its end |
| 8 | 30 × `1` | 30 × `9` | `[0,1,1,…,1]` (31 digits) | too big for 64 bits (C++ convert is expected to fail here) |

## Related problems

- **445. Add Two Numbers II:** digits in normal order. Reverse the lists first, or push digits onto stacks.
- **415. Add Strings**, **67. Add Binary:** the same carry loop on strings.
- **21. Merge Two Sorted Lists:** another dummy-head problem.
