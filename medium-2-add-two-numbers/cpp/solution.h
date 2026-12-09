#pragma once

#include "list_node.h"

class Solution {
public:
    /*
     * 1. Iterative with a carry and a dummy head (the standard answer).
     *
     * Idea: column addition. The lists are stored ones-digit first, so
     * walking from the head is the same order you add in by hand. Each step
     * adds digit + digit + carry, writes sum % 10 and carries sum / 10.
     * Loop while EITHER list has digits OR a carry is left, so different
     * lengths and a final carry ([5] + [5] = [0, 1]) just work.
     * The dummy head lives on the stack: it only exists so we never need an
     * "is this the first node?" branch. We return dummy.next.
     *
     * Time O(max(m, n)), extra space O(1) beyond the output.
     */
    ListNode* addTwoNumbers(const ListNode* l1, const ListNode* l2) {
        ListNode dummy;
        ListNode* tail = &dummy;
        int carry = 0;
        while (l1 != nullptr || l2 != nullptr || carry != 0) {
            int sum = carry;
            if (l1 != nullptr) { sum += l1->val; l1 = l1->next; }
            if (l2 != nullptr) { sum += l2->val; l2 = l2->next; }
            carry = sum / 10;
            tail->next = new ListNode(sum % 10);
            tail = tail->next;
        }
        return dummy.next;
    }

    /*
     * 2. Recursive.
     *
     * Idea: the answer for this column is one node, and its next is the
     * answer for "the rest of both lists, plus my carry". Base case: both
     * lists finished and no carry. Same algorithm as #1, but the call stack
     * does the looping, so it costs one stack frame per digit.
     *
     * Time O(max(m, n)), extra space O(max(m, n)) for the call stack.
     */
    ListNode* addTwoNumbersRecursive(const ListNode* l1, const ListNode* l2, int carry = 0) {
        if (l1 == nullptr && l2 == nullptr && carry == 0) return nullptr;
        int sum = carry + (l1 ? l1->val : 0) + (l2 ? l2->val : 0);
        ListNode* node = new ListNode(sum % 10);
        node->next = addTwoNumbersRecursive(l1 ? l1->next : nullptr,
                                            l2 ? l2->next : nullptr,
                                            sum / 10);
        return node;
    }

    /*
     * 3. Convert to numbers, add, convert back.
     *
     * Idea: [2, 4, 3] means 2*1 + 4*10 + 3*100 = 342. Read each list into a
     * number, add, then peel the sum apart with % 10 and / 10.
     *
     * WARNING: C++ has no built-in big integer. unsigned long long tops out
     * at about 1.8 * 10^19, so this is only correct while the SUM has at most
     * 19 digits. LeetCode allows 100 digits, so this would fail there (the
     * tests show it giving a wrong answer on 30 digits). It's here to show
     * WHY the digit-by-digit approach exists, not as a submission.
     *
     * Time O(m + n), extra space O(1) beyond the output; correct only for small inputs.
     */
    ListNode* addTwoNumbersConvert(const ListNode* l1, const ListNode* l2) {
        unsigned long long sum = toNumber(l1) + toNumber(l2);  // silently wraps on overflow
        ListNode dummy;
        ListNode* tail = &dummy;
        do {  // do-while: a sum of 0 must still produce one node [0]
            tail->next = new ListNode(static_cast<int>(sum % 10));
            tail = tail->next;
            sum /= 10;
        } while (sum != 0);
        return dummy.next;
    }

private:
    static unsigned long long toNumber(const ListNode* node) {
        unsigned long long value = 0, place = 1;
        for (; node != nullptr; node = node->next) {
            value += node->val * place;
            place *= 10;
        }
        return value;
    }
};
