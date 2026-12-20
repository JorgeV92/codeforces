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

## [B. Cut by GCD](https://codeforces.com/contest/2297/problem/B)

Find the smallest positive `c` such that `gcd(a, c) != gcd(b, c)`. If `a == b`, the GCDs always match, so print `-1`.

### Why checking divisors is enough

The answer is the **smallest number that divides exactly one of `a` and `b`**.

- If `d` divides `a` but not `b`, choosing `c = d` gives `gcd(a, d) = d` and `gcd(b, d) < d`. The same holds with `a` and `b` swapped.
- For any valid `c`, let `d` be the larger GCD. It divides `c` and one input. If it also divided the other input, the smaller GCD would be at least `d`. So `d` works too, and `d <= c`.

### Divisor pairs in [B.cpp](B.cpp)

Start `ans` at `max(a, b)` since the larger input divides itself and cannot divide the smaller one. For each divisor `d` up to `sqrt(x)`, `check(x, y)` tests both `d` and `x / d`. Keep the smallest factor that doesn't divide `y`. Run the check in both directions.

For `12` and `24`, the only divisors that belong to exactly one input are `8` and `24`. We find `8` when we check the pair `3 × 8 = 24`, even though `8 > sqrt(24)`. So the answer is **8**, with GCDs `4` and `8`.

**Complexity** is `O(sqrt(a) + sqrt(b))` time and `O(1)` extra space per test case.

## [C. MEX and XOR](https://codeforces.com/contest/2297/problem/C)

Starting with `[0, 1, ..., n - 1]`, remove as few numbers as possible so the XOR of the remaining numbers equals their MEX, the smallest missing nonnegative integer.

### Computing the XOR in at most three steps

Each pair `(2k, 2k + 1)` has XOR `1` because the numbers differ only in the last bit. Two such pairs cancel since `1 ^ 1 = 0`. So [C.cpp](C.cpp) skips every complete block of four and XORs only the last `n % 4` numbers.

| `n % 4` | Numbers left after cancelling blocks | Original XOR (`total`) |
| --- | --- | --- |
| 0 | None | `0` |
| 1 | `n - 1` | `n - 1` |
| 2 | `n - 2, n - 1` | `1` |
| 3 | `n - 3, n - 2, n - 1` | `1 ^ (n - 1) = n` |

### Why two removals always suffice

- **Zero removals** work when `total == n`, since the initial MEX is `n`.
- **One removal** of any `x` makes the MEX `x` and the XOR `total ^ x`. XOR both sides of `total ^ x = x` with `x` to get `total = 0`. This also covers `n = 1`, where removing `0` leaves an empty array.
- **Two removals** are enough in every remaining case. The table gives `0 < total < n`, so both `0` and `total` are in the array. Removing `0` makes the MEX zero, and removing `total` cancels the XOR.

For `n = 5`, the first four numbers cancel, leaving `total = 4`. Remove `0` and `4` to get `[1, 2, 3]`. Its XOR and MEX are both `0`.

**Complexity** is `O(1)` time and `O(1)` extra space per test case.

## [D1. Add and Protect (easy version)](https://codeforces.com/contest/2297/problem/D1)

Each move protects one element and adds `1` modulo `m` to every other element. Find the largest sum you can reach after any number of moves, including zero.

### What stays the same?

Each move adds `n - 1` to the sum, then subtracts `m` for every element that wraps around. Both changes are multiples of `g = gcd(n - 1, m)`, so **the sum always has the same remainder modulo `g`**.

If every element were `m - 1`, the sum would be `limit = n * (m - 1)`. To match the original remainder, we must subtract at least `loss = (limit - sum) % g`. So [D1.cpp](D1.cpp) prints **`limit - loss`**.

### Why we can reach that sum

1. **Match the target sum modulo `m`.** Each move advances the sum by `n - 1` modulo `m`. This visits all `m / g` remainders that agree with the original sum modulo `g`, since `(n - 1) / g` and `m / g` are coprime.
2. **Fill the first `n - 1` positions.** Protect the last element once, then protect position `i` exactly `m - 1` times. Modulo `m`, the last element loses one, `a[i]` gains one, and every other element stays unchanged. Repeat this transfer until each of the first `n - 1` elements equals `m - 1`.

Transfers preserve the sum modulo `m`, so the last element must be `m - 1 - loss`. This is a valid value because `0 <= loss < g <= m`.

For `m = 6` and `[0, 0, 0, 3]`, the sum must stay divisible by `gcd(3, 6) = 3`. The limit is `20`, so the answer is **18**. Protecting the last element five times gives `[5, 5, 5, 3]`.

**Complexity** is `O(n + log m)` time and `O(1)` extra space per test case.

## [D2. Add and Protect (hard version)](https://codeforces.com/contest/2297/problem/D2)

D2 also asks how many times to protect each index, with `0 <= c[i] < m`. Use D1's maximum `ans` and aim for `m - 1` everywhere except the last position, where the target is `m - 1 - loss`. If `n = 1`, the element never changes, so print its value and a count of `0`.

### Find the total number of moves modulo `m`

Each move adds `n - 1` to the sum modulo `m`. So we need a `shift` satisfying

```text
(n - 1) * shift ≡ ans - sum  (mod m)
```

[D2.cpp](D2.cpp) starts with `gain = ans - sum` and adds `m` until `gain` is divisible by `n - 1`. Then `shift = gain / (n - 1)`. This takes at most `(n - 1) / g` checks because adding `m` cycles through every multiple of `g = gcd(n - 1, m)` modulo `n - 1`, and `gain` is already a multiple of `g`.

### Recover the protection counts

Each protection skips one increment. Index `i` ends at `a[i] + shift - c[i]` modulo `m`, so choose

```cpp
c[i] = (a[i] + shift - target[i] + m) % m;
```

The counts sum to `sum + n * shift - ans` modulo `m`. By the equation above, this equals `shift` modulo `m`, so the counts produce exactly the target array.

For `m = 6` and `[1, 2, 3, 4, 4]`, D1 gives **24**. The required gain is `24 - 14 = 10`. Add `6` once to get `16`, then divide by `4` to get `shift = 4`. The counts `[0, 1, 2, 3, 4]` give `10` moves, equivalent to `4` modulo `6`, and produce `[5, 5, 5, 5, 4]`.

**Complexity** is `O(n)` time and `O(n)` space per test case.

## [E. Array Generator](https://codeforces.com/contest/2297/problem/E)

Construct arrays whose pairwise longest common prefix (LCP) lengths match `p`. Use the smallest possible `k` with all values in `[1, k]`, or print `No` if the matrix is impossible.

Each array needs at least `S[i] = max(p[i])` elements to match its longest required prefix. The total length limit is the sum of these minimums, so **every length is forced**. A zero row gives an empty array.

### Copy the longest shared prefix

[E.cpp](E.cpp) fills the first array with ones. For each later array `i`, choose the earlier array `best` that maximizes `d = p[i][best]`. Copy its first `d` elements. Every other earlier array `j` must satisfy

```text
p[i][j] = min(d, p[best][j])
```

If `j` stops matching `best` before `d`, it must stop matching `i` at the same place. Otherwise it shares at least `d` elements with `i`, and a longer match would contradict our choice of `best`. A failed check means the matrix is impossible.

### Why `k` is minimal

If `i` ends at `d`, it's complete. Otherwise, look at the next values of earlier arrays that share this prefix and continue past it. Reusing any of those values would give a match longer than `d`.

Number the branches at each prefix `1, 2, ...` as they appear. After taking a new branch, fill the rest with ones. A prefix with `r` branches forces `r` distinct values, and we can reuse those values at every other prefix. So **the largest branch count is the minimum `k`**, with `k = 1` if all arrays are empty.

For five arrays, suppose pairs `(1, 2)` and `(3, 4)` each share two elements, and every other pair shares one. We get `[1, 1]`, `[1, 1]`, `[1, 2]`, `[1, 2]`, and `[1]`. The fifth array ends before the split, so two labels suffice.

**Complexity** is `O(n² + Sp)` time and space, where `Sp` is the sum of the row maxima.
