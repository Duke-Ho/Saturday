# 412. Fizz Buzz (Easy)

Issue: #2 · https://leetcode.com/problems/fizz-buzz/

| Language | Solution | Tests | Run |
|----------|----------|-------|-----|
| Java | `java/Solution.java` | `java/SolutionTest.java` | `cd java && javac *.java && java SolutionTest` |
| Python | `python/solution.py` | `python/test_solution.py` | `cd python && python3 -m unittest -v` |

Approach: loop 1..n and check `i % 15` first, because a number divisible by both 3 and 5 is divisible by their least common multiple, 15. Time O(n), space O(n) for the output.
