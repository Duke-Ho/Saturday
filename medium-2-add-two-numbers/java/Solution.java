import java.math.BigInteger;

public class Solution {

    /*
     * 1. Iterative with a carry and a dummy head (the standard answer).
     *
     * Idea: column addition. The lists are stored ones-digit first, so
     * walking from the head is the same order you add in by hand. Each step
     * adds digit + digit + carry, writes sum % 10 and carries sum / 10.
     * Loop while EITHER list has digits OR a carry is left, so different
     * lengths and a final carry ([5] + [5] = [0, 1]) just work.
     * The dummy head means no "is this the first node?" special case.
     *
     * Time O(max(m, n)), extra space O(1) beyond the output.
     */
    public ListNode addTwoNumbers(ListNode l1, ListNode l2) {
        ListNode dummy = new ListNode();
        ListNode tail = dummy;
        int carry = 0;
        while (l1 != null || l2 != null || carry != 0) {
            int sum = carry;
            if (l1 != null) { sum += l1.val; l1 = l1.next; }
            if (l2 != null) { sum += l2.val; l2 = l2.next; }
            carry = sum / 10;
            tail.next = new ListNode(sum % 10);
            tail = tail.next;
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
    public ListNode addTwoNumbersRecursive(ListNode l1, ListNode l2) {
        return addWithCarry(l1, l2, 0);
    }

    private ListNode addWithCarry(ListNode l1, ListNode l2, int carry) {
        if (l1 == null && l2 == null && carry == 0) {
            return null;
        }
        int sum = carry + (l1 != null ? l1.val : 0) + (l2 != null ? l2.val : 0);
        ListNode node = new ListNode(sum % 10);
        node.next = addWithCarry(l1 != null ? l1.next : null,
                                 l2 != null ? l2.next : null,
                                 sum / 10);
        return node;
    }

    /*
     * 3. Convert to numbers, add, convert back.
     *
     * Idea: [2, 4, 3] means 2*1 + 4*10 + 3*100 = 342. Read each list into a
     * number, add, then peel the sum apart with % 10 and / 10.
     * A long overflows after ~19 digits and the lists can have 100, so this
     * must use BigInteger. (BigInteger.add itself does approach #1 inside,
     * just on bigger "digits".)
     *
     * Time O(m + n) digit operations (ignoring BigInteger's internals),
     * extra space O(m + n).
     */
    public ListNode addTwoNumbersConvert(ListNode l1, ListNode l2) {
        BigInteger sum = toBigInteger(l1).add(toBigInteger(l2));
        ListNode dummy = new ListNode();
        ListNode tail = dummy;
        do {  // do-while: a sum of 0 must still produce one node [0]
            BigInteger[] qr = sum.divideAndRemainder(BigInteger.TEN);
            tail.next = new ListNode(qr[1].intValue());
            tail = tail.next;
            sum = qr[0];
        } while (sum.signum() != 0);
        return dummy.next;
    }

    private BigInteger toBigInteger(ListNode node) {
        BigInteger value = BigInteger.ZERO;
        BigInteger place = BigInteger.ONE;
        for (; node != null; node = node.next) {
            value = value.add(place.multiply(BigInteger.valueOf(node.val)));
            place = place.multiply(BigInteger.TEN);
        }
        return value;
    }
}
