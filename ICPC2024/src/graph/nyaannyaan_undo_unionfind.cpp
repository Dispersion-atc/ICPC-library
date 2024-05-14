#include <bits/stdc++.h>
using namespace std;

// https://nyaannyaan.github.io/library/data-structure/rollback-union-find.hpp.html
/*
RollbackUnionFind(int sz) : サイズ sz の UnionFind を生成
unite(int x, int y) : x, y のマージ。O(log n) time
find(int k) : k の根を返す。O(log n) time
same(int x, int y) : x, y が同じ連結成分に所属しているか。O(log n) time 

undo() : 直前の unite 操作を取り消す。O(1) time 
snapshot() : 現在の状態を保存する (この状態は rollback()で再現可能)。O(1) time 
get_state() : 現在までに unite が呼ばれた回数を返す。 
rollback(int state = -1) : unite が state 回呼び出された状態までロールバックする。
  - state = -1 であれば、snapshot() で保存した状態までロールバック
*/
struct RollbackUnionFind {
  vector<int> data;
  stack<pair<int, int> > history;
  int inner_snap;

  RollbackUnionFind(int sz) : inner_snap(0) { data.assign(sz, -1); }

  bool unite(int x, int y) {
    x = find(x), y = find(y);
    history.emplace(x, data[x]);
    history.emplace(y, data[y]);
    if (x == y) return false;
    if (data[x] > data[y]) swap(x, y);
    data[x] += data[y];
    data[y] = x;
    return true;
  }

  int find(int k) {
    if (data[k] < 0) return k;
    return find(data[k]);
  }

  int same(int x, int y) { return find(x) == find(y); }

  int size(int k) { return (-data[find(k)]); }

  void undo() {
    data[history.top().first] = history.top().second;
    history.pop();
    data[history.top().first] = history.top().second;
    history.pop();
  }

  void snapshot() { inner_snap = int(history.size() >> 1); }

  int get_state() { return int(history.size() >> 1); }

  void rollback(int state = -1) {
    if (state == -1) state = inner_snap;
    state <<= 1;
    assert(state <= (int)history.size());
    while (state < (int)history.size()) undo();
  }
};
