# C++ Basics for Competitive Programming

A no-nonsense guide to the C++ you actually need for competitive programming. No fluff, just the stuff that shows up in contests.

---

## 1. The Basic Template

Every competitive programmer has a template they paste at the top of every solution. Here's a solid starting point:

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    // your code here

    return 0;
}
```

**What's going on here?**

- `#include <bits/stdc++.h>` -- This is a GCC-only header that includes *everything*: vectors, maps, algorithms, math, you name it. It's not standard C++, and you'd never use it in production code, but in contests it saves you from remembering which header has what.
- `using namespace std;` -- So you can write `cout` instead of `std::cout`. Again, bad practice in real projects, perfectly fine in contests.
- `ios_base::sync_with_stdio(false);` and `cin.tie(NULL);` -- These two lines make `cin`/`cout` significantly faster. Without them, large inputs can cause TLE (Time Limit Exceeded). **Important:** once you use these, don't mix `cin`/`cout` with `scanf`/`printf` in the same program.

---

## 2. Data Types and Their Limits

This is where beginners get burned the most. You *will* get Wrong Answer if you use the wrong type.

| Type | Size | Range (approx) | When to use |
|------|------|-----------------|-------------|
| `int` | 4 bytes | -2.1 x 10^9 to 2.1 x 10^9 | Default choice. Fine for values up to ~2 billion. |
| `long long` | 8 bytes | -9.2 x 10^18 to 9.2 x 10^18 | When values can exceed 2 billion, or when multiplying two ints. |
| `double` | 8 bytes | ~15 decimal digits precision | Floating point. Avoid when you can use integers instead. |
| `bool` | 1 byte | true/false | Flags. |
| `char` | 1 byte | -128 to 127 | Single characters. |

**The golden rule:** If the problem says N can be up to 10^9 and you're multiplying two such values, the result can be up to 10^18. That overflows `int`. Use `long long`.

```cpp
int a = 1000000000;    // 10^9, fits in int
int b = 1000000000;
// int c = a * b;       // OVERFLOW! result is 10^18, doesn't fit in int
long long c = (long long)a * b;  // cast BEFORE multiplying
```

**Shortcut many people use:**

```cpp
#define ll long long
// or
typedef long long ll;
```

Then just write `ll` everywhere. Some people just use `long long` for everything to be safe. That's fine too.

---

## 3. Input/Output

### Basic cin/cout

```cpp
int n;
cin >> n;

int a, b;
cin >> a >> b;  // reads two numbers on the same line (or different lines, doesn't matter)

cout << a + b << "\n";  // use "\n" instead of endl (endl flushes the buffer, which is slow)
```

### Reading an array

```cpp
int n;
cin >> n;
vector<int> a(n);
for (int i = 0; i < n; i++) {
    cin >> a[i];
}
```

### Reading until EOF

Some problems don't tell you how many test cases there are. You read until the input ends.

```cpp
int x;
while (cin >> x) {
    // process x
}
```

Or for pairs:

```cpp
int a, b;
while (cin >> a >> b) {
    cout << a + b << "\n";
}
```

### Reading a full line (with spaces)

```cpp
string s;
getline(cin, s);
```

**Watch out:** If you use `cin >> something` before `getline`, there's a leftover newline in the buffer. Fix it:

```cpp
int n;
cin >> n;
cin.ignore();  // eat the leftover newline
string s;
getline(cin, s);
```

### scanf/printf (the old-school way)

Sometimes faster, and useful for formatted output:

```cpp
int a, b;
scanf("%d %d", &a, &b);
printf("%d\n", a + b);

// fixed decimal places
double x = 3.14159;
printf("%.2f\n", x);  // prints 3.14
```

---

## 4. Arrays and Vectors

### C-style arrays

```cpp
int arr[100005];  // declare with a size bigger than you need
// global arrays are initialized to 0
// local arrays are NOT initialized (garbage values!)
```

### Vectors (use these most of the time)

```cpp
vector<int> v;              // empty vector
vector<int> v(n);           // vector of size n, all zeros
vector<int> v(n, -1);       // vector of size n, all -1
vector<vector<int>> grid(n, vector<int>(m, 0));  // 2D grid, n rows, m cols

v.push_back(42);            // add element to the end
v.pop_back();               // remove last element
v.size();                   // number of elements (returns size_t, which is unsigned)
v.empty();                  // true if empty
v.clear();                  // remove all elements
v.back();                   // last element
v.front();                  // first element
```

### Iterating

```cpp
// classic
for (int i = 0; i < (int)v.size(); i++) {
    cout << v[i] << " ";
}

// range-based for loop (cleaner)
for (int x : v) {
    cout << x << " ";
}

// if you need to modify elements
for (int &x : v) {
    x *= 2;
}
```

**Why the `(int)v.size()` cast?** Because `.size()` returns an unsigned type. If `v` is empty, `v.size() - 1` wraps around to a huge number instead of -1. This is a classic bug. Casting to `int` avoids it.

---

## 5. Strings

```cpp
string s = "hello";
s.size();          // 5 (same as s.length())
s[0];              // 'h'
s += " world";     // concatenation
s.substr(1, 3);    // "ell" (start at index 1, take 3 chars)
s.find("llo");     // 2 (index where "llo" starts), string::npos if not found

// iterate over characters
for (char c : s) {
    cout << c;
}

// check if a character is a digit, letter, etc.
isdigit('5');   // true
isalpha('a');   // true
islower('a');   // true
toupper('a');   // 'A'
tolower('Z');   // 'z'

// convert string to int and back
int num = stoi("123");
string str = to_string(456);

// sort a string
string s = "dcba";
sort(s.begin(), s.end());  // s is now "abcd"

// reverse
reverse(s.begin(), s.end());
```

---

## 6. STL Essentials

This is where C++ really shines for competitive programming. The Standard Template Library gives you a ton of data structures and algorithms out of the box.

### sort

```cpp
vector<int> v = {3, 1, 4, 1, 5};
sort(v.begin(), v.end());          // ascending: {1, 1, 3, 4, 5}
sort(v.begin(), v.end(), greater<int>());  // descending: {5, 4, 3, 1, 1}

// custom comparator
sort(v.begin(), v.end(), [](int a, int b) {
    return a > b;  // descending
});

// sort an array
int arr[] = {3, 1, 4};
sort(arr, arr + 3);
```

### pair

Pairs come up *constantly*. Storing coordinates, edges, key-value stuff.

```cpp
pair<int, int> p = {3, 5};
// or
pair<int, int> p = make_pair(3, 5);

p.first;   // 3
p.second;  // 5

// pairs compare lexicographically (first by .first, then by .second)
// so sorting a vector of pairs sorts by first element, breaking ties by second
vector<pair<int, int>> edges;
edges.push_back({2, 5});
edges.push_back({1, 3});
edges.push_back({2, 1});
sort(edges.begin(), edges.end());
// result: {1,3}, {2,1}, {2,5}
```

### map (ordered)

A dictionary. Keys are sorted.

```cpp
map<string, int> freq;
freq["apple"] = 3;
freq["banana"] = 1;
freq["apple"]++;       // now 4

// check if key exists
if (freq.count("apple")) {
    cout << "found\n";
}

// iterate (keys come out in sorted order)
for (auto &[key, val] : freq) {
    cout << key << ": " << val << "\n";
}

// erase
freq.erase("banana");
```

`unordered_map` is the same interface but uses a hash table -- O(1) average instead of O(log n). Usually faster, but can be hacked in contests with adversarial inputs. For safety, stick with `map` unless you need the speed.

### set (ordered)

A collection of unique elements, kept sorted.

```cpp
set<int> s;
s.insert(5);
s.insert(3);
s.insert(5);    // duplicate, ignored
// s = {3, 5}

s.count(5);     // 1 (it's there)
s.count(4);     // 0 (not there)
s.erase(3);     // remove 3

// smallest element
*s.begin();

// largest element
*s.rbegin();

// lower_bound: first element >= x
auto it = s.lower_bound(4);  // points to 5

// upper_bound: first element > x
auto it = s.upper_bound(5);  // points to end (nothing > 5)
```

`multiset` is the same but allows duplicates. Careful: `erase(value)` removes ALL copies. To remove just one, do `s.erase(s.find(value));`

### priority_queue (heap)

By default, it's a max-heap (largest element on top).

```cpp
priority_queue<int> pq;
pq.push(3);
pq.push(1);
pq.push(5);
pq.top();    // 5
pq.pop();    // removes 5
pq.top();    // 3
```

For a **min-heap** (smallest on top):

```cpp
priority_queue<int, vector<int>, greater<int>> pq;
pq.push(3);
pq.push(1);
pq.push(5);
pq.top();    // 1
```

### stack

Last In, First Out.

```cpp
stack<int> st;
st.push(1);
st.push(2);
st.push(3);
st.top();    // 3
st.pop();    // removes 3
st.top();    // 2
st.empty();  // false
```

### queue

First In, First Out. Essential for BFS.

```cpp
queue<int> q;
q.push(1);
q.push(2);
q.push(3);
q.front();   // 1
q.back();    // 3
q.pop();     // removes 1
q.front();   // 2
```

### deque

Double-ended queue. Push/pop from both sides in O(1).

```cpp
deque<int> dq;
dq.push_back(1);
dq.push_front(2);
// dq = {2, 1}
dq.pop_front();  // removes 2
dq.pop_back();   // removes 1
```

---

## 7. Common Patterns

### Frequency Counting

"How many times does each element appear?"

```cpp
vector<int> a = {1, 2, 2, 3, 3, 3};
map<int, int> freq;
for (int x : a) {
    freq[x]++;
}
// freq[1] = 1, freq[2] = 2, freq[3] = 3
```

If the values are small (say, 0 to 10^6), use an array instead -- it's much faster:

```cpp
int freq[1000001] = {};  // all zeros
for (int x : a) {
    freq[x]++;
}
```

For characters in a string:

```cpp
string s = "aabbc";
int freq[26] = {};
for (char c : s) {
    freq[c - 'a']++;
}
// freq[0] = 2 (a), freq[1] = 2 (b), freq[2] = 1 (c)
```

### Prefix Sums

"What's the sum of elements from index l to index r?" If you need to answer this query many times, prefix sums let you do it in O(1) per query after O(n) preprocessing.

```cpp
int n;
cin >> n;
vector<int> a(n);
for (int i = 0; i < n; i++) cin >> a[i];

// build prefix sum array
vector<long long> prefix(n + 1, 0);
for (int i = 0; i < n; i++) {
    prefix[i + 1] = prefix[i] + a[i];
}

// sum from index l to r (0-indexed, inclusive)
// answer = prefix[r + 1] - prefix[l]

// Example: sum of a[2..4]
long long ans = prefix[5] - prefix[2];
```

**Why `long long` for prefix sums?** Because even if each element fits in `int`, the sum of 10^5 elements each up to 10^9 can be up to 10^14. That doesn't fit in `int`.

### 2D Prefix Sums

For "sum of a subgrid" queries:

```cpp
// prefix[i][j] = sum of all elements in the subgrid (0,0) to (i-1, j-1)
vector<vector<long long>> prefix(n + 1, vector<long long>(m + 1, 0));
for (int i = 1; i <= n; i++) {
    for (int j = 1; j <= m; j++) {
        prefix[i][j] = grid[i-1][j-1] + prefix[i-1][j] + prefix[i][j-1] - prefix[i-1][j-1];
    }
}

// sum of subgrid from (r1, c1) to (r2, c2), 0-indexed
long long sum = prefix[r2+1][c2+1] - prefix[r1][c2+1] - prefix[r2+1][c1] + prefix[r1][c1];
```

---

## 8. Useful Built-in Functions

### Math

```cpp
min(3, 5);         // 3
max(3, 5);         // 5
min({3, 1, 4, 1}); // 1 (works with initializer list)
max({3, 1, 4, 1}); // 4

abs(-5);           // 5 (for int)
abs(-5.0);         // 5.0 (for double)

swap(a, b);        // swaps the values of a and b

// GCD (greatest common divisor)
__gcd(12, 8);      // 4
// In C++17, you can also use:
// gcd(12, 8);     // 4
// lcm(12, 8);     // 24

// bit counting
__builtin_popcount(13);    // 3  (13 = 1101 in binary, three 1-bits)
__builtin_popcountll(x);   // same but for long long

// power (floating point)
pow(2, 10);        // 1024.0 (returns double, careful with precision)
// for integer power with modulo, write your own (see below)
```

### Binary search (on sorted data)

```cpp
vector<int> v = {1, 3, 5, 7, 9};

// is 5 in the vector?
binary_search(v.begin(), v.end(), 5);  // true

// iterator to first element >= 5
lower_bound(v.begin(), v.end(), 5);  // points to 5

// iterator to first element > 5
upper_bound(v.begin(), v.end(), 5);  // points to 7

// index of first element >= 5
int idx = lower_bound(v.begin(), v.end(), 5) - v.begin();  // 2
```

### Other handy stuff

```cpp
// next permutation
vector<int> v = {1, 2, 3};
next_permutation(v.begin(), v.end());  // v = {1, 3, 2}
// returns false when it wraps back to the first permutation

// fill
fill(v.begin(), v.end(), -1);  // set all to -1

// accumulate (sum)
long long total = accumulate(v.begin(), v.end(), 0LL);  // 0LL ensures long long accumulation

// unique (removes consecutive duplicates -- sort first to remove all duplicates)
sort(v.begin(), v.end());
v.erase(unique(v.begin(), v.end()), v.end());

// min/max element
*min_element(v.begin(), v.end());
*max_element(v.begin(), v.end());

// reverse
reverse(v.begin(), v.end());

// count occurrences
count(v.begin(), v.end(), 42);  // how many 42s in v
```

### Modular exponentiation (write your own)

This comes up in so many problems:

```cpp
long long power(long long base, long long exp, long long mod) {
    long long result = 1;
    base %= mod;
    while (exp > 0) {
        if (exp % 2 == 1)
            result = result * base % mod;
        base = base * base % mod;
        exp /= 2;
    }
    return result;
}
```

---

## 9. Common Mistakes Beginners Make

### 1. Integer overflow

The number one killer. If the problem has values up to 10^9 and you're multiplying, adding, or summing them, use `long long`.

```cpp
// BAD
int a = 100000, b = 100000;
int result = a * b;  // overflow!

// GOOD
long long result = (long long)a * b;
```

### 2. Using `endl` instead of `"\n"`

`endl` flushes the output buffer every time. With large outputs, this can be 10x slower.

```cpp
// slow
cout << x << endl;

// fast
cout << x << "\n";
```

### 3. Off-by-one errors

The bane of every programmer. Double-check your loop bounds. Is it `< n` or `<= n`? Is it `i = 0` or `i = 1`?

### 4. Not reading the problem carefully

"Print the answer modulo 10^9 + 7." If you miss this, you'll get Wrong Answer on every test case.

```cpp
const int MOD = 1e9 + 7;
// use (a + b) % MOD, (a * b) % MOD everywhere
```

### 5. Forgetting to reset variables between test cases

Many problems have multiple test cases in one run. If you use global arrays or variables, reset them!

```cpp
int t;
cin >> t;
while (t--) {
    int n;
    cin >> n;
    // DON'T use a global array without clearing it
    // DO reset everything at the start of each test case
    vector<int> v(n);  // fresh vector each time, nice and clean
}
```

### 6. Using `v.size() - 1` on an empty vector

Since `.size()` returns an unsigned integer, if the vector is empty, `v.size() - 1` doesn't give you -1 -- it wraps around to ~4 billion. Your loop runs forever (or crashes).

```cpp
// dangerous
for (int i = 0; i < v.size() - 1; i++) { ... }

// safe
for (int i = 0; i + 1 < (int)v.size(); i++) { ... }
```

### 7. Mixing up `=` and `==`

```cpp
if (x = 5) {  // this ASSIGNS 5 to x, always true
if (x == 5) { // this COMPARES x to 5
```

### 8. Not handling edge cases

Always think about: What if n = 0? What if n = 1? What if all elements are the same? What if the answer is negative?

### 9. Array index out of bounds

C++ won't tell you if you access `arr[100]` when the array only has 50 elements. You'll just get garbage or a crash. Double-check your indices.

### 10. Floating point comparison

Never compare floating point numbers with `==`. Use a small epsilon:

```cpp
// BAD
if (a == b) { ... }

// GOOD
if (abs(a - b) < 1e-9) { ... }
```

---

## Quick Reference Cheat Sheet

```
Sizes to remember:
  int:       ~2 x 10^9
  long long: ~9 x 10^18
  10^5 elements of 10^9 summed -> use long long
  10^6 elements max reasonable array size in most problems

Common MOD: 1000000007 (10^9 + 7, it's prime)

Time complexity rules of thumb (for ~10^8 operations/second):
  n <= 10       -> O(n!) or O(2^n)          brute force / bitmask
  n <= 20       -> O(2^n) or O(n * 2^n)     bitmask DP
  n <= 100      -> O(n^3)                   Floyd-Warshall, matrix
  n <= 5000     -> O(n^2)                   simple DP, nested loops
  n <= 10^5     -> O(n log n)               sorting, segment trees
  n <= 10^6     -> O(n)                     linear scan, two pointers
  n <= 10^8     -> O(n) barely              very simple loop
```

---

That's the core C++ you need to start solving competitive programming problems. The best way to learn is to practice -- go solve problems on Codeforces, AtCoder, or LeetCode and look up whatever you don't know as you go. Good luck!
