# Topic 10: Advanced Topics

These are techniques that appear at the **Expert+ level** in competitive programming (roughly Codeforces 1800+ / USACO Gold and above). They show up regularly in Division 1 contests and are essential for solving harder problems. Mastering even the basics of each area here will unlock a significant number of problems that are otherwise unapproachable.

---

## 10.1 Disjoint Set Union (DSU)

DSU (also called Union-Find) maintains a collection of disjoint sets and supports two operations efficiently: **find** (which set does an element belong to?) and **union** (merge two sets). With path compression and union by rank, both operations run in nearly O(1) amortized time — specifically O(alpha(n)), where alpha is the inverse Ackermann function.

### Template

```cpp
struct DSU {
    vector<int> parent, rank_;

    DSU(int n) : parent(n), rank_(n, 0) {
        iota(parent.begin(), parent.end(), 0);
    }

    int find(int x) {
        if (parent[x] != x)
            parent[x] = find(parent[x]); // path compression
        return parent[x];
    }

    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return false;
        // union by rank
        if (rank_[a] < rank_[b]) swap(a, b);
        parent[b] = a;
        if (rank_[a] == rank_[b]) rank_[a]++;
        return true;
    }

    bool connected(int a, int b) {
        return find(a) == find(b);
    }
};
```

**Key applications:**
- Kruskal's MST algorithm
- Dynamic connectivity (offline)
- Connected components maintenance
- Cycle detection in undirected graphs

---

## 10.2 Geometry Basics

Computational geometry problems require precise handling of coordinates, cross products, and convex hulls. Integer arithmetic is preferred over floating-point whenever possible to avoid precision issues.

### Point Struct and Cross Product

```cpp
struct Point {
    long long x, y;

    Point operator-(const Point& o) const {
        return {x - o.x, y - o.y};
    }

    long long cross(const Point& o) const {
        return x * o.y - y * o.x;
    }

    long long dot(const Point& o) const {
        return x * o.x + y * o.y;
    }

    bool operator<(const Point& o) const {
        return tie(x, y) < tie(o.x, o.y);
    }
};

// Returns positive if C is to the left of line A->B,
// negative if to the right, zero if collinear.
long long cross(Point A, Point B, Point C) {
    return (B - A).cross(C - A);
}
```

### Convex Hull (Andrew's Monotone Chain)

```cpp
vector<Point> convex_hull(vector<Point> pts) {
    int n = pts.size();
    if (n < 2) return pts;
    sort(pts.begin(), pts.end());

    vector<Point> hull;

    // Lower hull
    for (auto& p : pts) {
        while (hull.size() >= 2 &&
               cross(hull[hull.size()-2], hull[hull.size()-1], p) <= 0)
            hull.pop_back();
        hull.push_back(p);
    }

    // Upper hull
    int lower_size = hull.size();
    for (int i = n - 2; i >= 0; i--) {
        while ((int)hull.size() > lower_size &&
               cross(hull[hull.size()-2], hull[hull.size()-1], pts[i]) <= 0)
            hull.pop_back();
        hull.push_back(pts[i]);
    }

    hull.pop_back(); // remove last point (duplicate of first)
    return hull;
}
```

**Cross product interpretation:**
- `cross(A, B, C) > 0` means C is to the **left** of directed line A->B (counter-clockwise turn)
- `cross(A, B, C) < 0` means C is to the **right** (clockwise turn)
- `cross(A, B, C) == 0` means A, B, C are **collinear**

---

## 10.3 Bitmask DP

When the state space involves subsets of a small set (n <= 20 or so), we can represent each subset as a bitmask (an integer where bit i indicates whether element i is included). This leads to "bitmask DP" where we iterate over all 2^n subsets.

### Key Operations

```cpp
// Iterate over all subsets of {0, 1, ..., n-1}
for (int mask = 0; mask < (1 << n); mask++) {
    // process subset represented by mask
}

// Check if element i is in the subset
bool has_i = (mask >> i) & 1;

// Add element i to the subset
int new_mask = mask | (1 << i);

// Remove element i from the subset
int new_mask = mask & ~(1 << i);

// Iterate over all submasks of a given mask
for (int sub = mask; sub > 0; sub = (sub - 1) & mask) {
    // process submask 'sub'
}
```

### Classic Example: Traveling Salesman (TSP)

```cpp
// dp[mask][i] = min cost to visit the set of cities in 'mask',
//               ending at city i
// Transition: dp[mask | (1<<j)][j] = min(dp[mask][i] + dist[i][j])
//             for all j not in mask

vector<vector<long long>> dp(1 << n, vector<long long>(n, INF));
dp[1][0] = 0; // start at city 0

for (int mask = 1; mask < (1 << n); mask++) {
    for (int i = 0; i < n; i++) {
        if (!(mask & (1 << i))) continue;
        if (dp[mask][i] == INF) continue;
        for (int j = 0; j < n; j++) {
            if (mask & (1 << j)) continue;
            int nmask = mask | (1 << j);
            dp[nmask][j] = min(dp[nmask][j], dp[mask][i] + dist[i][j]);
        }
    }
}
```

Time complexity: O(2^n * n^2). Feasible for n up to about 20.

---

## 10.4 Meet in the Middle

When brute-forcing over all 2^n subsets is too slow (n ~ 40), we can split the set into two halves of size n/2, enumerate all 2^(n/2) subsets for each half independently, and then combine the results. This reduces complexity from O(2^n) to O(2^(n/2) * log(2^(n/2))) = O(n * 2^(n/2)).

### General Pattern

```
1. Split the input into two halves A and B.
2. Enumerate all 2^(|A|) subsets of A, storing results.
3. Sort or index the results from step 2.
4. Enumerate all 2^(|B|) subsets of B.
5. For each subset of B, binary search / two-pointer into
   the stored results from A to find the best combination.
```

This technique is most commonly used for:
- Subset sum problems with n up to 40
- Counting subsets whose sum equals a target
- Optimization problems over subsets that are too large for full enumeration

---

## 10.5 Game Theory: Nim and Sprague-Grundy

### Nim

In classic Nim, two players take turns removing any positive number of stones from a single pile. The player who takes the last stone wins.

**Theorem:** The first player wins if and only if the XOR of all pile sizes is non-zero.

```cpp
int xor_sum = 0;
for (int i = 0; i < n; i++)
    xor_sum ^= pile[i];

if (xor_sum != 0)
    cout << "first\n";  // first player wins
else
    cout << "second\n"; // second player wins
```

### Sprague-Grundy Theory

Every impartial game (both players have the same moves available) is equivalent to a Nim pile of some size. That size is called the **Grundy value** (or nimber) of the game position.

**Computing Grundy values:**

```cpp
// grundy[x] = mex of {grundy[y] : y is reachable from x}
// mex(S) = minimum excludant = smallest non-negative integer not in S

int mex(set<int>& s) {
    int val = 0;
    while (s.count(val)) val++;
    return val;
}

// Example: game where you can remove 1, 2, or 3 stones
vector<int> grundy(MAX_N);
grundy[0] = 0; // losing position
for (int i = 1; i < MAX_N; i++) {
    set<int> reachable;
    for (int take = 1; take <= 3 && take <= i; take++)
        reachable.insert(grundy[i - take]);
    grundy[i] = mex(reachable);
}
```

**Combining independent games:** When a position consists of multiple independent sub-games, the overall Grundy value is the XOR of the individual Grundy values. The position is losing (for the player to move) if and only if the overall Grundy value is 0.

---

## Solved Problems

| # | Problem | Technique | Difficulty | Solution |
|---|---------|-----------|------------|----------|
| 1 | [CSES - Apple Division](https://cses.fi/problemset/task/1623) | Bitmask brute force | Easy | [Solution](solutions/01_apple_division.cpp) |
| 2 | [CSES - Meet in the Middle](https://cses.fi/problemset/task/1628) | Meet in the middle | Medium | [Solution](solutions/02_meet_in_the_middle.cpp) |
| 3 | [CSES - Hamiltonian Flights](https://cses.fi/problemset/task/1690) | Bitmask DP | Medium | [Solution](solutions/03_hamiltonian_flights.cpp) |
| 4 | [CSES - Nim Game I](https://cses.fi/problemset/task/1730) | Nim (XOR) | Easy | [Solution](solutions/04_nim_game_i.cpp) |
| 5 | [CSES - Nim Game II](https://cses.fi/problemset/task/1098) | Sprague-Grundy | Medium | [Solution](solutions/05_nim_game_ii.cpp) |
| 6 | [CSES - Point Location Test](https://cses.fi/problemset/task/2189) | Cross product | Easy | [Solution](solutions/06_point_location_test.cpp) |

---

## Practice Problems

| # | Problem | Topic | Difficulty |
|---|---------|-------|------------|
| 1 | [CSES - Stick Game](https://cses.fi/problemset/task/1729) | Sprague-Grundy | Easy |
| 2 | [CSES - Grundy's Game](https://cses.fi/problemset/task/2207) | Sprague-Grundy | Hard |
| 3 | [CSES - Another Game](https://cses.fi/problemset/task/2208) | Game Theory | Medium |
| 4 | [CSES - Nim Game III](https://cses.fi/problemset/task/2209) | Nim variant | Medium |
| 5 | [CSES - Point in Polygon](https://cses.fi/problemset/task/2192) | Geometry | Medium |
| 6 | [CSES - Polygon Area](https://cses.fi/problemset/task/2191) | Geometry (Shoelace) | Easy |
| 7 | [CSES - Polygon Lattice Points](https://cses.fi/problemset/task/2193) | Pick's Theorem | Medium |
| 8 | [CSES - Line Segment Intersection](https://cses.fi/problemset/task/2190) | Geometry | Medium |
| 9 | [CSES - Minimum Euclidean Distance](https://cses.fi/problemset/task/2194) | Divide and Conquer Geometry | Hard |
| 10 | [CSES - Convex Hull](https://cses.fi/problemset/task/2195) | Convex Hull | Medium |
| 11 | [CF 1527B1 - Palindrome Game (easy)](https://codeforces.com/problemset/problem/1527/B1) | Game Theory | CF 1500 |
| 12 | [CF 1140D - Minimum Triangulation](https://codeforces.com/problemset/problem/1140/D) | Geometry / Greedy | CF 1200 |
| 13 | [CF 1C - Ancient Berland Circus](https://codeforces.com/problemset/problem/1/C) | Geometry | CF 2100 |
| 14 | [CF 1195C - Basketball Exercise](https://codeforces.com/problemset/problem/1195/C) | DP (bitmask-like states) | CF 1400 |
| 15 | [CF 1551D1 - Domino (easy version)](https://codeforces.com/problemset/problem/1551/D1) | Constructive / Bitmask | CF 1700 |

---

## What to Study Next

Once comfortable with these topics, consider exploring:
- **Heavy-Light Decomposition** for tree path queries
- **Centroid Decomposition** for tree distance problems
- **Persistent Data Structures** for versioned queries
- **FFT / NTT** for polynomial multiplication
- **Suffix Arrays and Suffix Automata** for advanced string problems
- **Flows and Matchings** for network optimization
