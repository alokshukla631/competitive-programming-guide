# Topic 8: Range Queries

## What Are Range Queries?

A **range query** asks a question about a contiguous subarray: "What is the sum/min/max/GCD of elements from index `l` to index `r`?" A **range update** modifies every element in a subarray at once.

The naive approach processes each query by iterating from `l` to `r`, giving O(n) per query. With up to 200,000 queries on an array of 200,000 elements, that is too slow. Special data structures let us answer queries and perform updates in O(log n) or even O(1) per operation after some preprocessing.

### When to use what

| Scenario | Best tool | Query | Update |
|---|---|---|---|
| Static array, sum/XOR queries | Prefix sums | O(1) | — |
| Static array, min/max/GCD queries | Sparse table | O(1) | — |
| Point updates, range queries | Fenwick tree or Segment tree | O(log n) | O(log n) |
| Range updates, point queries | Difference array or Fenwick tree | O(1) or O(log n) | O(1) or O(log n) |
| Range updates, range queries | Segment tree + lazy propagation | O(log n) | O(log n) |

---

## 1. Prefix Sums (1D)

Build an array `pre` where `pre[i] = a[0] + a[1] + ... + a[i-1]`. Then the sum from index `l` to `r` (0-indexed) is `pre[r+1] - pre[l]`.

```cpp
// Build prefix sums (1-indexed for convenience)
vector<long long> pre(n + 1, 0);
for (int i = 0; i < n; i++)
    pre[i + 1] = pre[i] + a[i];

// Query sum of a[l..r] (0-indexed)
long long range_sum = pre[r + 1] - pre[l];
```

**Time:** O(n) build, O(1) per query.

This same idea works for XOR (since XOR is its own inverse): `pre[i] = a[0] ^ a[1] ^ ... ^ a[i-1]`, and the XOR from `l` to `r` is `pre[r+1] ^ pre[l]`.

---

## 2. Prefix Sums (2D)

For a 2D grid, define `pre[i][j]` = sum of all cells in the rectangle from `(0,0)` to `(i-1, j-1)`. Build with inclusion-exclusion:

```cpp
// grid is n x m (0-indexed), pre is (n+1) x (m+1)
vector<vector<long long>> pre(n + 1, vector<long long>(m + 1, 0));
for (int i = 0; i < n; i++)
    for (int j = 0; j < m; j++)
        pre[i+1][j+1] = grid[i][j] + pre[i][j+1] + pre[i+1][j] - pre[i][j];

// Query sum of rectangle (r1,c1) to (r2,c2) inclusive (0-indexed)
long long rect_sum = pre[r2+1][c2+1] - pre[r1][c2+1] - pre[r2+1][c1] + pre[r1][c1];
```

**Time:** O(nm) build, O(1) per query.

---

## 3. Difference Arrays

A difference array lets you do **range updates in O(1)** and then reconstruct the final array in O(n).

Given array `a`, define `d[0] = a[0]` and `d[i] = a[i] - a[i-1]` for `i >= 1`. To add value `v` to all elements in `a[l..r]`:

```cpp
d[l] += v;
if (r + 1 < n) d[r + 1] -= v;
```

After all updates, reconstruct: `a[i] = d[0] + d[1] + ... + d[i]` (prefix sum of `d`).

**Time:** O(1) per update, O(n) to reconstruct.

---

## 4. Sparse Table (Static RMQ)

A sparse table answers **static** range minimum (or maximum, or GCD) queries in O(1) after O(n log n) preprocessing. It cannot handle updates.

The idea: precompute answers for all ranges whose length is a power of 2. Any range `[l, r]` can be covered by two overlapping power-of-2 ranges, and since `min` is idempotent (taking min of overlapping ranges is fine), we get O(1) queries.

```cpp
const int MAXN = 200005;
const int LOG = 18;
int sp[LOG][MAXN]; // sp[k][i] = min of a[i..i+2^k-1]
int lg[MAXN];      // floor(log2(i))

void build(int a[], int n) {
    lg[1] = 0;
    for (int i = 2; i <= n; i++)
        lg[i] = lg[i / 2] + 1;
    for (int i = 0; i < n; i++)
        sp[0][i] = a[i];
    for (int k = 1; k < LOG; k++)
        for (int i = 0; i + (1 << k) <= n; i++)
            sp[k][i] = min(sp[k-1][i], sp[k-1][i + (1 << (k-1))]);
}

int query(int l, int r) {
    int k = lg[r - l + 1];
    return min(sp[k][l], sp[k][r - (1 << k) + 1]);
}
```

**Time:** O(n log n) build, O(1) per query. **Space:** O(n log n).

---

## 5. Fenwick Tree (Binary Indexed Tree)

A Fenwick tree supports **point updates** and **prefix sum queries** in O(log n). It is compact, fast, and easy to code.

The key insight is that each position `i` stores the sum of a specific range determined by the lowest set bit of `i`.

```cpp
struct Fenwick {
    int n;
    vector<long long> tree;

    Fenwick(int n) : n(n), tree(n + 1, 0) {}

    void update(int i, long long delta) { // 1-indexed
        for (; i <= n; i += i & (-i))
            tree[i] += delta;
    }

    long long query(int i) { // prefix sum [1..i]
        long long s = 0;
        for (; i > 0; i -= i & (-i))
            s += tree[i];
        return s;
    }

    long long query(int l, int r) { // range sum [l..r]
        return query(r) - query(l - 1);
    }
};
```

**Time:** O(log n) per update and per query.

**Fenwick tree for range update, point query:** Instead of storing values, store differences. To add `v` to `[l, r]`: `update(l, v)` and `update(r+1, -v)`. Then `query(i)` gives the value at position `i`.

---

## 6. Segment Tree

A segment tree is the most versatile range query structure. It supports both point/range updates and range queries. Each node stores the answer for a segment of the array; a node's children split that segment in half.

### Point update, range query (sum)

```cpp
struct SegTree {
    int n;
    vector<long long> tree;

    SegTree(int n) : n(n), tree(2 * n, 0) {}

    void build(vector<int>& a) {
        for (int i = 0; i < n; i++) tree[n + i] = a[i];
        for (int i = n - 1; i > 0; i--) tree[i] = tree[2*i] + tree[2*i+1];
    }

    void update(int pos, long long val) { // 0-indexed
        pos += n;
        tree[pos] = val;
        for (pos >>= 1; pos > 0; pos >>= 1)
            tree[pos] = tree[2*pos] + tree[2*pos+1];
    }

    long long query(int l, int r) { // [l, r) 0-indexed
        long long res = 0;
        for (l += n, r += n; l < r; l >>= 1, r >>= 1) {
            if (l & 1) res += tree[l++];
            if (r & 1) res += tree[--r];
        }
        return res;
    }
};
```

### Point update, range query (minimum)

```cpp
struct SegTreeMin {
    int n;
    vector<long long> tree;

    SegTreeMin(int n) : n(n), tree(2 * n, LLONG_MAX) {}

    void build(vector<int>& a) {
        for (int i = 0; i < n; i++) tree[n + i] = a[i];
        for (int i = n - 1; i > 0; i--) tree[i] = min(tree[2*i], tree[2*i+1]);
    }

    void update(int pos, long long val) {
        pos += n;
        tree[pos] = val;
        for (pos >>= 1; pos > 0; pos >>= 1)
            tree[pos] = min(tree[2*pos], tree[2*pos+1]);
    }

    long long query(int l, int r) { // [l, r)
        long long res = LLONG_MAX;
        for (l += n, r += n; l < r; l >>= 1, r >>= 1) {
            if (l & 1) res = min(res, tree[l++]);
            if (r & 1) res = min(res, tree[--r]);
        }
        return res;
    }
};
```

**Time:** O(n) build, O(log n) per update and query.

---

## 7. Lazy Propagation

When we need **range updates** and **range queries**, we extend the segment tree with lazy propagation. Each node stores a pending update that hasn't been pushed to its children yet. Before accessing a node's children, we "push down" the pending update.

```cpp
struct LazySegTree {
    int n;
    vector<long long> tree, lazy;

    LazySegTree(int n) : n(n), tree(4 * n, 0), lazy(4 * n, 0) {}

    void build(vector<int>& a, int v, int tl, int tr) {
        if (tl == tr) { tree[v] = a[tl]; return; }
        int tm = (tl + tr) / 2;
        build(a, 2*v, tl, tm);
        build(a, 2*v+1, tm+1, tr);
        tree[v] = tree[2*v] + tree[2*v+1];
    }

    void push(int v, int tl, int tr) {
        if (lazy[v] != 0) {
            int tm = (tl + tr) / 2;
            apply(2*v, tl, tm, lazy[v]);
            apply(2*v+1, tm+1, tr, lazy[v]);
            lazy[v] = 0;
        }
    }

    void apply(int v, int tl, int tr, long long val) {
        tree[v] += val * (tr - tl + 1);
        lazy[v] += val;
    }

    void update(int v, int tl, int tr, int l, int r, long long val) {
        if (l > tr || r < tl) return;
        if (l <= tl && tr <= r) { apply(v, tl, tr, val); return; }
        push(v, tl, tr);
        int tm = (tl + tr) / 2;
        update(2*v, tl, tm, l, r, val);
        update(2*v+1, tm+1, tr, l, r, val);
        tree[v] = tree[2*v] + tree[2*v+1];
    }

    long long query(int v, int tl, int tr, int l, int r) {
        if (l > tr || r < tl) return 0;
        if (l <= tl && tr <= r) return tree[v];
        push(v, tl, tr);
        int tm = (tl + tr) / 2;
        return query(2*v, tl, tm, l, r) + query(2*v+1, tm+1, tr, l, r);
    }
};
```

**Time:** O(log n) per range update and range query.

---

## Solved Problems

| # | Problem | Data Structure | File |
|---|---------|---------------|------|
| 1 | [Static Range Sum Queries](https://cses.fi/problemset/task/1646) | Prefix sums | [01_static_range_sum.cpp](solutions/01_static_range_sum.cpp) |
| 2 | [Static Range Minimum Queries](https://cses.fi/problemset/task/1647) | Sparse table | [02_static_range_min.cpp](solutions/02_static_range_min.cpp) |
| 3 | [Dynamic Range Sum Queries](https://cses.fi/problemset/task/1648) | Fenwick tree | [03_dynamic_range_sum.cpp](solutions/03_dynamic_range_sum.cpp) |
| 4 | [Dynamic Range Minimum Queries](https://cses.fi/problemset/task/1649) | Segment tree | [04_dynamic_range_min.cpp](solutions/04_dynamic_range_min.cpp) |
| 5 | [Range Xor Queries](https://cses.fi/problemset/task/1650) | Prefix XOR | [05_range_xor.cpp](solutions/05_range_xor.cpp) |
| 6 | [Range Update Queries](https://cses.fi/problemset/task/1651) | Fenwick tree (range update) | [06_range_update.cpp](solutions/06_range_update.cpp) |
| 7 | [Forest Queries](https://cses.fi/problemset/task/1652) | 2D prefix sums | [07_forest_queries.cpp](solutions/07_forest_queries.cpp) |
| 8 | [List Removals](https://cses.fi/problemset/task/1749) | Segment tree (k-th element) | [08_list_removals.cpp](solutions/08_list_removals.cpp) |

---

## Practice Problems

### CSES

| Problem | Key Idea |
|---------|----------|
| [Salary Queries](https://cses.fi/problemset/task/1144) | Fenwick tree with coordinate compression |
| [Prefix Sum Queries](https://cses.fi/problemset/task/2166) | Segment tree storing prefix/suffix/total sums |
| [Pizzeria Queries](https://cses.fi/problemset/task/2206) | Segment tree with min over modified values |
| [Subarray Sum Queries](https://cses.fi/problemset/task/1190) | Segment tree storing max subarray sum |
| [Distinct Values Queries](https://cses.fi/problemset/task/1734) | Offline + Fenwick tree or merge sort tree |
| [Hotel Queries](https://cses.fi/problemset/task/1143) | Segment tree with max, walk down to find position |
| [Polynomial Queries](https://cses.fi/problemset/task/1736) | Lazy segment tree with arithmetic progression updates |
| [Range Queries and Copies](https://cses.fi/problemset/task/1737) | Persistent segment tree |
| [Increasing Array Queries](https://cses.fi/problemset/task/2416) | Offline processing with stack + Fenwick tree |
| [Range Updates and Sums](https://cses.fi/problemset/task/1735) | Lazy segment tree with set/add operations |

### Codeforces

| Problem | Rating | Key Idea |
|---------|--------|----------|
| [1700A - Optimal Path](https://codeforces.com/problemset/problem/1700/A) | 800 | Prefix sums on grid, greedy path |
| [1791F - Range Update Point Query](https://codeforces.com/problemset/problem/1791/F) | 1300 | Fenwick tree tracking digit-sum replacements |
| [1915G - Bicycles](https://codeforces.com/problemset/problem/1915/G) | 1900 | Modified Dijkstra (range query flavor) |
| [1881D - Divide and Equalize](https://codeforces.com/problemset/problem/1881/D) | 1300 | Prime factorization with frequency counting |
| [1927E - Klever Permutation](https://codeforces.com/problemset/problem/1927/E) | 1200 | Construction using difference-array thinking |
| [1950F - 0, 1, 2 Tree](https://codeforces.com/problemset/problem/1950/F) | 1600 | Tree construction, segment-tree-like structure |
| [276C - Little Girl and Maximum Sum](https://codeforces.com/problemset/problem/276/C) | 1500 | Difference array + greedy sorting |
| [1311C - Perform the Combo](https://codeforces.com/problemset/problem/1311/C) | 1300 | Suffix sums to count character frequencies |
| [46D - Parking Lot](https://codeforces.com/problemset/problem/46/D) | 1600 | Segment tree or set-based range tracking |
| [522D - Closest Equals](https://codeforces.com/problemset/problem/522/D) | 1500 | Offline queries + segment tree on distances |
