# [Codeforces Round 1141 (Div. 2) · Contest 2297](https://codeforces.com/contest/2297)

## [A. Insert a Number](https://codeforces.com/contest/2297/problem/A)

For each prefix of `a` independently, insert `x` exactly once to maximize the sum of the running maxima. For example, `[2, 1, 4]` costs `2 + 2 + 4 = 8`.

### Why only the two ends matter

Imagine inserting `x` somewhere in the middle.

- If every earlier value is smaller than `x`, moving `x` to the **front** raises the earlier running maxima to `x`. All later maxima stay the same.
- If an earlier value is at least `x`, inserting `x` just repeats the running maximum at that position. Moving `x` to the **end** repeats the largest value in the prefix, which is at least as good.

### One pass through [A.cpp](A.cpp)

As each number arrives, update the running maximum `curmax` and add it to `pref`, the cost before insertion.

- **Front** (`sum`) starts at `x`. Each new number adds `max(curmax, x)` because every prefix includes `x`.
- **End** (`b`) keeps the original cost and adds one final maximum, giving `pref + max(curmax, x)`.

Print `max(sum, b)` for each prefix. With `x = 4`, the best position changes as the prefix grows.

| Prefix | Front | End | Answer |
| --- | --- | --- | ---: |
| `[1]` | 4 + 4 | 1 + 4 | **8** |
| `[1, 5]` | 4 + 4 + 5 | 1 + 5 + 5 | **13** |
| `[1, 5, 9]` | 4 + 4 + 5 + 9 | 1 + 5 + 9 + 9 | **24** |

**Complexity** is `O(n)` time and `O(1)` extra space per test case.
