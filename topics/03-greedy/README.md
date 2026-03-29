# Topic 3: Greedy Algorithms

## What Is a Greedy Algorithm?

A greedy algorithm builds a solution step by step, **always choosing the option that looks best right now** without worrying about what happens later. At every decision point you pick the locally optimal choice and never go back.

Think of making change for 67 cents with US coins (25, 10, 5, 1). You grab the biggest coin that fits each time: 25 + 25 + 10 + 5 + 1 + 1 = 67. That is greedy -- and it happens to give the optimal (fewest coins) answer for US denominations.

### Key Idea

```
solution = {}
while problem is not fully solved:
    pick the best available choice   // the "greedy" step
    add it to solution
return solution
```

There is no backtracking. Once a choice is made, it is final.

---

## When Does Greedy Work?

Greedy does **not** always produce the optimal answer. Classic counter-example: coin denominations {1, 3, 4} and target 6. Greedy picks 4+1+1 (3 coins) but 3+3 (2 coins) is better.

A greedy approach is correct when two properties hold:

1. **Greedy choice property** -- a locally optimal choice leads to a globally optimal solution.
2. **Optimal substructure** -- after making the greedy choice the remaining subproblem is also solved optimally.

In contests you will not write formal proofs, but you should convince yourself (even informally) that greedy works before coding. Common arguments:

- **Exchange argument**: assume an optimal solution that differs from the greedy one. Show you can "swap" elements to match the greedy choice without making the answer worse.
- **Stays ahead argument**: show that at every step the greedy solution is at least as good as any other.

If you cannot argue why greedy is correct, consider dynamic programming instead.

---

## Common Greedy Patterns

### 1. Sort First, Then Sweep

Most greedy problems start by sorting the input. Sorting exposes structure -- smallest first, earliest deadline first, etc. -- that makes the greedy choice obvious.

**Example -- Minimum number of coins (US denominations):**

```cpp
int coins[] = {25, 10, 5, 1};
int count = 0;
for (int c : coins) {
    count += amount / c;
    amount %= c;
}
```

### 2. Interval Scheduling / Activity Selection

Given intervals, select the maximum number of non-overlapping ones.

**Strategy**: sort by end time, greedily pick the interval that finishes earliest.

```cpp
sort(intervals.begin(), intervals.end(), [](auto& a, auto& b) {
    return a.second < b.second;  // sort by end time
});
int count = 0, last_end = -1;
for (auto& [s, e] : intervals) {
    if (s >= last_end) {
        count++;
        last_end = e;
    }
}
```

### 3. Exchange Argument (Task Scheduling)

When you must order tasks to minimise penalties (late fees, weighted completion time, etc.), try sorting by some ratio or difference and prove via exchange that swapping any two neighbours in the sorted order cannot improve the answer.

**Example**: Given tasks with durations and deadlines, the total reward is `sum(deadline_i - finish_time_i)`. Sorting by duration minimises total finish time and maximises reward.

### 4. Simulation / Repeated Simple Choice

Some "greedy" problems are really just simulations: start from each position, follow the rules, keep the best. The greedy part is recognising that brute-force simulation is fast enough and no clever optimisation is needed.

---

## Solved Problems

| # | Problem | Key Idea | Difficulty |
|---|---------|----------|------------|
| 1 | [Tasks and Deadlines (CSES 1630)](https://cses.fi/problemset/task/1630) | Sort by duration, accumulate finish times | CSES Medium |
| 2 | [Two Arrays And Swaps (CF 1353B)](https://codeforces.com/problemset/problem/1353/B) | Sort both arrays, swap smallest a with largest b | CF 800 |
| 3 | [Food Buying (CF 1296B)](https://codeforces.com/problemset/problem/1296/B) | Simulate spending with 10% cashback | CF 900 |
| 4 | [Ordinary Numbers (CF 1520B)](https://codeforces.com/problemset/problem/1520/B) | Count repdigit numbers up to n | CF 800 |
| 5 | [Who's Opposite (CF 1560B)](https://codeforces.com/problemset/problem/1560/B) | Circle arrangement, find diameter | CF 800 |
| 6 | [Pretty Permutations (CF 1541A)](https://codeforces.com/problemset/problem/1541/A) | Swap adjacent pairs | CF 800 |
| 7 | [Long Jumps (CF 1472C)](https://codeforces.com/problemset/problem/1472/C) | Simulate from each index, pick max | CF 1100 |
| 8 | [Kefa and First Steps (CF 580A)](https://codeforces.com/problemset/problem/580/A) | Longest non-decreasing subarray | CF 900 |

Solutions are in the `solutions/` directory.

---

## Practice Problems

| # | Problem | Difficulty |
|---|---------|------------|
| 1 | [Collecting Numbers (CSES)](https://cses.fi/problemset/task/2216) | CSES Easy |
| 2 | [Stick Lengths (CSES)](https://cses.fi/problemset/task/1074) | CSES Easy |
| 3 | [Required Remainder (CF 1374A)](https://codeforces.com/problemset/problem/1374/A) | CF 800 |
| 4 | [Favorite Sequence (CF 1462A)](https://codeforces.com/problemset/problem/1462/A) | CF 800 |
| 5 | [Remove Smallest (CF 1399A)](https://codeforces.com/problemset/problem/1399/A) | CF 800 |
| 6 | [Disbalance in Bracket Sequence (CF 1560A)](https://codeforces.com/problemset/problem/1560/A) | CF 800 |
| 7 | [Lucky (CF 1676A)](https://codeforces.com/problemset/problem/1676/A) | CF 800 |
| 8 | [Almost Rectangle (CF 1512B)](https://codeforces.com/problemset/problem/1512/B) | CF 800 |
| 9 | [Yet Another String Game (CF 1480A)](https://codeforces.com/problemset/problem/1480/A) | CF 900 |
| 10 | [Multiply by 2, divide by 6 (CF 1374B)](https://codeforces.com/problemset/problem/1374/B) | CF 900 |
| 11 | [Gifts Fixing (CF 1399B)](https://codeforces.com/problemset/problem/1399/B) | CF 900 |
| 12 | [Do Not Be Distracted (CF 1520A)](https://codeforces.com/problemset/problem/1520/A) | CF 800 |
| 13 | [Potion Making (CF 1525A)](https://codeforces.com/problemset/problem/1525/A) | CF 800 |
| 14 | [Compare T-Shirt Sizes (CF 1741A)](https://codeforces.com/problemset/problem/1741/A) | CF 900 |
| 15 | [Good Kid (CF 1873B)](https://codeforces.com/problemset/problem/1873/B) | CF 800 |
| 16 | [Target Practice (CF 1873C)](https://codeforces.com/problemset/problem/1873/C) | CF 800 |
| 17 | [Vasya and Coins (CF 1660A)](https://codeforces.com/problemset/problem/1660/A) | CF 800 |
| 18 | [Division (CF 1669A)](https://codeforces.com/problemset/problem/1669/A) | CF 800 |

---

## Tips

- **Sort first.** If you are staring at a greedy problem and have no idea, try sorting by every plausible key and see if a strategy emerges.
- **Check edge cases.** Greedy solutions are often simple, but off-by-one errors and integer overflow are still common.
- **When in doubt, DP.** If you cannot convince yourself greedy is correct, switch to dynamic programming. A correct slow solution beats a wrong fast one.
