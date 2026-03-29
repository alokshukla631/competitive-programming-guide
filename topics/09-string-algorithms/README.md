# Topic 9: String Algorithms

## Why String Algorithms Matter in Competitive Programming

Strings show up constantly in competitive programming. Whether it's finding patterns in text, checking palindromes, or counting distinct substrings, you need efficient algorithms because brute force is almost always too slow. A naive substring search is O(n*m), but the algorithms in this topic bring that down to O(n+m). Learn string hashing and KMP first — they solve 80% of string problems you'll encounter.

---

## String Hashing

### The Idea

Convert a string into a number (its "hash") so that comparing strings becomes comparing numbers — O(1) instead of O(n).

### Polynomial Hashing

For a string `s` of length `n`, define its hash as:

```
hash(s) = s[0] * p^(n-1) + s[1] * p^(n-2) + ... + s[n-1] * p^0   (mod M)
```

Where:
- `p` is a prime base (commonly 31 for lowercase letters, 53 for mixed case)
- `M` is a large prime modulus (commonly 1e9+7 or 1e9+9)

### Comparing Substrings in O(1)

Precompute prefix hashes and powers of `p`. Then the hash of substring `s[l..r]` is:

```
hash(s[l..r]) = prefix_hash[r+1] - prefix_hash[l] * pow_p[r-l+1]   (mod M)
```

This lets you compare any two substrings in O(1) after O(n) preprocessing.

### Avoiding Collisions

Two different strings can have the same hash (a collision). To reduce the chance:
- Use **double hashing**: compute two hashes with different (p, M) pairs
- Good moduli: `1e9+7` and `1e9+9` together make collisions extremely rare

### Hashing Template

```cpp
struct StringHash {
    static const long long MOD1 = 1e9 + 7, MOD2 = 1e9 + 9;
    static const long long BASE1 = 31, BASE2 = 37;

    int n;
    vector<long long> h1, h2, pw1, pw2;

    StringHash() {}
    StringHash(const string& s) : n(s.size()), h1(n+1), h2(n+1), pw1(n+1), pw2(n+1) {
        pw1[0] = pw2[0] = 1;
        for (int i = 0; i < n; i++) {
            h1[i+1] = (h1[i] * BASE1 + s[i]) % MOD1;
            h2[i+1] = (h2[i] * BASE2 + s[i]) % MOD2;
            pw1[i+1] = pw1[i] * BASE1 % MOD1;
            pw2[i+1] = pw2[i] * BASE2 % MOD2;
        }
    }

    // Get hash of s[l..r] (0-indexed, inclusive)
    pair<long long, long long> get(int l, int r) {
        long long v1 = (h1[r+1] - h1[l] * pw1[r-l+1] % MOD1 + MOD1 * 2) % MOD1;
        long long v2 = (h2[r+1] - h2[l] * pw2[r-l+1] % MOD2 + MOD2 * 2) % MOD2;
        return {v1, v2};
    }
};
```

---

## KMP Algorithm (Knuth-Morris-Pratt)

### What It Does

Finds all occurrences of a pattern `P` in a text `T` in O(n + m) time.

### The Failure Function (Prefix Function)

This is the core idea. For each position `i` in the pattern, `fail[i]` stores the length of the longest proper prefix of `P[0..i]` that is also a suffix.

**Example:** For pattern `"abcabd"`:
```
Index:  0  1  2  3  4  5
Char:   a  b  c  a  b  d
fail:   0  0  0  1  2  0
```

At index 4 (`"abcab"`), the longest prefix that's also a suffix is `"ab"` (length 2).

### Why It Works

When there's a mismatch at position `j` in the pattern, instead of restarting from scratch, we jump to `fail[j-1]`. This skips characters we already know match, avoiding redundant comparisons.

### How to Build the Failure Function

```
1. Set fail[0] = 0, start with length = 0, i = 1
2. While i < pattern.length:
   - If pattern[i] == pattern[length]:
       fail[i] = length + 1, increment both i and length
   - Else if length > 0:
       length = fail[length - 1]   (key insight: fall back, don't reset i)
   - Else:
       fail[i] = 0, increment i
```

### KMP Template

```cpp
// Returns all starting positions where pattern occurs in text (0-indexed)
vector<int> kmp_search(const string& text, const string& pattern) {
    int n = text.size(), m = pattern.size();

    // Build failure function
    vector<int> fail(m, 0);
    for (int i = 1, len = 0; i < m; ) {
        if (pattern[i] == pattern[len]) {
            fail[i++] = ++len;
        } else if (len) {
            len = fail[len - 1];
        } else {
            fail[i++] = 0;
        }
    }

    // Search
    vector<int> matches;
    for (int i = 0, j = 0; i < n; ) {
        if (text[i] == pattern[j]) {
            i++; j++;
            if (j == m) {
                matches.push_back(i - m);
                j = fail[j - 1];
            }
        } else if (j) {
            j = fail[j - 1];
        } else {
            i++;
        }
    }
    return matches;
}
```

---

## Z-Algorithm

### What It Does

For a string `s`, the Z-array stores at each position `i` the length of the longest substring starting at `i` that matches a prefix of `s`.

**Example:** For `"aabxaab"`:
```
Index:  0  1  2  3  4  5  6
Char:   a  a  b  x  a  a  b
Z:      -  1  0  0  3  1  0
```

Z[4] = 3 because `s[4..6] = "aab"` matches the prefix `s[0..2] = "aab"`.

### Using Z-Algorithm for Pattern Matching

Concatenate: `pattern + "$" + text` (where `$` doesn't appear in either string). Compute the Z-array. Every position where `Z[i] == len(pattern)` corresponds to a match.

### Why It's Sometimes Simpler Than KMP

- The Z-array is more intuitive to understand
- One unified concept instead of two separate phases
- Directly tells you "how much of the prefix matches here"

### Z-Algorithm Code

```cpp
vector<int> z_function(const string& s) {
    int n = s.size();
    vector<int> z(n, 0);
    int l = 0, r = 0;
    for (int i = 1; i < n; i++) {
        if (i < r) z[i] = min(r - i, z[i - l]);
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) z[i]++;
        if (i + z[i] > r) { l = i; r = i + z[i]; }
    }
    return z;
}
```

---

## Trie (Prefix Tree)

### What It Is

A tree where each edge represents a character. Every path from root to a node spells out a prefix of some inserted string. Tries let you:

- Insert a string in O(|s|)
- Search for a string in O(|s|)
- Check if any string starts with a given prefix in O(|prefix|)

### When to Use

- Dictionary lookups (is this word in the set?)
- Counting words with a given prefix
- DP on strings where you need to try all dictionary words matching a prefix
- XOR problems (binary trie)

### Basic Trie Code

```cpp
struct Trie {
    int next[500005][26], cnt;
    bool end[500005];

    void init() {
        memset(next[0], -1, sizeof(next[0]));
        end[0] = false;
        cnt = 1;
    }

    void insert(const string& s) {
        int cur = 0;
        for (char c : s) {
            int ch = c - 'a';
            if (next[cur][ch] == -1) {
                memset(next[cnt], -1, sizeof(next[cnt]));
                end[cnt] = false;
                next[cur][ch] = cnt++;
            }
            cur = next[cur][ch];
        }
        end[cur] = true;
    }

    bool search(const string& s) {
        int cur = 0;
        for (char c : s) {
            int ch = c - 'a';
            if (next[cur][ch] == -1) return false;
            cur = next[cur][ch];
        }
        return end[cur];
    }
};
```

---

## Solved Problems

| # | Problem | Technique | Difficulty |
|---|---------|-----------|------------|
| 1 | [CSES - String Matching](https://cses.fi/problemset/task/1753) | KMP | Easy |
| 2 | [CSES - Finding Borders](https://cses.fi/problemset/task/1732) | KMP failure function | Easy |
| 3 | [CSES - Finding Periods](https://cses.fi/problemset/task/1733) | KMP failure function | Easy-Medium |
| 4 | [CSES - Word Combinations](https://cses.fi/problemset/task/1731) | DP + Trie | Medium |
| 5 | [CSES - Longest Palindrome](https://cses.fi/problemset/task/1111) | Manacher's Algorithm | Medium |
| 6 | [CSES - Palindrome Queries](https://cses.fi/problemset/task/2420) | Hashing + Fenwick Tree | Hard |

---

## Practice Problems

| # | Problem | Key Technique | Difficulty |
|---|---------|---------------|------------|
| 1 | [CSES - Minimal Rotation](https://cses.fi/problemset/task/1110) | Booth's algorithm / string hashing | Medium |
| 2 | [CSES - Repeating Substring](https://cses.fi/problemset/task/2106) | Binary search + hashing / suffix array | Medium |
| 3 | [CSES - String Functions](https://cses.fi/problemset/task/2107) | Z-function and KMP | Easy |
| 4 | [CSES - Substring Order I](https://cses.fi/problemset/task/2108) | Suffix array + LCP | Hard |
| 5 | [CSES - Substring Order II](https://cses.fi/problemset/task/2109) | Suffix automaton / suffix array | Hard |
| 6 | [CSES - Substring Distribution](https://cses.fi/problemset/task/2110) | Suffix array + LCP | Hard |
| 7 | [CSES - Pattern Positions](https://cses.fi/problemset/task/2103) | Aho-Corasick | Medium-Hard |
| 8 | [CSES - Counting Patterns](https://cses.fi/problemset/task/2104) | Aho-Corasick | Medium |
| 9 | [CSES - Required Substring](https://cses.fi/problemset/task/1112) | KMP + DP | Medium-Hard |
| 10 | [CF 1200E - Compress Words](https://codeforces.com/problemset/problem/1200/E) | KMP / Z-function | 1800 |
| 11 | [CF 126B - Password](https://codeforces.com/problemset/problem/126/B) | KMP failure function / Z-function | 1500 |
| 12 | [CF 1326D1 - Prefix-Suffix Palindrome (Easy)](https://codeforces.com/problemset/problem/1326/D1) | Hashing / Manacher's | 1500 |
| 13 | [CF 1968G1 - Division + LCP (Easy)](https://codeforces.com/problemset/problem/1968/G1) | Z-function / binary search + hashing | 1900 |
| 14 | [CF 271D - Good Substrings](https://codeforces.com/problemset/problem/271/D) | Trie | 1600 |
| 15 | [CF 432D - Prefixes and Suffixes](https://codeforces.com/problemset/problem/432/D) | KMP failure function / Z-function | 1800 |

---

## Key Takeaways

1. **String hashing** is your Swiss army knife — it solves many problems with minimal code, but watch for collisions (use double hashing).
2. **KMP** is the go-to for exact pattern matching. The failure function alone solves many problems about prefixes, suffixes, and periods.
3. **Z-algorithm** is an alternative to KMP that some find more intuitive. Learn both and use whichever fits better.
4. **Tries** are essential for dictionary/prefix problems and show up in DP-on-strings tasks.
5. When you see a string problem, first ask: can hashing reduce this to number comparisons? Can KMP's failure function give me structural information about the string?
