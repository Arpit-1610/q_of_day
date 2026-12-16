# Question of the Day — 14-12-2026

## Problem Set: Data Structures & Algorithms Practice

Solve the following **five** problems. Each one is hosted on an online judge, so read the full statement at the given link, implement your solution in the language of your choice, and verify it against the sample cases below before submitting.

| # | Problem | Platform | Topic | Link |
|---|---------|----------|-------|------|
| 1 | Panoramix's Prediction (80A) | Codeforces | Math, Prime Numbers | https://codeforces.com/contest/80/problem/A |
| 2 | Series of Crimes (181A) | Codeforces | Implementation, Grid | https://codeforces.com/contest/181/problem/A |
| 3 | GCD vs LCM (1665A) | Codeforces | Constructive, Number Theory | https://codeforces.com/contest/1665/problem/A |
| 4 | Reverse Integer (7) | LeetCode | Math, Overflow Handling | https://leetcode.com/problems/reverse-integer/description/ |
| 5 | Frequency of the Most Frequent Element (1838) | LeetCode | Sorting, Sliding Window | https://leetcode.com/problems/frequency-of-the-most-frequent-element/description/ |

---

## Problem 1: Panoramix's Prediction

🔗 https://codeforces.com/contest/80/problem/A

### Problem Statement
Given two integers `n` and `m`, where `n` is a prime number, determine whether `m` is the **next prime number** after `n` (i.e., the smallest prime strictly greater than `n`).

### Requirements
- Read `n` and `m` from input.
- Find the smallest prime greater than `n`.
- Print `YES` if it equals `m`, otherwise print `NO`.

### Constraints & Edge Cases
- `2 ≤ n < m ≤ 50`, and `n` is guaranteed to be prime.
- `m` itself may not be prime (e.g., `n = 7`, `m = 9`).
- `m` may be prime but not the *next* prime (e.g., `n = 2`, `m = 5`).

### Sample Cases
```text
Input:  3 5      Output: YES
Input:  7 11     Output: YES
Input:  7 9      Output: NO
```

---

## Problem 2: Series of Crimes

🔗 https://codeforces.com/contest/181/problem/A

### Problem Statement
You are given an `n × m` grid representing a city map. Exactly **three** of the four corners of an axis-parallel rectangle are marked with `*`; all other cells are `.`. Find the position of the **fourth corner**.

### Requirements
- Read `n`, `m`, and the grid.
- Locate the three `*` cells.
- Output the `row column` (1-indexed) of the missing corner.

### Constraints & Edge Cases
- `2 ≤ n, m ≤ 100`.
- The rectangle's sides are parallel to the grid axes.
- Hint: the missing row is the one that appears an odd number of times among the star rows, and likewise for the column.

### Sample Cases
```text
Input:
3 2
.*
..
**
Output: 1 1

Input:
3 3
*.*
...
*..
Output: 3 3
```

---

## Problem 3: GCD vs LCM

🔗 https://codeforces.com/contest/1665/problem/A

### Problem Statement
Given an integer `n`, find four **positive** integers `a, b, c, d` such that:

- `a + b + c + d = n`
- `gcd(a, b) = lcm(c, d)`

### Requirements
- Handle multiple test cases (`t` up to `10^4`).
- For each `n`, print any valid quadruple `a b c d`.

### Constraints & Edge Cases
- `4 ≤ n ≤ 10^9`.
- A valid answer always exists. Any correct answer is accepted.
- Avoid brute force; look for a constant-time construction.

### Sample Cases
```text
Input:
2
4
7

Valid Output (one of many):
1 1 1 1
1 1 1 4
```

---

## Problem 4: Reverse Integer

🔗 https://leetcode.com/problems/reverse-integer/description/

### Problem Statement
Given a signed 32-bit integer `x`, return `x` with its digits reversed. If reversing causes the value to go outside the signed 32-bit range `[-2^31, 2^31 - 1]`, return `0`.

### Requirements
- Preserve the sign of the number.
- Return `0` on overflow.
- Assume the environment does **not** allow storing 64-bit integers.

### Constraints & Edge Cases
- `-2^31 ≤ x ≤ 2^31 - 1`.
- Trailing zeros disappear after reversal (`120 → 21`).
- Check for overflow *before* appending the next digit.

### Sample Cases
```text
Input: x = 123      Output: 321
Input: x = -123     Output: -321
Input: x = 120      Output: 21
```

---

## Problem 5: Frequency of the Most Frequent Element

🔗 https://leetcode.com/problems/frequency-of-the-most-frequent-element/description/

### Problem Statement
Given an integer array `nums` and an integer `k`, you may perform at most `k` operations, where each operation increments one element by `1`. Return the **maximum possible frequency** of any element after performing at most `k` operations.

### Requirements
- Return the highest achievable count of equal elements.
- Aim for better than brute force (target `O(n log n)`).

### Constraints & Edge Cases
- `1 ≤ nums.length ≤ 10^5`
- `1 ≤ nums[i] ≤ 10^5`
- `1 ≤ k ≤ 10^5`
- Watch for integer overflow in window sums (use 64-bit types in C++/Java).
- Hint: sort the array, then use a sliding window.

### Sample Cases
```text
Input: nums = [1,2,4], k = 5          Output: 3
Input: nums = [1,4,8,13], k = 5       Output: 2
Input: nums = [3,9,6], k = 2          Output: 1
```

---

## General Guidelines

- **Correctness first**: test against the sample cases, then your own edge cases (smallest and largest inputs).
- **Complexity**: state the time and space complexity of each solution.
- **Reproducibility**: keep solutions deterministic and free of hard-coded outputs.
- **Submission**: submit on the original platform and note the verdict (e.g., `Accepted`).
