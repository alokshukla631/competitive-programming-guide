# Topic 1: Implementation & Ad-Hoc Problems

## What Are Implementation and Ad-Hoc Problems?

**Implementation problems** are problems where the algorithm or approach is straightforward -- the challenge is translating the problem statement into clean, correct code. There is no tricky algorithm to discover; you just need to do exactly what the problem says, carefully and completely.

**Ad-hoc problems** are problems that don't fall into a standard algorithmic category (like graph theory, dynamic programming, etc.). Each one requires its own unique insight or trick. They test your ability to think creatively and observe patterns rather than apply known techniques.

In competitive programming, these are often the first problems you encounter. They build the foundation: if you can't implement a simple simulation correctly under time pressure, more advanced algorithms won't help you.

## Tips for Solving Implementation / Ad-Hoc Problems

1. **Read the problem statement carefully.** Then read it again. Most wrong answers on easy problems come from misreading constraints or output format.

2. **Simulate by hand first.** Before writing any code, trace through the sample inputs with pencil and paper. Make sure you understand exactly what is being asked.

3. **Handle edge cases.** Think about the smallest inputs (n=1, n=0, empty strings), the largest inputs (overflow? TLE?), and any special conditions mentioned in the problem.

4. **Watch for integer overflow.** If numbers can exceed ~2 * 10^9, use `long long` in C++. When in doubt, just use `long long` everywhere.

5. **Use fast I/O.** Always include `ios_base::sync_with_stdio(false); cin.tie(NULL);` at the top of main. For problems with heavy output, prefer `'\n'` over `endl`.

6. **Keep your code clean.** Use meaningful variable names, keep functions short, and don't be afraid of writing helper functions. A bug in messy code is much harder to find than a bug in clean code.

7. **Test with the sample cases before submitting.** This sounds obvious, but under contest pressure people forget.

8. **Think about off-by-one errors.** These are the most common source of bugs. Be deliberate about whether your loops should use `<` or `<=`, whether indices start at 0 or 1, etc.

## Solved Problems

| # | Problem | Source | Difficulty | Approach | Solution |
|---|---------|--------|------------|----------|----------|
| 1 | [Weird Algorithm](https://cses.fi/problemset/task/1068) | CSES | Easy | Simulate the Collatz sequence: if n is even divide by 2, if odd multiply by 3 and add 1. Print every value until n = 1. Use `long long` to avoid overflow. | [Solution](solutions/01_weird_algorithm.cpp) |
| 2 | [Missing Number](https://cses.fi/problemset/task/1083) | CSES | Easy | The sum of 1..n is n*(n+1)/2. Subtract all given numbers from this sum to find the missing one. | [Solution](solutions/02_missing_number.cpp) |
| 3 | [Repetitions](https://cses.fi/problemset/task/1069) | CSES | Easy | Scan the string left to right, tracking the current run length. Update the maximum whenever the character changes or the string ends. | [Solution](solutions/03_repetitions.cpp) |
| 4 | [Increasing Array](https://cses.fi/problemset/task/1094) | CSES | Easy | Scan left to right. Whenever an element is smaller than the previous one, add the difference to the answer and treat the element as if it were raised. | [Solution](solutions/04_increasing_array.cpp) |
| 5 | [Permutations](https://cses.fi/problemset/task/1070) | CSES | Easy | Print all even numbers first, then all odd numbers. This guarantees no two adjacent values differ by 1. Special-case n = 1 (works) and n = 2 or 3 (impossible). | [Solution](solutions/05_permutations.cpp) |
| 6 | [Number Spiral](https://cses.fi/problemset/task/1071) | CSES | Medium | Determine which "layer" (diagonal) the cell is on as max(row, col). Then figure out the position within that layer based on whether the layer number is odd or even. | [Solution](solutions/06_number_spiral.cpp) |
| 7 | [Two Knights](https://cses.fi/problemset/task/1072) | CSES | Medium | Total ways to place 2 knights on k*k board is C(k*k, 2). Subtract attacking pairs: count all 2x3 and 3x2 rectangles, each contributing 2 attacking configurations. | [Solution](solutions/07_two_knights.cpp) |
| 8 | [Two Sets](https://cses.fi/problemset/task/1092) | CSES | Medium | Sum of 1..n must be even for a split to exist, so n % 4 must be 0 or 3. Greedily assign the largest remaining numbers to the set that needs more sum. | [Solution](solutions/08_two_sets.cpp) |
| 9 | [Bit Strings](https://cses.fi/problemset/task/1617) | CSES | Easy | Compute 2^n mod (10^9 + 7) using fast exponentiation (binary exponentiation / repeated squaring). | [Solution](solutions/09_bit_strings.cpp) |
| 10 | [Trailing Zeros](https://cses.fi/problemset/task/1618) | CSES | Easy | Count factors of 5 in n! by summing floor(n/5) + floor(n/25) + floor(n/125) + ... since there are always more factors of 2 than 5. | [Solution](solutions/10_trailing_zeros.cpp) |
| 11 | [Watermelon](https://codeforces.com/problemset/problem/4/A) | CF 4A | 800 | A watermelon of weight w can be split into two even parts if and only if w >= 4 and w is even. | [Solution](solutions/11_watermelon.cpp) |
| 12 | [Way Too Long Words](https://codeforces.com/problemset/problem/71/A) | CF 71A | 800 | If a word has more than 10 characters, replace it with first char + (length - 2) + last char. Otherwise print it as-is. | [Solution](solutions/12_way_too_long_words.cpp) |

## Practice Problems

These are recommended problems for additional practice. They are roughly sorted by increasing difficulty.

| # | Problem | Source | Link |
|---|---------|--------|------|
| 1 | Coin Piles | CSES | [Link](https://cses.fi/problemset/task/1754) |
| 2 | Palindrome Reorder | CSES | [Link](https://cses.fi/problemset/task/1755) |
| 3 | Gray Code | CSES | [Link](https://cses.fi/problemset/task/2205) |
| 4 | Tower of Hanoi | CSES | [Link](https://cses.fi/problemset/task/2165) |
| 5 | Apple Division | CSES | [Link](https://cses.fi/problemset/task/1623) |
| 6 | Chessboard and Queens | CSES | [Link](https://cses.fi/problemset/task/1624) |
| 7 | Theatre Square | CF 1A | [Link](https://codeforces.com/problemset/problem/1/A) |
| 8 | Next Round | CF 158A | [Link](https://codeforces.com/problemset/problem/158/A) |
| 9 | Team | CF 231A | [Link](https://codeforces.com/problemset/problem/231/A) |
| 10 | Bit++ | CF 282A | [Link](https://codeforces.com/problemset/problem/282/A) |
| 11 | Beautiful Matrix | CF 263A | [Link](https://codeforces.com/problemset/problem/263/A) |
| 12 | Helpful Maths | CF 339A | [Link](https://codeforces.com/problemset/problem/339/A) |
| 13 | Boy or Girl | CF 236A | [Link](https://codeforces.com/problemset/problem/236/A) |
| 14 | Petya and Strings | CF 112A | [Link](https://codeforces.com/problemset/problem/112/A) |
| 15 | Domino Piling | CF 50A | [Link](https://codeforces.com/problemset/problem/50/A) |
| 16 | Young Physicist | CF 69A | [Link](https://codeforces.com/problemset/problem/69/A) |
| 17 | Sum of Round Numbers | CF 1352A | [Link](https://codeforces.com/problemset/problem/1352/A) |
| 18 | Same Parity Summands | CF 1352B | [Link](https://codeforces.com/problemset/problem/1352/B) |
| 19 | Yet Another String Game | CF 1480A | [Link](https://codeforces.com/problemset/problem/1480/A) |
| 20 | Spy Detected | CF 1512A | [Link](https://codeforces.com/problemset/problem/1512/A) |
