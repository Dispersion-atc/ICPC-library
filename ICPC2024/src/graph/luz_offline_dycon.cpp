#include <bits/stdc++.h>
using namespace std;

/*
依存ライブラリ : undo 可能 union find

OfflineDynamicConnectivity(int N, int Q) : 
  頂点数 N のグラフ、Q 個のクエリで初期化
insert(int idx, int s, int t) : 
  時刻 idx に辺 s-t を追加する
erase(int idx, int s, int t) : 
  時刻 idx に辺 s-t を削除する
build() : 
  追加・削除クエリを与えたのちに呼び出す
run(function<void(int)> f) : 
  build() 後に呼び出すことで、各時刻 t = [0, Q) について f(t) が呼び出される
  O(Q log(Q) log(N)) time
*/

struct OfflineDynamicConnectivity {
  using edge = pair<int, int>;

  RollbackUnionFind uf;
  int V, Q, segsz;
  vector<vector<edge>> seg;
  int comp;

  vector<pair<pair<int, int>, edge>> pend;
  map<edge, int> cnt, appear;

  OfflineDynamicConnectivity(int V, int Q) : uf(V), V(V), Q(Q), comp(V) {
    segsz = 1;
    while (segsz < Q) segsz <<= 1;
    seg.resize(2 * segsz - 1);
  }

  void insert(int idx, int s, int t) {
    auto e = minmax(s, t);
    if (cnt[e]++ == 0) appear[e] = idx;
  }

  void erase(int idx, int s, int t) {
    auto e = minmax(s, t);
    if (--cnt[e] == 0) pend.emplace_back(make_pair(appear[e], idx), e);
  }

  void add(int a, int b, const edge &e, int k, int l, int r) {
    if (r <= a || b <= l) return;
    if (a <= l && r <= b) {
      seg[k].emplace_back(e);
      return;
    }
    add(a, b, e, 2 * k + 1, l, (l + r) >> 1);
    add(a, b, e, 2 * k + 2, (l + r) >> 1, r);
  }

  void add(int a, int b, const edge &e) { add(a, b, e, 0, 0, segsz); }

  void build() {
    for (auto &p : cnt) {
      if (p.second > 0) pend.emplace_back(make_pair(appear[p.first], Q), p.first);
    }
    for (auto &s : pend) {
      add(s.first.first, s.first.second, s.second);
    }
  }

  void run(const function<void(int)> &f, int k = 0) {
    int add = 0;
    for (auto &e : seg[k]) {
      add += uf.unite(e.first, e.second);
    }
    comp -= add;
    if (k < segsz - 1) {
      run(f, 2 * k + 1);
      run(f, 2 * k + 2);
    } else if (k - (segsz - 1) < Q) {
      int query_index = k - (segsz - 1);
      f(query_index);
    }
    for (auto &e : seg[k]) {
      uf.undo();
    }
    comp += add;
  }
};

// verified HERE :
// https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=2235&lang=jp
int main() {
  int N, Q;
  cin >> N >> Q;
  OfflineDynamicConnectivity dycon(N, Q);
  vector<tuple<int, int, int>> query;
  for (int q = 0; q < Q; ++q) {
    int t, u, v;
    cin >> t >> u >> v;

    if (t == 1) dycon.insert(q, u, v);
    if (t == 2) dycon.erase(q, u, v);

    query.emplace_back(t, u, v);
  }
  vector<int> ans(Q, -1);

  dycon.build();
  dycon.run([&](int k) -> void {
    auto [t, u, v] = query[k];
    if (t == 3) ans[k] = dycon.uf.same(u, v);
  });

  for (int q = 0; q < Q; ++q) {
    if (ans[q] == -1) continue;
    cout << (ans[q] == 1 ? "YES" : "NO") << endl;
  }

  return 0;
}
