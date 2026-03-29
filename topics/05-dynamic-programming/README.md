# Topic 5: Dynamic Programming

## What is Dynamic Programming?

Dynamic Programming (DP) is an optimization technique that solves complex problems by breaking them into simpler **overlapping subproblems**, solving each subproblem only once, and storing the results for future use.

Two key properties make a problem suitable for DP:

### 1. Overlapping Subproblems

The same smaller problems are solved multiple times. For example, computing `fib(5)` requires `fib(4)` and `fib(3)`, but `fib(4)` also requires `fib(3)`. Without DP, `fib(3)` gets computed twice (and the duplication explodes exponentially for larger inputs).

### 2. Optimal Substructure

An optimal solution to the problem can be constructed from optimal solutions to its subproblems. For example, the shortest path from A to C through B is the shortest path from A to B plus the shortest path from B to C.

---

## How to Think About DP

Every DP problem boils down to three things:

### Step 1: Define the State

What information do you need to uniquely describe a subproblem?

- `dp[i]` = answer for the first `i` elements
- `dp[i][j]` = answer considering items `1..i` with capacity `j`
- `dp[i][j]` = answer for substring `s[i..j]`

The state should be the **minimum** set of parameters that fully describes where you are in the problem.

### Step 2: Find the Transition (Recurrence)

How does the answer to the current state relate to answers of smaller states?

```
dp[i] = min(dp[i-1], dp[i-2]) + cost[i]    // take min of two previous states
dp[i][w] = max(dp[i-1][w], dp[i-1][w - wt[i]] + val[i])  // knapsack: take or skip
```

This is the hardest part. Ask yourself: "What was the **last** decision I made, and what subproblem remains after that decision?"

### Step 3: Identify Base Cases

What are the smallest subproblems you can solve directly?

```
dp[0] = 1       // one way to make sum 0 (use nothing)
dp[0][0] = 0    // zero cost with zero items and zero capacity
```

---

## Top-Down (Memoization) vs Bottom-Up (Tabulation)

### Top-Down: Recursion + Memoization

Write the natural recursive solution, then cache results.

```cpp
int memo[MAXN];
memset(memo, -1, sizeof(memo));

int solve(int n) {
    if (n <= 1) return n;              // base case
    if (memo[n] != -1) return memo[n]; // already computed
    return memo[n] = solve(n-1) + solve(n-2);  // store and return
}
```

**Pros:** Only computes states that are actually needed. Easier to write when the recurrence is complex.

**Cons:** Recursion overhead and potential stack overflow for deep recursion.

### Bottom-Up: Iterative Tabulation

Fill a table iteratively from base cases up to the answer.

```cpp
int dp[MAXN];
dp[0] = 0; dp[1] = 1;  // base cases

for (int i = 2; i <= n; i++) {
    dp[i] = dp[i-1] + dp[i-2];  // transition
}
// answer is dp[n]
```

**Pros:** No recursion overhead. Often faster in practice. Easier to optimize space.

**Cons:** Must figure out the correct order to fill states. May compute states you never need.

### Which to Use?

In competitive programming, **bottom-up is preferred** for most problems because:
- It avoids stack overflow issues
- It is generally faster
- Space optimization (rolling array) is straightforward

Use top-down when:
- The state space is sparse (many states are never visited)
- The recurrence is complex and hard to order iteratively
- You want a quick implementation and stack depth is not an issue

---

## Common DP Patterns

### 1. Coin Change / Sum DP

**Problem:** Given coins, how many ways (or minimum coins) to make a target sum?

**State:** `dp[s]` = answer for sum `s`

**Transition:**
- Ways (order matters): `dp[s] += dp[s - coin]` for each coin
- Ways (order doesn't matter): iterate coins in outer loop
- Minimum coins: `dp[s] = min(dp[s], dp[s - coin] + 1)`

### 2. 0/1 Knapsack

**Problem:** Given items with weight and value, maximize value within weight capacity.

**State:** `dp[i][w]` = max value using first `i` items with capacity `w`

**Transition:** `dp[i][w] = max(dp[i-1][w], dp[i-1][w - wt[i]] + val[i])`

Can be optimized to 1D by iterating capacity in **reverse**:
```cpp
for (int i = 0; i < n; i++)
    for (int w = W; w >= wt[i]; w--)
        dp[w] = max(dp[w], dp[w - wt[i]] + val[i]);
```

### 3. Longest Increasing Subsequence (LIS)

**O(n^2) approach:** `dp[i]` = length of LIS ending at index `i`.

**O(n log n) approach:** Maintain a list where `tails[k]` = smallest tail element of any increasing subsequence of length `k+1`. Use binary search to update.

### 4. Grid DP

**Problem:** Count paths or find min-cost path in a grid.

**State:** `dp[i][j]` = answer for cell `(i, j)`

**Transition:** `dp[i][j] = dp[i-1][j] + dp[i][j-1]` (for counting paths)

---

## Solved Problems

| # | Problem | Source | Key Concept | Difficulty |
|---|---------|--------|-------------|------------|
| 1 | [Dice Combinations](https://cses.fi/problemset/task/1633) | CSES | Basic sum DP | Easy |
| 2 | [Minimizing Coins](https://cses.fi/problemset/task/1634) | CSES | Unbounded coin change (min) | Easy |
| 3 | [Coin Combinations I](https://cses.fi/problemset/task/1635) | CSES | Coin change (order matters) | Easy |
| 4 | [Coin Combinations II](https://cses.fi/problemset/task/1636) | CSES | Coin change (order doesn't matter) | Easy |
| 5 | [Removing Digits](https://cses.fi/problemset/task/1637) | CSES | Min steps DP | Easy |
| 6 | [Grid Paths](https://cses.fi/problemset/task/1638) | CSES | Grid DP with obstacles | Easy |
| 7 | [Book Shop](https://cses.fi/problemset/task/1158) | CSES | 0/1 Knapsack | Medium |
| 8 | [Money Sums](https://cses.fi/problemset/task/1745) | CSES | Subset sum (all reachable) | Medium |
| 9 | [Edit Distance](https://cses.fi/problemset/task/1639) | CSES | Classic edit distance | Medium |
| 10 | [Rectangle Cutting](https://cses.fi/problemset/task/1744) | CSES | Interval DP | Medium |
| 11 | [Longest Increasing Subsequence](https://cses.fi/problemset/task/1145) | CSES | LIS in O(n log n) | Medium |
| 12 | [Frog 1](https://atcoder.jp/contests/dp/tasks/dp_a) | AtCoder DP | Linear DP | Easy |
| 13 | [Frog 2](https://atcoder.jp/contests/dp/tasks/dp_b) | AtCoder DP | Linear DP with variable jump | Easy |
| 14 | [Knapsack 1](https://atcoder.jp/contests/dp/tasks/dp_d) | AtCoder DP | 0/1 Knapsack | Medium |
| 15 | [Two Sets II](https://cses.fi/problemset/task/1093) | CSES | Subset sum counting | Medium |

---

## Practice Problems

| # | Problem | Source | Key Concept | Difficulty |
|---|---------|--------|-------------|------------|
| 1 | [Increasing Subsequence](https://cses.fi/problemset/task/1145) | CSES | LIS | Medium |
| 2 | [Projects](https://cses.fi/problemset/task/1140) | CSES | DP + sorting + binary search | Medium |
| 3 | [Elevator Rides](https://cses.fi/problemset/task/1653) | CSES | Bitmask DP | Hard |
| 4 | [Counting Towers](https://cses.fi/problemset/task/2413) | CSES | DP on structure | Medium |
| 5 | [Counting Numbers](https://cses.fi/problemset/task/2220) | CSES | Digit DP | Hard |
| 6 | [Array Description](https://cses.fi/problemset/task/1746) | CSES | DP with adjacent constraint | Medium |
| 7 | [Counting Tilings](https://cses.fi/problemset/task/2181) | CSES | Profile / bitmask DP | Hard |
| 8 | [Vacation (C)](https://atcoder.jp/contests/dp/tasks/dp_c) | AtCoder DP | DP with exclusion | Easy |
| 9 | [Knapsack 2 (E)](https://atcoder.jp/contests/dp/tasks/dp_e) | AtCoder DP | Knapsack by value | Medium |
| 10 | [LCS (F)](https://atcoder.jp/contests/dp/tasks/dp_f) | AtCoder DP | Longest common subsequence | Medium |
| 11 | [Longest Path (G)](https://atcoder.jp/contests/dp/tasks/dp_g) | AtCoder DP | DP on DAG | Medium |
| 12 | [Grid 1 (H)](https://atcoder.jp/contests/dp/tasks/dp_h) | AtCoder DP | Grid DP | Easy |
| 13 | [Coins (I)](https://atcoder.jp/contests/dp/tasks/dp_i) | AtCoder DP | Probability DP | Medium |
| 14 | [Sushi (J)](https://atcoder.jp/contests/dp/tasks/dp_j) | AtCoder DP | Expected value DP | Hard |
| 15 | [Stones (K)](https://atcoder.jp/contests/dp/tasks/dp_k) | AtCoder DP | Game theory DP | Easy |
| 16 | [Minimize the Thickness](https://codeforces.com/contest/1741/problem/C) | CF 1741C | Prefix sum + DP | 1100 |
| 17 | [Yet Another Array Restoration](https://codeforces.com/contest/1409/problem/C) | CF 1409C | Brute force / DP | 1200 |
| 18 | [Anu Has a Function](https://codeforces.com/contest/1300/problem/C) | CF 1300C | Greedy / bit manipulation | 1200 |
| 19 | [Ball in Berland](https://codeforces.com/contest/1475/problem/C) | CF 1475C | Combinatorics | 1400 |
| 20 | [Kefa and Company](https://codeforces.com/contest/580/problem/B) | CF 580B | Two pointers / sliding window | 1500 |
| 21 | [Infinity Table](https://codeforces.com/contest/1560/problem/C) | CF 1560C | Math / pattern | 800 |
| 22 | [Aerodynamic](https://codeforces.com/contest/1300/problem/D) | CF 1300D | Geometry / observation | 1300 |
| 23 | [Even-Odd Increments](https://codeforces.com/contest/1744/problem/B) | CF 1744B | Implementation | 800 |
| 24 | [Can I Square?](https://codeforces.com/contest/1915/problem/C) | CF 1915C | Prefix sum | 800 |
| 25 | [Prepend and Append](https://codeforces.com/contest/1791/problem/C) | CF 1791C | Two pointers | 800 |
| 26 | [ABBC](https://codeforces.com/contest/1873/problem/D) | CF 1873D | Greedy | 1100 |
| 27 | [Perfect Square](https://codeforces.com/contest/1881/problem/C) | CF 1881C | Implementation | 1000 |
| 28 | [Unnatural Language Processing](https://codeforces.com/contest/1915/problem/D) | CF 1915D | String parsing | 900 |
| 29 | [Following the String](https://codeforces.com/contest/1927/problem/B) | CF 1927B | Greedy / construction | 900 |
| 30 | [Clock Conversion](https://codeforces.com/contest/1950/problem/C) | CF 1950C | Implementation | 800 |

---

## Tips for Competitive Programming

1. **Start with brute force recursion.** Write the recursive solution first. If it is too slow, add memoization. If you need even more speed, convert to bottom-up.

2. **Draw the DAG of states.** Visualize which states depend on which. This tells you the fill order for bottom-up.

3. **Think about what changes between subproblems.** The "changing variables" become your DP dimensions.

4. **Space optimization.** If `dp[i]` only depends on `dp[i-1]`, you only need two rows (or sometimes one row filled in the right order).

5. **Watch for modular arithmetic.** Many counting problems ask for the answer modulo `10^9 + 7`. Apply mod at every addition to avoid overflow.

6. **Common pitfall: integer overflow.** Use `long long` when values can exceed ~2 * 10^9.
