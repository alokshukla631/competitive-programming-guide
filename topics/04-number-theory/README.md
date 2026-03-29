# Topic 4: Number Theory & Math

Number theory is one of the most common topics in competitive programming. Many problems
reduce to computing GCDs, working with primes, or doing arithmetic under a modulus.
This guide covers the essential concepts and gives you reusable code templates.

---

## Table of Contents

1. [Modular Arithmetic](#1-modular-arithmetic)
2. [GCD and LCM](#2-gcd-and-lcm)
3. [Prime Numbers and Sieve of Eratosthenes](#3-prime-numbers-and-sieve-of-eratosthenes)
4. [Fast Exponentiation (Binary Exponentiation)](#4-fast-exponentiation-binary-exponentiation)
5. [Counting Divisors](#5-counting-divisors)
6. [Modular Inverse](#6-modular-inverse-fermats-little-theorem)
7. [Binomial Coefficients (nCr)](#7-binomial-coefficients-ncr)
8. [Solved Problems](#solved-problems)
9. [Practice Problems](#practice-problems)

---

## 1. Modular Arithmetic

### What does "mod" mean?

`a mod m` is the remainder when you divide `a` by `m`.

```
17 mod 5 = 2    (because 17 = 3*5 + 2)
10 mod 3 = 1    (because 10 = 3*3 + 1)
```

### Why do we use 1e9+7 (1000000007)?

Many problems ask you to print the answer "modulo 10^9 + 7". This is because:

- The true answer can be astronomically large (like 2^100000).
- 10^9 + 7 is a **prime number**, which lets us compute modular inverses easily.
- It fits in a 32-bit integer, and the product of two values < 10^9+7 fits in a 64-bit `long long`.

### Rules of modular arithmetic

```
(a + b) mod m = ((a mod m) + (b mod m)) mod m
(a * b) mod m = ((a mod m) * (b mod m)) mod m
(a - b) mod m = ((a mod m) - (b mod m) + m) mod m   // +m to avoid negatives
```

**Division does NOT work directly.** You need a modular inverse (see Section 6).

### Code template

```cpp
const int MOD = 1e9 + 7;

long long add(long long a, long long b) {
    return ((a % MOD) + (b % MOD)) % MOD;
}

long long mul(long long a, long long b) {
    return ((a % MOD) * (b % MOD)) % MOD;
}

long long sub(long long a, long long b) {
    return ((a % MOD) - (b % MOD) + MOD) % MOD;
}
```

---

## 2. GCD and LCM

### GCD (Greatest Common Divisor)

The GCD of two numbers is the largest number that divides both of them.

```
GCD(12, 8) = 4
GCD(7, 3)  = 1   (they are coprime)
```

**Euclidean Algorithm:** Repeatedly replace the larger number with the remainder.

```
GCD(48, 18):
  48 mod 18 = 12
  18 mod 12 = 6
  12 mod 6  = 0
  Answer: 6
```

### LCM (Least Common Multiple)

```
LCM(a, b) = a / GCD(a, b) * b
```

Divide first to avoid overflow.

### Code template

```cpp
// C++17 has __gcd() and std::gcd() in <numeric>
long long gcd(long long a, long long b) {
    while (b) {
        a %= b;
        swap(a, b);
    }
    return a;
}

long long lcm(long long a, long long b) {
    return a / gcd(a, b) * b;
}
```

---

## 3. Prime Numbers and Sieve of Eratosthenes

### What is a prime?

A number greater than 1 whose only divisors are 1 and itself.
First few primes: 2, 3, 5, 7, 11, 13, 17, 19, 23, 29, ...

### Simple primality test — O(sqrt(n))

```cpp
bool isPrime(long long n) {
    if (n < 2) return false;
    for (long long i = 2; i * i <= n; i++) {
        if (n % i == 0) return false;
    }
    return true;
}
```

### Sieve of Eratosthenes — O(n log log n)

Finds ALL primes up to `n`. The idea: start from 2, mark all multiples of 2 as composite,
then move to 3, mark all multiples of 3, and so on.

```cpp
vector<bool> sieve(int n) {
    vector<bool> is_prime(n + 1, true);
    is_prime[0] = is_prime[1] = false;
    for (int i = 2; i * i <= n; i++) {
        if (is_prime[i]) {
            for (int j = i * i; j <= n; j += i) {
                is_prime[j] = false;
            }
        }
    }
    return is_prime;
}
```

### Smallest prime factor sieve (useful for fast factorization)

```cpp
vector<int> spf(int n) {
    vector<int> sp(n + 1);
    iota(sp.begin(), sp.end(), 0); // sp[i] = i
    for (int i = 2; i * i <= n; i++) {
        if (sp[i] == i) { // i is prime
            for (int j = i * i; j <= n; j += i) {
                if (sp[j] == j) sp[j] = i;
            }
        }
    }
    return sp;
}

// Factorize n in O(log n) using smallest prime factors
map<int, int> factorize(int n, const vector<int>& sp) {
    map<int, int> factors;
    while (n > 1) {
        factors[sp[n]]++;
        n /= sp[n];
    }
    return factors;
}
```

---

## 4. Fast Exponentiation (Binary Exponentiation)

Computing `a^b` naively takes O(b) time. Binary exponentiation does it in **O(log b)**.

### The idea

```
a^13 = a^(1101 in binary)
     = a^8 * a^4 * a^1
```

At each step, we either multiply the current `a` into the result (if the bit is 1) or skip it.
Then we square `a` to move to the next bit.

### Code template

```cpp
long long power(long long a, long long b, long long mod) {
    long long res = 1;
    a %= mod;
    while (b > 0) {
        if (b & 1) res = res * a % mod;
        a = a * a % mod;
        b >>= 1;
    }
    return res;
}
```

---

## 5. Counting Divisors

### For a single number — O(sqrt(n))

```cpp
int countDivisors(long long n) {
    int count = 0;
    for (long long i = 1; i * i <= n; i++) {
        if (n % i == 0) {
            count++;              // i is a divisor
            if (i != n / i) count++; // n/i is also a divisor
        }
    }
    return count;
}
```

### From prime factorization

If `n = p1^a1 * p2^a2 * ... * pk^ak`, then the number of divisors is:

```
(a1 + 1) * (a2 + 1) * ... * (ak + 1)
```

Example: `12 = 2^2 * 3^1` has `(2+1)*(1+1) = 6` divisors: {1, 2, 3, 4, 6, 12}.

---

## 6. Modular Inverse (Fermat's Little Theorem)

### The problem

We want to compute `(a / b) mod p`. Division under mod doesn't work directly.
Instead, we find `b^(-1)` such that `b * b^(-1) ≡ 1 (mod p)`, then compute `a * b^(-1) mod p`.

### Fermat's Little Theorem

If `p` is prime and `gcd(b, p) = 1`, then:

```
b^(p-1) ≡ 1 (mod p)
```

So:

```
b^(-1) ≡ b^(p-2) (mod p)
```

We can compute `b^(p-2)` using binary exponentiation.

### Code template

```cpp
const int MOD = 1e9 + 7;

long long power(long long a, long long b, long long mod) {
    long long res = 1;
    a %= mod;
    while (b > 0) {
        if (b & 1) res = res * a % mod;
        a = a * a % mod;
        b >>= 1;
    }
    return res;
}

long long modInverse(long long a, long long mod) {
    return power(a, mod - 2, mod);
}

// Usage: (a / b) mod p = a * modInverse(b, p) % p
```

---

## 7. Binomial Coefficients (nCr)

### What is nCr?

`C(n, r)` = number of ways to choose `r` items from `n` items = `n! / (r! * (n-r)!)`.

### Precompute factorials and inverse factorials

For problems that ask many nCr queries, precompute everything in O(n) time.

```cpp
const int MOD = 1e9 + 7;
const int MAXN = 1e6 + 5;

long long fact[MAXN], inv_fact[MAXN];

long long power(long long a, long long b, long long mod) {
    long long res = 1;
    a %= mod;
    while (b > 0) {
        if (b & 1) res = res * a % mod;
        a = a * a % mod;
        b >>= 1;
    }
    return res;
}

void precompute() {
    fact[0] = 1;
    for (int i = 1; i < MAXN; i++)
        fact[i] = fact[i - 1] * i % MOD;
    inv_fact[MAXN - 1] = power(fact[MAXN - 1], MOD - 2, MOD);
    for (int i = MAXN - 2; i >= 0; i--)
        inv_fact[i] = inv_fact[i + 1] * (i + 1) % MOD;
}

long long nCr(int n, int r) {
    if (r < 0 || r > n) return 0;
    return fact[n] % MOD * inv_fact[r] % MOD * inv_fact[n - r] % MOD;
}
```

**Key trick:** We compute `inv_fact[MAXN-1]` using Fermat's theorem, then go backwards:
`inv_fact[i] = inv_fact[i+1] * (i+1)`. This uses only ONE modular exponentiation instead of N.

---

## Solved Problems

| # | Problem | Key Concept | Difficulty | Solution |
|---|---------|-------------|------------|----------|
| 1 | [CSES - Counting Divisors](https://cses.fi/problemset/task/1713) | Divisor counting with SPF sieve | Easy | [Solution](solutions/01_counting_divisors.cpp) |
| 2 | [CSES - Common Divisors](https://cses.fi/problemset/task/1081) | Count multiples to find max GCD | Easy-Med | [Solution](solutions/02_common_divisors.cpp) |
| 3 | [CSES - Exponentiation](https://cses.fi/problemset/task/1095) | Binary exponentiation | Easy | [Solution](solutions/03_exponentiation.cpp) |
| 4 | [CSES - Exponentiation II](https://cses.fi/problemset/task/1712) | Fermat's little theorem | Medium | [Solution](solutions/04_exponentiation_ii.cpp) |
| 5 | [CSES - Sum of Divisors](https://cses.fi/problemset/task/1082) | Floor division grouping | Medium | [Solution](solutions/05_sum_of_divisors.cpp) |
| 6 | [CSES - Binomial Coefficients](https://cses.fi/problemset/task/1079) | Precomputed factorials + mod inverse | Easy-Med | [Solution](solutions/06_binomial_coefficients.cpp) |
| 7 | [CSES - Creating Strings](https://cses.fi/problemset/task/1622) | next_permutation | Easy | [Solution](solutions/07_creating_strings.cpp) |
| 8 | [CF 1328A - Divisibility Problem](https://codeforces.com/problemset/problem/1328/A) | Simple mod arithmetic | Easy | [Solution](solutions/08_divisibility_problem.cpp) |
| 9 | [CF 1350A - Orac and Factors](https://codeforces.com/problemset/problem/1350/A) | Smallest prime factor | Easy | [Solution](solutions/09_orac_and_factors.cpp) |
| 10 | [CSES - Josephus Problem I](https://cses.fi/problemset/task/2162) | Simulation with ordered set | Easy-Med | [Solution](solutions/10_josephus_problem.cpp) |

---

## Practice Problems

| # | Problem | Topic | Difficulty |
|---|---------|-------|------------|
| 1 | [CSES - Distributing Apples](https://cses.fi/problemset/task/1716) | Stars and bars (nCr) | Medium |
| 2 | [CSES - Christmas Party](https://cses.fi/problemset/task/1717) | Derangements | Medium |
| 3 | [CSES - Bracket Sequences I](https://cses.fi/problemset/task/2064) | Catalan numbers | Medium |
| 4 | [CSES - Fibonacci Numbers](https://cses.fi/problemset/task/1722) | Matrix exponentiation | Medium |
| 5 | [CSES - Throwing Dice](https://cses.fi/problemset/task/1096) | Matrix exponentiation | Medium |
| 6 | [CSES - Graph Paths I](https://cses.fi/problemset/task/1723) | Matrix exponentiation on graphs | Hard |
| 7 | [CSES - Counting Grids](https://cses.fi/problemset/task/2210) | Burnside's lemma | Hard |
| 8 | [CSES - Josephus Problem II](https://cses.fi/problemset/task/2163) | Indexed set / BIT | Medium |
| 9 | [CF 1294A - Collecting Coins](https://codeforces.com/problemset/problem/1294/A) | Divisibility check | 800 |
| 10 | [CF 1324A - Yet Another Tetris Problem](https://codeforces.com/problemset/problem/1324/A) | Parity | 800 |
| 11 | [CF 1462C - Unique Number](https://codeforces.com/problemset/problem/1462/C) | Greedy + digit sums | 900 |
| 12 | [CF 1370A - Maximum GCD](https://codeforces.com/problemset/problem/1370/A) | GCD properties | 800 |
| 13 | [CF 1549A - Gregor and Cryptography](https://codeforces.com/problemset/problem/1549/A) | Mod properties | 800 |
| 14 | [CF 1269A - Equation](https://codeforces.com/problemset/problem/1269/A) | Constructive math | 800 |
| 15 | [CF 1744A - Number Replacement](https://codeforces.com/problemset/problem/1744/A) | Simple logic | 800 |
| 16 | [CF 1920A - Satisfying Constraints](https://codeforces.com/problemset/problem/1920/A) | Range + exclusion | 800 |
| 17 | [CF 1850C - Word on the Paper](https://codeforces.com/problemset/problem/1850/C) | Implementation | 800 |
| 18 | [CF 1771A - Hossam and Combinatorics](https://codeforces.com/problemset/problem/1771/A) | Counting pairs | 900 |
| 19 | [CF 1512C - A-B Palindrome](https://codeforces.com/problemset/problem/1512/C) | Constructive | 1000 |
| 20 | [CF 1475B - New Year's Number](https://codeforces.com/problemset/problem/1475/B) | Brute force / math | 1000 |

---

## Tips

1. **Always use `long long`** when multiplying numbers under mod. `int * int` can overflow.
2. **Precompute what you can.** If you need many nCr values, precompute factorials once.
3. **Know when to use Fermat vs Extended GCD.** Fermat only works when the modulus is prime.
4. **The floor division grouping trick** (used in Sum of Divisors) is powerful: for a given `n`, the value `floor(n/i)` takes only O(sqrt(n)) distinct values as `i` ranges from 1 to n.
5. **Sieve of smallest prime factors** lets you factorize any number up to N in O(log N) after O(N) preprocessing.
