import java.util.ArrayList;
import java.util.List;

/** Singly linked list node, same shape as LeetCode's, plus two test helpers. */
public class ListNode {
    int val;
    ListNode next;

    ListNode() {}

    ListNode(int val) { this.val = val; }

    ListNode(int val, ListNode next) { this.val = val; this.next = next; }

    /** Build a list from digits, e.g. fromArray(2, 4, 3) -> 2 -> 4 -> 3. */
    static ListNode fromArray(int... digits) {
        ListNode dummy = new ListNode();
        ListNode tail = dummy;
        for (int d : digits) {
            tail.next = new ListNode(d);
            tail = tail.next;
        }
        return dummy.next;
    }

    /** Turn a list back into a java.util.List so tests can compare with equals(). */
    static List<Integer> toList(ListNode node) {
        List<Integer> out = new ArrayList<>();
        for (; node != null; node = node.next) {
            out.add(node.val);
        }
        return out;
    }
}
