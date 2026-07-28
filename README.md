<div align="center">

# ⚡ Heavy Light Decomposition

**Conquer any tree path query in O(log²N)**

[![Language](https://img.shields.io/badge/Language-C%2B%2B17-blue?style=for-the-badge&logo=cplusplus)](https://en.cppreference.com/w/cpp/17)
[![Algorithm](https://img.shields.io/badge/Algorithm-HLD-cyan?style=for-the-badge)](https://cp-algorithms.com/graph/hld.html)
[![Problem Type](https://img.shields.io/badge/Problem-QTREE%20%7C%20Edge%20Weights-orange?style=for-the-badge)](https://www.spoj.com/problems/QTREE/)
[![Complexity](https://img.shields.io/badge/Query-O(log²N)-green?style=for-the-badge)](/)

</div>

---

## 📖 What Is Heavy Light Decomposition?

> **HLD** is a technique that decomposes a tree into a set of chains, then maps those chains onto a linear array — enabling powerful **segment tree** queries and updates on any root-to-leaf or node-to-node path in **O(log²N)** time.

The core insight: when traversing from any node `u` to node `v`, you cross at most **O(log N)** different chains. Each chain crossing is a single contiguous segment tree query.

---

## 🌳 Visual Overview

### The Tree → Chains Mapping

![Heavy Light Decomposition Tree Diagram](assets/hld_diagram.png)

> **Cyan / teal edges** = Heavy edges (child with the largest subtree)  
> **Gray dashed edges** = Light edges (all other children)

Each connected sequence of heavy edges forms a **heavy chain**. During decomposition, nodes are assigned DFS positions such that every chain occupies a **contiguous segment** in the array below.

---

### How a Path Query Works

![Query Path Flow Diagram](assets/hld_query_flow.png)

When querying the max edge weight between nodes `u` and `v`:
1. While `u` and `v` are on **different chains** → query the deeper chain's segment, then jump to `par[head]`
2. Once on the **same chain** → query the remaining segment directly
3. Take the **global max** across all partial queries

---

## 🧩 Algorithm Breakdown

```
STEP 1 ─ DFS  ──────────────────────────────────────────────────────
  For every node u, compute:
    • par[u]    → parent
    • dep[u]    → depth from root
    • sz[u]     → subtree size
    • heavy[u]  → child with the largest subtree  ← the KEY choice

STEP 2 ─ DECOMPOSE  ─────────────────────────────────────────────────
  Assign a DFS position (pos[u]) such that:
    • Heavy children are visited FIRST  (contiguous positions!)
    • Light children each start a NEW chain
    • head_of[u] = chain head node of u

STEP 3 ─ SEGMENT TREE  ──────────────────────────────────────────────
  Map edge weights onto node positions (assign each edge's weight
  to the deeper endpoint's pos[]), then use a max segment tree.

STEP 4 ─ QUERY / UPDATE  ────────────────────────────────────────────
  query_path(u, v):
    while different chains → seg_query + jump up
    same chain             → seg_query remaining range
  
  CHANGE i ti:
    seg_update at pos of deeper endpoint of edge i
```

---

## 🗂️ Code Architecture

```
main.cpp
│
├── Global Arrays
│   ├── adj[MAXN]          ← Adjacency list: {neighbor, edge_index}
│   ├── eu[], ev[], ec[]   ← Edge endpoints and weights (1-indexed)
│   ├── par[], dep[], sz[] ← DFS metadata per node
│   ├── heavy[]            ← Heavy child of each node (-1 if leaf)
│   ├── head_of[], pos[]   ← Chain head and DFS position per node
│   └── seg[4*MAXN]        ← Segment tree array
│
├── Segment Tree  ──── O(log N) per operation
│   ├── seg_build(node, l, r)              → initialise to 0
│   ├── seg_update(node, l, r, idx, val)   → point update
│   └── seg_query(node, l, r, ql, qr)     → range max query
│
├── HLD Core
│   ├── dfs(u, parent, depth)    → populate par/dep/sz/heavy
│   ├── decompose(u, chain_head) → assign pos[] and head_of[]
│   └── query_path(u, v)         → cross-chain max edge query
│
└── main()
    ├── Read N nodes + N-1 edges (with weights)
    ├── dfs(1, 0, 0)  →  decompose(1, 1)
    ├── seg_build + load edge weights into segment tree
    └── Process "QUERY a b" and "CHANGE i ti" until "DONE"
```

---

## 📐 Key Data Structures

### Arrays at a Glance

| Array | Size | Purpose |
|-------|------|---------|
| `adj[u]` | `MAXN` | Adjacency list storing `{neighbor, edge_index}` |
| `eu[i]`, `ev[i]`, `ec[i]` | `MAXN` | Edge `i`: endpoints and weight |
| `par[u]` | `MAXN` | Parent of node `u` in rooted tree |
| `dep[u]` | `MAXN` | Depth of node `u` (root = 0) |
| `sz[u]` | `MAXN` | Subtree size rooted at `u` |
| `heavy[u]` | `MAXN` | Heavy child of `u` (`-1` if leaf) |
| `head_of[u]` | `MAXN` | Head of the chain containing `u` |
| `pos[u]` | `MAXN` | DFS-order position in segment tree |
| `seg[4*N]` | `4×MAXN` | Segment tree for max queries |

---

## 🔑 The Heavy Child Rule (heart of HLD)

```cpp
// Inside dfs():
if (sz[v] > maxSz) {
    maxSz = sz[v];
    heavy[u] = v;      // ← child with LARGEST subtree = heavy child
}
```

This single choice guarantees that any root-to-leaf path crosses **at most O(log N) light edges** — because each time you cross a light edge, the subtree size at least doubles.

---

## 🔗 Chain Decomposition (step by step)

```
decompose(u, h):
  1. head_of[u] = h          // mark chain head
  2. pos[u]     = cur_pos++  // assign flat position
  3. recurse into heavy[u] with SAME head h   ← extends the chain
  4. recurse into all light children with head = child itself
                                              ← starts new chains
```

### Example on a 7-node tree

```
Tree (rooted at 1):
                    1  (sz=7)
                   / \
             (h) 2    3  (sz=2)
                / \    \
          (h) 4    5    6
              |
          (h) 7

Heavy edges: 1→2, 2→4, 4→7    (one chain: 1─2─4─7)
Light  edges: 1→3, 2→5, 3→6   (separate chains: 3─6, 5, ...)

DFS Positions assigned:
  pos[1]=0, pos[2]=1, pos[4]=2, pos[7]=3   ← Chain A (contiguous!)
  pos[3]=4, pos[6]=5                        ← Chain B
  pos[5]=6                                  ← Chain C

Flat array (segment tree):
  Index: [ 0 ][ 1 ][ 2 ][ 3 ][ 4 ][ 5 ][ 6 ]
  Node:  [ 1 ][ 2 ][ 4 ][ 7 ][ 3 ][ 6 ][ 5 ]
```

---

## ⚙️ Operations Supported

### `QUERY a b` — Maximum edge weight on path a → b

```cpp
int query_path(int u, int v) {
    int res = 0;
    while (head_of[u] != head_of[v]) {         // different chains
        if (dep[head_of[u]] < dep[head_of[v]])
            swap(u, v);                         // always lift the deeper one
        res = max(res, seg_query(1, 0, N-1,
                      pos[head_of[u]], pos[u]));
        u = par[head_of[u]];                    // jump above chain
    }
    if (u == v) return res;                     // LCA reached, no edge
    if (dep[u] > dep[v]) swap(u, v);
    return max(res, seg_query(1, 0, N-1,        // query final segment
                   pos[u]+1, pos[v]));          // +1: skip LCA (edge weights!)
}
```

> **Why `pos[u]+1`?** Edge weights are stored at the **deeper** node. The LCA itself holds an edge to its parent, not between the two query nodes — so we skip it.

### `CHANGE i ti` — Update edge i's weight to ti

```cpp
ec[i] = ti;
int u = eu[i], v = ev[i];
if (dep[u] < dep[v]) swap(u, v);   // u = deeper node
seg_update(1, 0, N-1, pos[u], ti); // update at deeper endpoint's position
```

---

## 📊 Complexity Analysis

| Operation | Time Complexity | Space Complexity |
|-----------|----------------|-----------------|
| `dfs` (preprocessing) | `O(N)` | `O(N)` |
| `decompose` (preprocessing) | `O(N)` | `O(N)` |
| `seg_build` | `O(N)` | `O(N)` |
| `QUERY a b` | `O(log²N)` | `O(log N)` stack |
| `CHANGE i ti` | `O(log N)` | `O(log N)` stack |
| **Total per test case** | **O((N+Q) log²N)** | **O(N)** |

> The `log²N` factor comes from: at most `O(log N)` chain crossings × `O(log N)` per segment tree query.

---

## 🚀 How to Compile & Run

```bash
# Compile with C++17
g++ -O2 -std=c++17 -o hld main.cpp

# Run
./hld
```

### Input Format

```
T                       ← number of test cases
N                       ← number of nodes
u1 v1 w1               ← N-1 edges: endpoints + weight
u2 v2 w2
...
QUERY a b              ← print max edge weight on path a→b
CHANGE i ti            ← set edge i's weight to ti
DONE                   ← end of this test case
```

### Sample Input / Output

```
1
7
1 2 4
2 4 3
4 7 5
1 3 7
2 5 8
3 6 2
QUERY 7 6
QUERY 4 5
CHANGE 1 10
QUERY 7 6
DONE
```

```
7
8
10
```

---

## 💡 Why HLD Over Naive Approaches?

| Approach | Query | Update | Notes |
|----------|-------|--------|-------|
| Brute force path traversal | `O(N)` | `O(1)` | TLE on large trees |
| Euler Tour + Segment Tree | `O(log N)` | `O(log N)` | Works for subtrees, not paths |
| LCA + Sparse Table | `O(log N)` | `O(N log N)` | No efficient updates |
| **HLD + Segment Tree** | **O(log²N)** | **O(log N)** | ✅ Best of both worlds |
| HLD + Sparse Table | `O(log N)` | ❌ | Only for static queries |

---

## 🧠 Key Invariants

```
1. Every node belongs to exactly ONE chain.

2. The heavy path from root → leaf visits O(log N) light edges.
   Proof: crossing a light edge at least DOUBLES remaining subtree size.

3. Nodes on the same chain have CONTIGUOUS pos[] values.
   This is what makes segment tree range queries possible.

4. Edge weight of edge(u, parent[u]) is stored at pos[u].
   (Always stored at the deeper endpoint.)

5. At most O(log N) seg_query calls per query_path invocation.
```

---

## 📁 Repository Structure

```
heavy_light_decomposition/
├── main.cpp          ← Full HLD implementation (C++17)
├── assets/
│   ├── hld_diagram.png      ← Tree decomposition visual
│   └── hld_query_flow.png   ← Path query & segment tree visual
└── README.md         ← You are here
```

---

<div align="center">

**Built with ❤️ for competitive programming**

*If this helped you, consider giving the repo a ⭐*

</div>
