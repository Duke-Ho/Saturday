// Dependency-free tests:
//   g++ -std=c++17 solution_test.cpp -o solution_test && ./solution_test
#include <iostream>
#include <string>
#include <vector>

#include "solution.h"

struct Case {
    std::vector<int> l1, l2, expected;
    std::string description;
    bool fitsIn64Bits;  // the convert-to-number approach only works when true
};

static int passed = 0, failed = 0;

using Method = ListNode* (*)(Solution&, const ListNode*, const ListNode*);

static std::string show(const std::vector<int>& v) {
    std::string s = "[";
    for (size_t i = 0; i < v.size(); i++) s += (i ? "," : "") + std::to_string(v[i]);
    return s + "]";
}

static void check(const std::string& name, Method method, const Case& c) {
    Solution s;
    ListNode* a = fromVector(c.l1);
    ListNode* b = fromVector(c.l2);
    ListNode* result = method(s, a, b);
    std::vector<int> actual = toVector(result);
    bool ok = actual == c.expected && toVector(a) == c.l1 && toVector(b) == c.l2;
    if (ok) {
        passed++;
    } else {
        failed++;
        std::cout << "FAIL " << name << " [" << c.description << "]: expected "
                  << show(c.expected) << " got " << show(actual) << "\n";
    }
    freeList(a);
    freeList(b);
    freeList(result);
}

int main() {
    std::vector<int> ones30(30, 1), nines30(30, 9), expected30(31, 1);
    expected30[0] = 0;

    std::vector<Case> cases = {
        {{2, 4, 3}, {5, 6, 4}, {7, 0, 8}, "example 1: 342 + 465 = 807", true},
        {{0}, {0}, {0}, "example 2: 0 + 0 = 0", true},
        {{9, 9, 9, 9, 9, 9, 9}, {9, 9, 9, 9}, {8, 9, 9, 9, 0, 0, 0, 1}, "example 3: carry ripples to a new node", true},
        {{5}, {5}, {0, 1}, "final carry needs its own node", true},
        {{1, 8}, {0}, {1, 8}, "add zero", true},
        {{0}, {7, 3}, {7, 3}, "zero on the left, l2 longer", true},
        {{9, 9}, {1}, {0, 0, 1}, "short list causes a ripple carry", true},
        {ones30, nines30, expected30, "30 digits, too big for a 64-bit long", false},
    };

    Method iterative = [](Solution& s, const ListNode* a, const ListNode* b) { return s.addTwoNumbers(a, b); };
    Method recursive = [](Solution& s, const ListNode* a, const ListNode* b) { return s.addTwoNumbersRecursive(a, b); };
    Method convert = [](Solution& s, const ListNode* a, const ListNode* b) { return s.addTwoNumbersConvert(a, b); };

    for (const Case& c : cases) {
        check("addTwoNumbers", iterative, c);
        check("addTwoNumbersRecursive", recursive, c);
        if (c.fitsIn64Bits) check("addTwoNumbersConvert", convert, c);
    }

    // Document the limit: on 30 digits the convert approach overflows and is WRONG.
    {
        Solution s;
        ListNode* a = fromVector(ones30);
        ListNode* b = fromVector(nines30);
        ListNode* result = s.addTwoNumbersConvert(a, b);
        if (toVector(result) != expected30) {
            passed++;
            std::cout << "note: addTwoNumbersConvert overflows on 30 digits, as expected (got "
                      << show(toVector(result)) << ")\n";
        } else {
            failed++;
            std::cout << "FAIL: expected addTwoNumbersConvert to overflow on 30 digits\n";
        }
        freeList(a);
        freeList(b);
        freeList(result);
    }

    std::cout << passed << " passed, " << failed << " failed\n";
    return failed == 0 ? 0 : 1;
}
