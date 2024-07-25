#include <bits/stdc++.h>
using namespace std;

/*
使い方
- build() : 重軽分解を行う
  - 探索順に segtree に順番を振ると良い。つまり、
  seg[i] <- 頂点 rev[i] の情報、とするべき。
- query(int u, int v) : O(log n) 個の列に分解した結果を返す。
  - 返り値は探索順の番号、つまり seg のインデックスに対応している。
    (in[u], in[head[u]]) - ... - (in[head[v]], in[v])
    という順序で返すので、添字の大小に注意。
*/
template<class G>
struct HeavyLightDecomposition {
  G g;
  vector<int> siz, in, out, head, rev, par, depth;
  
  HeavyLightDecomposition() = default;
  HeavyLightDecomposition(G &g) : 
    g(g), siz(g.size()), in(g.size()), out(g.size()), head(g.size()), 
    rev(g.size()), par(g.size()), depth(g.size()) { }
  
  void dfs_siz(int idx, int p) {
    par[idx] = p;
    siz[idx] = 1;
    if (g[idx].size() && g[idx][0] == p) swap(g[idx][0], g[idx].back());
    for (auto &to : g[idx]) {
      if (to == p) continue;
      dfs_siz(to, idx);
      siz[idx] += siz[to];
      if (siz[g[idx][0]] < siz[to]) swap(g[idx][0], to);
    }
    return;
  }
  
  void dfs_depth(int idx, int par) {
    if (par == -1) depth[idx] = 0;
    else depth[idx] = depth[par] + 1;
    
    for (auto &to : g[idx]) {
      if (to == par) continue;
      dfs_depth(to, idx);
    }
    return;
  }
  
  void dfs_hld(int idx, int par, int &times) {
    in[idx] = times++;
    rev[in[idx]] = idx;
    for (auto &to : g[idx]) {
      if (to == par) continue;
      head[to] = (g[idx][0] == to ? head[idx] : to);
      dfs_hld(to, idx, times);
    }
    out[idx] = times;
    return;
  }
  
  void build() {
    dfs_siz(0, -1);
    dfs_depth(0, -1);
    int t = 0;
    dfs_hld(0, -1, t);
    return;
  }
  
  // (u, head[u]) - (x, head[x]) - ... - (head[v], v) という順序で返す
  vector< array<int, 2> > query(int u, int v) {
    vector< array<int, 2> > left;
    vector< array<int, 2> > right;
    while (head[u] != head[v]) {
      if (depth[head[u]] > depth[head[v]]) {
        left.push_back({in[u], in[head[u]]});
        u = par[head[u]];
      }
      else {
        right.push_back({in[head[v]], in[v]});
        v = par[head[v]];
      }
    }
    left.push_back({in[u], in[v]});
    while (right.size()) {
      left.emplace_back(right.back());
      right.pop_back();
    }
    return left;
  }
  
};

/*-----*/

// verified HERE :
// https://judge.u-aizu.ac.jp/onlinejudge/review.jsp?rid=9501592

int main() {
  
  return 0;
}
