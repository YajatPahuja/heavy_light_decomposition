#include <bits/stdc++.h>
using namespace std;

const int MAXN = 10005;

vector<pair<int, int>> adj[MAXN];
int eu[MAXN], ev[MAXN], ec[MAXN];
int N;

int par[MAXN], dep[MAXN], sz[MAXN], heavy[MAXN];
int head_of[MAXN], pos[MAXN], cur_pos;

int seg[4 * MAXN];

void seg_build(int node, int l, int r) {
  seg[node] = 0;
  if (l == r)
    return;
  int m = (l + r) / 2;
  seg_build(2 * node, l, m);
  seg_build(2 * node + 1, m + 1, r);
}

void seg_update(int node, int l, int r, int idx, int val) {
  if (l == r) {
    seg[node] = val;
    return;
  }
  int m = (l + r) / 2;
  if (idx <= m)
    seg_update(2 * node, l, m, idx, val);
  else
    seg_update(2 * node + 1, m + 1, r, idx, val);
  seg[node] = max(seg[2 * node], seg[2 * node + 1]);
}

int seg_query(int node, int l, int r, int ql, int qr) {
  if (qr < l || r < ql)
    return 0;
  if (ql <= l && r <= qr)
    return seg[node];
  int m = (l + r) / 2;
  return max(seg_query(2 * node, l, m, ql, qr),
             seg_query(2 * node + 1, m + 1, r, ql, qr));
}

void dfs(int u, int p, int d) {
  par[u] = p;
  dep[u] = d;
  sz[u] = 1;
  heavy[u] = -1;
  int maxSz = 0;
  for (auto [v, e] : adj[u]) {
    if (v == p)
      continue;
    dfs(v, u, d + 1);
    sz[u] += sz[v];
    if (sz[v] > maxSz) {
      maxSz = sz[v];
      heavy[u] = v;
    }
  }
}

void decompose(int u, int h) {
  head_of[u] = h;
  pos[u] = cur_pos++;
  if (heavy[u] != -1)
    decompose(heavy[u], h);
  for (auto [v, e] : adj[u])
    if (v != par[u] && v != heavy[u])
      decompose(v, v);
}

int query_path(int u, int v) {
  int res = 0;
  while (head_of[u] != head_of[v]) {
    if (dep[head_of[u]] < dep[head_of[v]])
      swap(u, v);
    res = max(res, seg_query(1, 0, N - 1, pos[head_of[u]], pos[u]));
    u = par[head_of[u]];
  }
  if (u == v)
    return res;
  if (dep[u] > dep[v])
    swap(u, v);
  return max(res, seg_query(1, 0, N - 1, pos[u] + 1, pos[v]));
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int t;
  cin >> t;

  while (t--) {
    cin >> N;

    for (int i = 1; i <= N; i++)
      adj[i].clear();

    for (int i = 1; i < N; i++) {
      cin >> eu[i] >> ev[i] >> ec[i];
      adj[eu[i]].push_back({ev[i], i});
      adj[ev[i]].push_back({eu[i], i});
    }

    cur_pos = 0;
    dfs(1, 0, 0);
    decompose(1, 1);

    seg_build(1, 0, N - 1);
    for (int i = 1; i < N; i++) {
      int u = eu[i], v = ev[i];
      if (dep[u] < dep[v])
        swap(u, v);
      seg_update(1, 0, N - 1, pos[u], ec[i]);
    }

    string op;
    while (cin >> op && op != "DONE") {
      if (op == "QUERY") {
        int a, b;
        cin >> a >> b;
        cout << query_path(a, b) << "\n";
      } else {
        int i, ti;
        cin >> i >> ti;
        ec[i] = ti;
        int u = eu[i], v = ev[i];
        if (dep[u] < dep[v])
          swap(u, v);
        seg_update(1, 0, N - 1, pos[u], ti);
      }
    }
  }

  return 0;
}