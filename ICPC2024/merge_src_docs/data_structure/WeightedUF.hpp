/*
- `WeightedUF<ll> uf(N)` : 初期化
- `merge(u, v, x)` : $A[u]-A[v]=x$ とする．過去の情報と矛盾があるなら `false`，ないなら `true` が返ってくる
- `diff(u, v)` : $A[v] - A[u]$ を返す．過去の情報から定まらない場合 assert が起きる
*/

template <class S>
struct WeightedUF {
  vi par;
  vector<S> d;

  WeightedUF(int N) {
    par.resize(N);
    rep(i, N) par[i] = i;
    d.assign(N, 0);
  }

  int root(int v) {
    if (par[v] == v) return v;
    int p = root(par[v]);
    d[v] += d[par[v]];
    return par[v] = p;
  }

  bool merge(int u, int v, S x) {
    // set A[u] - A[v] = x
    int ru = root(u), rv = root(v);
    if (ru == rv) return d[v] - d[u] == x;
    par[rv] = ru;
    d[rv] = d[u] + x - d[v];
    return true;
  }

  bool same(int u, int v) { return root(u) == root(v); }

  S diff(int u, int v) {
    // calc A[u] - A[v]
    assert(same(u, v));
    return d[v] - d[u];
  }
};