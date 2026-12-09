"""LeetCode 2. Add Two Numbers: three approaches."""

from typing import List, Optional


class ListNode:
    def __init__(self, val: int = 0, next: "Optional[ListNode]" = None):
        self.val = val
        self.next = next


def from_list(digits: List[int]) -> Optional[ListNode]:
    """Build a linked list from a Python list, e.g. [2, 4, 3] -> 2 -> 4 -> 3."""
    dummy = ListNode()
    tail = dummy
    for d in digits:
        tail.next = ListNode(d)
        tail = tail.next
    return dummy.next


def to_list(node: Optional[ListNode]) -> List[int]:
    """Turn a linked list back into a Python list, for easy comparison in tests."""
    out = []
    while node:
        out.append(node.val)
        node = node.next
    return out


class Solution:
    # 1. Iterative with a carry and a dummy head (the standard answer).
    #
    # Idea: column addition. The lists are stored ones-digit first, so walking
    # from the head is the same order you add in by hand. Each step adds
    # digit + digit + carry, writes sum % 10 and carries sum // 10.
    # Keep looping while EITHER list has digits OR a carry is left over, so
    # different lengths and a final carry ([5] + [5] = [0, 1]) just work.
    # The dummy head means we never need an "is this the first node?" branch.
    #
    # Time O(max(m, n)), extra space O(1) beyond the output.
    def addTwoNumbers(self, l1: Optional[ListNode], l2: Optional[ListNode]) -> Optional[ListNode]:
        dummy = ListNode()
        tail = dummy
        carry = 0
        while l1 or l2 or carry:
            total = carry
            if l1:
                total += l1.val
                l1 = l1.next
            if l2:
                total += l2.val
                l2 = l2.next
            carry, digit = divmod(total, 10)
            tail.next = ListNode(digit)
            tail = tail.next
        return dummy.next

    # 2. Recursive.
    #
    # Idea: the answer for this column is one node, and its .next is the
    # answer for "the rest of both lists, plus my carry". The base case is
    # when both lists are finished and there is no carry left.
    # Same algorithm as #1, but the call stack does the looping, so it uses
    # one stack frame per digit.
    #
    # Time O(max(m, n)), extra space O(max(m, n)) for the call stack.
    def addTwoNumbersRecursive(
        self, l1: Optional[ListNode], l2: Optional[ListNode], carry: int = 0
    ) -> Optional[ListNode]:
        if not l1 and not l2 and not carry:
            return None
        total = carry + (l1.val if l1 else 0) + (l2.val if l2 else 0)
        node = ListNode(total % 10)
        node.next = self.addTwoNumbersRecursive(
            l1.next if l1 else None, l2.next if l2 else None, total // 10
        )
        return node

    # 3. Convert to integers, add, convert back.
    #
    # Idea: the list [2, 4, 3] means 2*1 + 4*10 + 3*100 = 342. Read each list
    # into a number, add with +, then peel the sum apart with % 10 and // 10.
    # This works in Python because int has no size limit (100 digits is fine).
    # In C++/Java a 64-bit long overflows after ~19 digits, which is why this
    # is not the "real" answer: the big-int library is doing approach #1 for you.
    #
    # Time O(m + n) digit operations, extra space O(m + n) for the big ints.
    def addTwoNumbersConvert(self, l1: Optional[ListNode], l2: Optional[ListNode]) -> Optional[ListNode]:
        def to_int(node: Optional[ListNode]) -> int:
            value, place = 0, 1
            while node:
                value += node.val * place
                place *= 10
                node = node.next
            return value

        total = to_int(l1) + to_int(l2)
        dummy = ListNode()
        tail = dummy
        while True:  # do-while: a sum of 0 must still produce one node [0]
            total, digit = divmod(total, 10)
            tail.next = ListNode(digit)
            tail = tail.next
            if total == 0:
                return dummy.next
