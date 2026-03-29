# Topic 6: Graph Algorithms

## What is a Graph?

A graph is a collection of **nodes** (also called vertices) connected by **edges**. Think of it like a map of cities connected by roads.

```
Nodes: 1, 2, 3, 4, 5
Edges: (1,2), (1,3), (2,4), (3,4), (4,5)

    1 --- 2
    |     |
    3 --- 4 --- 5
```

### Types of Graphs

| Type | Description | Example |
|------|-------------|---------|
| **Undirected** | Edges go both ways | Friendships (if A is friends with B, B is friends with A) |
| **Directed** | Edges have direction | Twitter follows (A follows B doesn't mean B follows A) |
| **Weighted** | Edges have costs/values | Road distances between cities |
| **Unweighted** | All edges are equal | Maze (every step costs 1) |
| **Tree** | Connected graph with no cycles, N nodes, N-1 edges | File system directories |
| **DAG** | Directed Acyclic Graph | Course prerequisites |

### Key Terms

- **Adjacent**: Two nodes connected by an edge
- **Degree**: Number of edges connected to a node
- **Path**: Sequence of nodes connected by edges
- **Cycle**: Path that starts and ends at the same node
- **Connected**: Every node can reach every other node
- **Component**: A maximal connected subgraph

---

## Graph Representation

### Adjacency List (What We Use 99% of the Time)

For each node, store a list of its neighbors. This is the best representation for competitive programming because most graphs are sparse (far fewer edges than N^2).

```cpp
// Unweighted graph
int n, m;
vector<int> adj[200005];

// Read edges
for (int i = 0; i < m; i++) {
    int u, v;
    cin >> u >> v;
    adj[u].push_back(v);
    adj[v].push_back(u);  // remove this line for directed graph
}
```

```cpp
// Weighted graph
vector<pair<int,long long>> adj[200005];

for (int i = 0; i < m; i++) {
    int u, v;
    long long w;
    cin >> u >> v >> w;
    adj[u].push_back({v, w});
    adj[v].push_back({u, w});  // remove for directed
}
```

**Time**: O(N + M) space, O(degree) to iterate neighbors.

### Adjacency Matrix (When Needed)

Store a 2D array where `mat[i][j]` = edge weight from i to j.

```cpp
// Only use when N <= ~2500 (memory!) or for Floyd-Warshall
long long dist[505][505];

// Initialize
memset(dist, 0x3f, sizeof(dist));  // set to "infinity"
for (int i = 1; i <= n; i++) dist[i][i] = 0;

// Read edges
for (int i = 0; i < m; i++) {
    int u, v;
    long long w;
    cin >> u >> v >> w;
    dist[u][v] = min(dist[u][v], w);  // handle multiple edges
    dist[v][u] = min(dist[v][u], w);
}
```

**When to use adjacency matrix**: Floyd-Warshall (all-pairs shortest paths), dense graphs (lots of edges), or when you need O(1) edge existence check.

### Grid as Graph

Many problems give you a 2D grid instead of an explicit graph. Each cell is a node, and adjacent cells (up/down/left/right) are edges.

```cpp
int n, m;
char grid[1005][1005];
bool visited[1005][1005];

int dx[] = {-1, 1, 0, 0};
int dy[] = {0, 0, -1, 1};

bool valid(int x, int y) {
    return x >= 0 && x < n && y >= 0 && y < m && grid[x][y] != '#' && !visited[x][y];
}
```

---

## BFS (Breadth-First Search)

BFS explores level by level. It visits all nodes at distance 1 first, then distance 2, etc. This makes it perfect for finding shortest paths in unweighted graphs.

**When to use**: Shortest path in unweighted graph, level-order traversal, checking connectivity.

**Time**: O(N + M)

```cpp
// BFS from source node s
vector<int> dist(n + 1, -1);
queue<int> q;
dist[s] = 0;
q.push(s);

while (!q.empty()) {
    int u = q.front();
    q.pop();
    for (int v : adj[u]) {
        if (dist[v] == -1) {  // not visited
            dist[v] = dist[u] + 1;
            q.push(v);
        }
    }
}
// dist[v] = shortest distance from s to v (-1 if unreachable)
```

### BFS Path Reconstruction

```cpp
vector<int> parent(n + 1, -1);
// During BFS, when visiting v from u:
parent[v] = u;

// After BFS, reconstruct path from s to t:
vector<int> path;
for (int v = t; v != -1; v = parent[v])
    path.push_back(v);
reverse(path.begin(), path.end());
```

### BFS on Grid

```cpp
int dist[1005][1005];
memset(dist, -1, sizeof(dist));
queue<pair<int,int>> q;
dist[sr][sc] = 0;
q.push({sr, sc});

while (!q.empty()) {
    auto [x, y] = q.front();
    q.pop();
    for (int d = 0; d < 4; d++) {
        int nx = x + dx[d], ny = y + dy[d];
        if (valid(nx, ny) && dist[nx][ny] == -1) {
            dist[nx][ny] = dist[x][y] + 1;
            q.push({nx, ny});
        }
    }
}
```

---

## DFS (Depth-First Search)

DFS explores as deep as possible before backtracking. It's great for exploring connected components, detecting cycles, and topological sorting.

**When to use**: Connected components, cycle detection, topological sort, tree problems.

**Time**: O(N + M)

```cpp
// Iterative DFS (safer - no stack overflow)
vector<bool> visited(n + 1, false);
stack<int> st;
st.push(s);
visited[s] = true;

while (!st.empty()) {
    int u = st.top();
    st.pop();
    for (int v : adj[u]) {
        if (!visited[v]) {
            visited[v] = true;
            st.push(v);
        }
    }
}
```

```cpp
// Recursive DFS (simpler code, but risk of stack overflow for N > ~10^5)
void dfs(int u) {
    visited[u] = true;
    for (int v : adj[u]) {
        if (!visited[v]) {
            dfs(v);
        }
    }
}
```

### Counting Connected Components

```cpp
int components = 0;
for (int i = 1; i <= n; i++) {
    if (!visited[i]) {
        dfs(i);  // or BFS
        components++;
    }
}
```

---

## Shortest Path Algorithms

### When to Use Which

| Algorithm | Best For | Time | Handles Negative? |
|-----------|----------|------|-------------------|
| **BFS** | Unweighted graphs | O(N + M) | N/A |
| **Dijkstra** | Non-negative weights, single source | O((N + M) log N) | No |
| **Bellman-Ford** | Negative weights, negative cycle detection | O(N * M) | Yes |
| **Floyd-Warshall** | All-pairs shortest paths, small N | O(N^3) | Yes (no neg cycles) |

### Dijkstra's Algorithm

Finds shortest paths from one source to all other nodes. Requires non-negative edge weights.

**Key idea**: Always process the unvisited node with smallest distance (greedy).

```cpp
// Dijkstra from source s
// Returns shortest distance to all nodes
vector<long long> dist(n + 1, LLONG_MAX);
priority_queue<pair<long long,int>, vector<pair<long long,int>>, greater<>> pq;
dist[s] = 0;
pq.push({0, s});

while (!pq.empty()) {
    auto [d, u] = pq.top();
    pq.pop();
    if (d > dist[u]) continue;  // outdated entry, skip
    for (auto [v, w] : adj[u]) {
        if (dist[u] + w < dist[v]) {
            dist[v] = dist[u] + w;
            pq.push({dist[v], v});
        }
    }
}
```

**Common mistake**: Forgetting the `if (d > dist[u]) continue;` check. Without it, you process nodes multiple times and lose efficiency.

### Bellman-Ford Algorithm

Finds shortest paths from one source. Can handle negative weights and detect negative cycles.

**Key idea**: Relax all edges N-1 times. If you can still relax on the Nth iteration, there's a negative cycle.

```cpp
vector<long long> dist(n + 1, LLONG_MAX);
dist[s] = 0;

// Relax all edges N-1 times
for (int i = 0; i < n - 1; i++) {
    for (auto [u, v, w] : edges) {
        if (dist[u] != LLONG_MAX && dist[u] + w < dist[v]) {
            dist[v] = dist[u] + w;
        }
    }
}

// Check for negative cycle (Nth iteration)
bool negative_cycle = false;
for (auto [u, v, w] : edges) {
    if (dist[u] != LLONG_MAX && dist[u] + w < dist[v]) {
        negative_cycle = true;
        break;
    }
}
```

### Floyd-Warshall Algorithm

Finds shortest paths between ALL pairs of nodes. Only use when N is small (N <= 500).

**Key idea**: For each intermediate node k, check if going through k gives a shorter path.

```cpp
// dist[i][j] is initialized with edge weights, INF if no edge, 0 if i==j
long long INF = 1e18;

for (int k = 1; k <= n; k++)
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++)
            if (dist[i][k] < INF && dist[k][j] < INF)
                dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
```

**Loop order matters!** k must be the outermost loop.

---

## Topological Sort

Orders nodes in a DAG (Directed Acyclic Graph) such that for every edge u -> v, u comes before v.

**When to use**: Course prerequisites, build dependencies, any ordering problem on a DAG.

### Kahn's Algorithm (BFS-based)

```cpp
vector<int> in_degree(n + 1, 0);
for (int u = 1; u <= n; u++)
    for (int v : adj[u])
        in_degree[v]++;

queue<int> q;
for (int i = 1; i <= n; i++)
    if (in_degree[i] == 0)
        q.push(i);

vector<int> order;
while (!q.empty()) {
    int u = q.front();
    q.pop();
    order.push_back(u);
    for (int v : adj[u]) {
        if (--in_degree[v] == 0)
            q.push(v);
    }
}

if (order.size() < n) {
    // Graph has a cycle! No valid topological order.
}
```

### DP on DAG

Once you have a topological order, you can do DP on it. Process nodes in topological order, and for each node, update its neighbors.

```cpp
// Example: longest path in DAG from source 1
vector<long long> dp(n + 1, -1e18);
dp[1] = 0;

for (int u : order) {
    if (dp[u] == -1e18) continue;
    for (auto [v, w] : adj[u]) {
        dp[v] = max(dp[v], dp[u] + w);
    }
}
```

---

## Union-Find (Disjoint Set Union / DSU)

Maintains a collection of disjoint sets. Supports two operations:
- **Find**: Which set does element x belong to?
- **Union**: Merge two sets

**When to use**: Connected components (dynamically adding edges), Kruskal's MST, checking if two nodes are connected.

```cpp
int parent[200005], sz[200005];

void init(int n) {
    for (int i = 1; i <= n; i++) {
        parent[i] = i;
        sz[i] = 1;
    }
}

int find(int x) {
    if (parent[x] != x)
        parent[x] = find(parent[x]);  // path compression
    return parent[x];
}

bool unite(int a, int b) {
    a = find(a); b = find(b);
    if (a == b) return false;  // already same set
    if (sz[a] < sz[b]) swap(a, b);  // union by size
    parent[b] = a;
    sz[a] += sz[b];
    return true;
}
```

**Time**: Nearly O(1) per operation (amortized with path compression + union by size).

---

## Minimum Spanning Tree (MST)

A spanning tree of a graph is a subset of edges that connects all nodes with no cycles. The MST is the spanning tree with minimum total edge weight.

### Kruskal's Algorithm

**Key idea**: Sort all edges by weight. Add edges one by one (smallest first), skipping if it would create a cycle (use Union-Find to check).

```cpp
struct Edge {
    int u, v;
    long long w;
    bool operator<(const Edge& o) const { return w < o.w; }
};

vector<Edge> edges;
sort(edges.begin(), edges.end());
init(n);

long long mst_cost = 0;
int edges_used = 0;

for (auto [u, v, w] : edges) {
    if (unite(u, v)) {
        mst_cost += w;
        edges_used++;
        if (edges_used == n - 1) break;
    }
}

if (edges_used < n - 1) {
    // Graph is not connected, no MST exists
}
```

**Time**: O(M log M) for sorting edges.

---

## Bipartite Check

A graph is bipartite if you can color all nodes with 2 colors such that no adjacent nodes share the same color. Equivalent to: graph has no odd-length cycles.

```cpp
vector<int> color(n + 1, -1);
bool is_bipartite = true;

for (int i = 1; i <= n; i++) {
    if (color[i] != -1) continue;
    queue<int> q;
    q.push(i);
    color[i] = 0;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v : adj[u]) {
            if (color[v] == -1) {
                color[v] = color[u] ^ 1;
                q.push(v);
            } else if (color[v] == color[u]) {
                is_bipartite = false;
            }
        }
    }
}
```

---

## Cycle Detection

### Undirected Graph (DFS)

Track parent during DFS. If you encounter a visited node that isn't your parent, you found a cycle.

### Directed Graph (DFS with coloring)

Use three colors: WHITE (unvisited), GRAY (in current DFS path), BLACK (fully processed). A back edge to a GRAY node means cycle.

```cpp
// 0 = white, 1 = gray, 2 = black
int state[200005];

bool has_cycle = false;

void dfs(int u) {
    state[u] = 1;  // gray
    for (int v : adj[u]) {
        if (state[v] == 1) {
            has_cycle = true;
            return;
        }
        if (state[v] == 0) dfs(v);
    }
    state[u] = 2;  // black
}
```

---

## Common Patterns and Tips

1. **Grid problems ARE graph problems**. Each cell is a node, adjacent cells are edges.
2. **BFS = shortest path in unweighted graphs**. If all edges have weight 1, use BFS, not Dijkstra.
3. **For trees**: N nodes, N-1 edges, exactly one path between any two nodes.
4. **Modified Dijkstra**: Add extra state dimensions (e.g., `dist[node][used_discount]` for problems with special powers).
5. **DP on DAG**: Get topological order first, then do DP in that order.
6. **Union-Find**: Think of it whenever you see "connect" / "merge" / "same group" type queries.
7. **Stack overflow prevention**: For large N (> 10^5), prefer iterative DFS or increase stack size.

---

## Solved Problems

| # | Problem | Technique | Difficulty |
|---|---------|-----------|------------|
| 1 | [Counting Rooms](https://cses.fi/problemset/task/1192) | DFS/BFS on grid, count components | Easy |
| 2 | [Labyrinth](https://cses.fi/problemset/task/1193) | BFS shortest path on grid + path reconstruction | Easy |
| 3 | [Building Roads](https://cses.fi/problemset/task/1666) | Count connected components | Easy |
| 4 | [Message Route](https://cses.fi/problemset/task/1667) | BFS + path reconstruction | Easy |
| 5 | [Building Teams](https://cses.fi/problemset/task/1668) | Bipartite check (BFS coloring) | Easy |
| 6 | [Round Trip](https://cses.fi/problemset/task/1669) | Cycle detection in undirected graph (DFS) | Medium |
| 7 | [Shortest Routes I](https://cses.fi/problemset/task/1671) | Dijkstra's algorithm | Easy |
| 8 | [Shortest Routes II](https://cses.fi/problemset/task/1672) | Floyd-Warshall | Easy |
| 9 | [Flight Discount](https://cses.fi/problemset/task/1195) | Modified Dijkstra with extra state | Medium |
| 10 | [Course Schedule](https://cses.fi/problemset/task/1679) | Topological sort (Kahn's algorithm) | Easy |
| 11 | [Longest Flight Route](https://cses.fi/problemset/task/1680) | DP on DAG (topological order) | Medium |
| 12 | [Road Construction](https://cses.fi/problemset/task/1676) | Union-Find (track components + sizes) | Easy |
| 13 | [Road Reparation](https://cses.fi/problemset/task/1675) | Kruskal's MST | Easy |
| 14 | [Kefa and Park](https://codeforces.com/problemset/problem/580/C) | DFS on tree with constraint | Easy |
| 15 | [Cycle Finding](https://cses.fi/problemset/task/1197) | Bellman-Ford negative cycle detection | Medium |

---

## Practice Problems

| # | Problem | Source | Key Technique | Difficulty |
|---|---------|--------|---------------|------------|
| 1 | [Planets Queries I](https://cses.fi/problemset/task/1750) | CSES | Binary lifting | Medium |
| 2 | [Road Reparation](https://cses.fi/problemset/task/1675) | CSES | MST (Kruskal's) | Easy |
| 3 | [Planet Queries II](https://cses.fi/problemset/task/1160) | CSES | Functional graph | Hard |
| 4 | [Planets and Kingdoms](https://cses.fi/problemset/task/1682) | CSES | SCC (Kosaraju's/Tarjan's) | Medium |
| 5 | [Giant Pizza](https://cses.fi/problemset/task/1684) | CSES | 2-SAT | Hard |
| 6 | [School Dance](https://cses.fi/problemset/task/1696) | CSES | Bipartite matching | Medium |
| 7 | [Coin Collector](https://cses.fi/problemset/task/1686) | CSES | SCC + DP on DAG | Medium |
| 8 | [Flight Routes](https://cses.fi/problemset/task/1196) | CSES | K shortest paths (modified Dijkstra) | Medium |
| 9 | [Investigation](https://cses.fi/problemset/task/1202) | CSES | Dijkstra + counting paths | Medium |
| 10 | [Planets Cycles](https://cses.fi/problemset/task/1751) | CSES | Functional graph cycle detection | Medium |
| 11 | [Game Routes](https://cses.fi/problemset/task/1681) | CSES | DP on DAG (count paths) | Easy |
| 12 | [High Score](https://cses.fi/problemset/task/1673) | CSES | Bellman-Ford + reachability | Medium |
| 13 | [Queue in Lunch](https://codeforces.com/problemset/problem/1037/C) | CF 1037C | Graph / simulation | 1100 |
| 14 | [Collecting Packages](https://codeforces.com/problemset/problem/1294/B) | CF 1294B | Sorting / greedy | 1200 |
| 15 | [Product of Three Numbers](https://codeforces.com/problemset/problem/1294/C) | CF 1294C | Math / brute force | 1300 |
| 16 | [Even-Odd Game](https://codeforces.com/problemset/problem/1472/D) | CF 1472D | Greedy / sorting | 1200 |
| 17 | [Cleaning the Phone](https://codeforces.com/problemset/problem/1475/D) | CF 1475D | Sorting + prefix sums | 1800 |
| 18 | [Same Differences](https://codeforces.com/problemset/problem/1520/D) | CF 1520D | Math / hash map | 1200 |
| 19 | [Infinity Table](https://codeforces.com/problemset/problem/1560/C) | CF 1560C | Math / pattern | 800 |
| 20 | [Colorful Stamp](https://codeforces.com/problemset/problem/1669/D) | CF 1669D | Implementation | 1100 |
| 21 | [Matryoshkas](https://codeforces.com/problemset/problem/1791/D) | CF 1791D | Greedy / hash map | 1200 |
| 22 | [Building an Aquarium](https://codeforces.com/problemset/problem/1873/E) | CF 1873E | Binary search | 1100 |
| 23 | [Minimum Path](https://codeforces.com/problemset/problem/1881/B) | CF 1881B | Graph / implementation | 900 |
| 24 | [Romantic Glasses](https://codeforces.com/problemset/problem/1915/E) | CF 1915E | Prefix sums / hash set | 1300 |
| 25 | [Choose the Different Ones!](https://codeforces.com/problemset/problem/1927/C) | CF 1927C | Greedy / counting | 1000 |
| 26 | [Product of Binary Decimals](https://codeforces.com/problemset/problem/1950/D) | CF 1950D | Brute force / recursion | 1100 |
| 27 | [Tom Riddle's Diary](https://codeforces.com/problemset/problem/785/A) | CF 785A | Implementation / strings | 800 |
| 28 | [Not a Cheap String](https://codeforces.com/problemset/problem/1702/D) | CF 1702D | Greedy / strings | 1000 |
| 29 | [Colorful Graph](https://codeforces.com/problemset/problem/246/D) | CF 246D | BFS/DFS + sets | 1300 |
| 30 | [Mocha and Hiking](https://codeforces.com/problemset/problem/1559/C) | CF 1559C | Graph / greedy | 1200 |
