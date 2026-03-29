# Topic 7: Tree Algorithms

## Table of Contents
- [What is a Tree?](#what-is-a-tree)
- [Rooted Trees](#rooted-trees)
- [Tree Representation](#tree-representation)
- [Tree Traversals](#tree-traversals)
- [Key Concepts](#key-concepts)
- [Euler Tour Technique](#euler-tour-technique)
- [Solved Problems](#solved-problems)
- [Practice Problems](#practice-problems)

---

## What is a Tree?

A **tree** is a connected, undirected graph with `n` nodes and exactly `n - 1` edges. Equivalently, a tree is a connected graph with no cycles. Between any two nodes in a tree, there is exactly one simple path.

Trees appear everywhere in competitive programming: organizational hierarchies, file systems, expression parsing, network routing, and as underlying structures in many graph problems.

---

## Rooted Trees

An unrooted tree becomes a **rooted tree** once we designate one node as the **root** (commonly node 1). This gives the tree a natural top-down orientation and introduces several important terms:

| Term | Definition |
|------|-----------|
| **Root** | The designated top node of the tree. |
| **Parent** | The node directly above a given node on the path to the root. The root has no parent. |
| **Child** | A node directly below a given node. |
| **Leaf** | A node with no children. |
| **Subtree** | The tree formed by a node and all its descendants. |
| **Depth** | The number of edges on the path from the root to a node. The root has depth 0. |
| **Height** | The number of edges on the longest path from a node down to a leaf. A leaf has height 0. |
| **Ancestor** | Node `u` is an ancestor of node `v` if `u` lies on the path from `v` to the root. |
| **Descendant** | Node `v` is a descendant of `u` if `u` is an ancestor of `v`. |

Example tree rooted at node 1:

```
        1           depth 0
       / \
      2   3         depth 1
     /|    \
    4  5    6       depth 2
   /
  7                 depth 3
```

- Node 2 is the parent of nodes 4 and 5.
- The subtree of node 2 contains {2, 4, 5, 7}.
- The height of the tree is 3 (path 1 -> 2 -> 4 -> 7).
- Nodes 5, 6, and 7 are leaves.

---

## Tree Representation

### Adjacency List (Most Common)

For an unrooted tree with `n` nodes and `n - 1` edges:

```cpp
int n;
vector<int> adj[200005];

// Reading the tree
cin >> n;
for (int i = 0; i < n - 1; i++) {
    int u, v;
    cin >> u >> v;
    adj[u].push_back(v);
    adj[v].push_back(u);
}
```

### Rooting a Tree

Given an unrooted tree stored as an adjacency list, we root it at a chosen node (typically node 1) by running a DFS. The parent array records each node's parent, and we avoid revisiting the parent during traversal:

```cpp
int par[200005];

void dfs(int u, int p) {
    par[u] = p;
    for (int v : adj[u]) {
        if (v != p) {
            dfs(v, u);
        }
    }
}

// Root at node 1
dfs(1, 0);
```

### Parent Array (Given Rooted Tree)

Some problems give the tree as a parent array directly. For example, CSES Subordinates gives `p[2], p[3], ..., p[n]` where `p[i]` is the parent of node `i`. We build the adjacency list (or children list) from this:

```cpp
vector<int> children[200005];
for (int i = 2; i <= n; i++) {
    int p;
    cin >> p;
    children[p].push_back(i);
}
```

---

## Tree Traversals

All three standard traversals are DFS-based. For a general (non-binary) tree, "inorder" doesn't apply directly, but preorder and postorder are fundamental.

### Preorder Traversal
Process the node **before** its children.

```cpp
void preorder(int u, int p) {
    // process u here
    for (int v : adj[u]) {
        if (v != p) preorder(v, u);
    }
}
```

Use case: Assigning discovery times, Euler tour entry times.

### Postorder Traversal
Process the node **after** all its children.

```cpp
void postorder(int u, int p) {
    for (int v : adj[u]) {
        if (v != p) postorder(v, u);
    }
    // process u here
}
```

Use case: Computing subtree sizes, subtree aggregates, bottom-up DP.

### Inorder Traversal (Binary Trees Only)
Process left child, then node, then right child.

```cpp
void inorder(int u) {
    if (u == -1) return;
    inorder(left[u]);
    // process u here
    inorder(right[u]);
}
```

Use case: BST in-order gives sorted order.

### BFS (Level-Order) Traversal

```cpp
void bfs(int root) {
    queue<int> q;
    vector<int> dist(n + 1, -1);
    q.push(root);
    dist[root] = 0;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v : adj[u]) {
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                q.push(v);
            }
        }
    }
}
```

Use case: Finding distances from a node, finding diameter endpoints.

---

## Key Concepts

### 1. Subtree Size

One of the most basic and frequently needed computations. Compute in postorder:

```cpp
int sz[200005];

void dfs(int u, int p) {
    sz[u] = 1;
    for (int v : adj[u]) {
        if (v != p) {
            dfs(v, u);
            sz[u] += sz[v];
        }
    }
}
```

### 2. Tree Diameter

The **diameter** of a tree is the length of the longest path between any two nodes. Two classic approaches:

**Two-BFS method:**
1. BFS from any node; let `a` be the farthest node found.
2. BFS from `a`; let `b` be the farthest node found.
3. The distance from `a` to `b` is the diameter.

**DP method (single DFS):**
For each node, track the two longest paths going downward through different children. The diameter is the maximum sum of these two values across all nodes.

### 3. Rerooting Technique

Many problems ask: "compute some value for every node as if it were the root." Recomputing from scratch for each root would be O(n^2). The **rerooting** technique does it in O(n):

1. Root at node 1 and compute the answer for the root using a standard DFS.
2. Run a second DFS that "moves" the root from parent to child, updating the answer incrementally.

This is used in Tree Distances I (max distance from each node) and Tree Distances II (sum of distances from each node).

### 4. Binary Lifting and LCA

**Binary lifting** preprocesses a tree so that the k-th ancestor of any node can be found in O(log n) time.

```
up[v][0] = parent of v
up[v][j] = up[up[v][j-1]][j-1]    (the 2^j-th ancestor)
```

This naturally extends to **Lowest Common Ancestor (LCA)** queries:
1. Bring both nodes to the same depth by jumping with binary lifting.
2. Jump both nodes upward in sync until they meet.

Once we have LCA, we can compute the **distance** between any two nodes:
```
dist(u, v) = depth[u] + depth[v] - 2 * depth[LCA(u, v)]
```

Preprocessing: O(n log n) time and space. Each query: O(log n).

---

## Euler Tour Technique

The **Euler tour** (also called DFS order or timer technique) flattens a tree into an array, allowing subtree queries to be answered with range queries.

During a DFS, record the **entry time** `tin[u]` and **exit time** `tout[u]` for each node:

```cpp
int timer = 0;
int tin[200005], tout[200005];

void euler_tour(int u, int p) {
    tin[u] = ++timer;
    for (int v : adj[u]) {
        if (v != p) euler_tour(v, u);
    }
    tout[u] = timer;
}
```

Key property: Node `v` is in the subtree of node `u` if and only if `tin[u] <= tin[v] <= tout[u]`.

This means the subtree of `u` maps to the contiguous range `[tin[u], tout[u]]` in the Euler tour array. We can then use segment trees or BITs on this flattened array to answer subtree sum queries, subtree updates, and more.

---

## Solved Problems

| # | Problem | Key Technique | Difficulty |
|---|---------|--------------|------------|
| 1 | [Subordinates](https://cses.fi/problemset/task/1674) | Subtree size via DFS | Easy |
| 2 | [Tree Matching](https://cses.fi/problemset/task/1130) | Greedy / DP on tree | Easy-Medium |
| 3 | [Tree Diameter](https://cses.fi/problemset/task/1131) | Two BFS | Easy |
| 4 | [Tree Distances I](https://cses.fi/problemset/task/1132) | Rerooting (max distance) | Medium |
| 5 | [Tree Distances II](https://cses.fi/problemset/task/1133) | Rerooting DP (sum of distances) | Medium |
| 6 | [Company Queries I](https://cses.fi/problemset/task/1687) | Binary lifting (k-th ancestor) | Medium |
| 7 | [Company Queries II](https://cses.fi/problemset/task/1688) | LCA via binary lifting | Medium |
| 8 | [Distance Queries](https://cses.fi/problemset/task/1135) | LCA + depth | Medium |

---

## Practice Problems

| # | Problem | Source | Rating / Difficulty |
|---|---------|--------|-------------------|
| 1 | [Counting Paths](https://cses.fi/problemset/task/1136) | CSES | Medium |
| 2 | [Subtree Queries](https://cses.fi/problemset/task/1137) | CSES | Medium |
| 3 | [Path Queries](https://cses.fi/problemset/task/1138) | CSES | Medium |
| 4 | [Path Queries II](https://cses.fi/problemset/task/1139) | CSES | Hard |
| 5 | [Distinct Colors](https://cses.fi/problemset/task/1139) | CSES | Medium |
| 6 | [Finding a Centroid](https://cses.fi/problemset/task/2079) | CSES | Medium |
| 7 | [Fixed-Length Paths I](https://cses.fi/problemset/task/2080) | CSES | Hard |
| 8 | [Centroid Decomposition](https://cses.fi/problemset/task/2079) | CSES | Hard |
| 9 | [Three Paths on a Tree](https://codeforces.com/problemset/problem/1294/F) | Codeforces | 2000 |
| 10 | [Tree Queries](https://codeforces.com/problemset/problem/1328/E) | Codeforces | 1900 |
| 11 | [MEX Maximizing](https://codeforces.com/problemset/problem/1294/D) | Codeforces | 1600 |
| 12 | [Kefa and Park](https://codeforces.com/problemset/problem/580/C) | Codeforces | 1500 |
| 13 | [Split Into Two Sets](https://codeforces.com/problemset/problem/1702/E) | Codeforces | 1600 |
| 14 | [Mocha and Diana (Easy)](https://codeforces.com/problemset/problem/1559/D1) | Codeforces | 1400 |
| 15 | [Money Trees](https://codeforces.com/problemset/problem/1873/F) | Codeforces | 1300 |
| 16 | [Greetings](https://codeforces.com/problemset/problem/1915/F) | Codeforces | 1500 |
| 17 | [Find the Different Ones](https://codeforces.com/problemset/problem/1927/D) | Codeforces | 1300 |
| 18 | [Nearly Sorted](https://codeforces.com/problemset/problem/1950/E) | Codeforces | 1500 |
| 19 | [Coprime](https://codeforces.com/problemset/problem/1742/D) | Codeforces | 1100 |
| 20 | [Wooden Toy Festival](https://codeforces.com/problemset/problem/1840/D) | Codeforces | 1500 |
