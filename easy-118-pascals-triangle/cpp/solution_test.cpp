// Run: g++ -std=c++17 solution_test.cpp -o solution_test && ./solution_test
#include <functional>
#include <iostream>
#include <string>
#include <vector>

#include "solution.h"

using Triangle = std::vector<std::vector<int>>;

static int passed = 0;
static int failures = 0;

static void expect(const std::string& name, const std::string& what, bool ok) {
    if (ok) {
        passed++;
        std::cout << "PASS " << name << " " << what << "\n";
    } else {
        failures++;
        std::cout << "FAIL " << name << " " << what << "\n";
    }
}

// Row r must be C(r, 0..r) and sum to 2^r. The reference is computed
// independently with Pascal's rule on 64-bit integers.
static bool matchesBinomials(const Triangle& tri, int n) {
    if (static_cast<int>(tri.size()) != n) return false;
    std::vector<long long> ref(n, 0);
    for (int r = 0; r < n; r++) {
        for (int k = r; k >= 0; k--) ref[k] = (k == 0 || k == r) ? 1 : ref[k] + ref[k - 1];
        if (static_cast<int>(tri[r].size()) != r + 1) return false;
        long long sum = 0;
        for (int k = 0; k <= r; k++) {
            if (tri[r][k] != ref[k]) return false;
            sum += tri[r][k];
        }
        if (sum != (1LL << r)) return false;
    }
    return true;
}

static void check(const std::string& name, const std::function<Triangle(int)>& f) {
    const Triangle five = {{1}, {1, 1}, {1, 2, 1}, {1, 3, 3, 1}, {1, 4, 6, 4, 1}};
    Triangle six = five;
    six.push_back({1, 5, 10, 10, 5, 1});

    expect(name, "numRows=5 (example 1)", f(5) == five);
    expect(name, "numRows=1 (example 2)", f(1) == Triangle{{1}});
    expect(name, "numRows=2 (edges only)", f(2) == Triangle{{1}, {1, 1}});
    expect(name, "numRows=6", f(6) == six);
    Triangle thirty = f(30);
    expect(name, "numRows=30 matches C(r,k), rows sum to 2^r", matchesBinomials(thirty, 30));
    expect(name, "numRows=30 largest entry C(29,14)=77558760",
           thirty.size() == 30 && thirty[29][14] == 77558760);
}

int main() {
    Solution s;
    check("generate         ", [&](int n) { return s.generate(n); });
    check("generateFormula  ", [&](int n) { return s.generateFormula(n); });
    check("generateRecursive", [&](int n) { return s.generateRecursive(n); });

    bool agree = true;
    for (int n = 1; n <= 30; n++) {
        Triangle a = s.generate(n);
        if (a != s.generateFormula(n) || a != s.generateRecursive(n)) agree = false;
    }
    expect("all methods agree", "numRows=1..30", agree);

    std::cout << passed << " passed, " << failures << " failed\n";
    return failures > 0 ? 1 : 0;
}
