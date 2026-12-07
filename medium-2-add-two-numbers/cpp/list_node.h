#pragma once

#include <vector>

// Singly linked list node, same shape as LeetCode's.
struct ListNode {
    int val;
    ListNode* next;
    ListNode() : val(0), next(nullptr) {}
    explicit ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode* next) : val(x), next(next) {}
};

// Build a list from digits, e.g. {2, 4, 3} -> 2 -> 4 -> 3. Caller frees with freeList.
inline ListNode* fromVector(const std::vector<int>& digits) {
    ListNode dummy;
    ListNode* tail = &dummy;
    for (int d : digits) {
        tail->next = new ListNode(d);
        tail = tail->next;
    }
    return dummy.next;
}

// Turn a list back into a vector so tests can compare with ==.
inline std::vector<int> toVector(const ListNode* node) {
    std::vector<int> out;
    for (; node != nullptr; node = node->next) out.push_back(node->val);
    return out;
}

inline void freeList(ListNode* node) {
    while (node != nullptr) {
        ListNode* next = node->next;
        delete node;
        node = next;
    }
}
