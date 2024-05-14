#include <bits/stdc++.h>
using namespace std;

/*
SCC ライブラリ依存
add_edge(i, j, bool_i ,boo_j) で「BOOL[i]==bool_i ||　BOOL[j]==bool_j」という clause を追加
clauseを全て追加し終わった後に calc() をする 
check() で割り当てが存在するか否かを bool 値で返す 
assing() で実際の割り当て方法を一つ求める
*/

struct two_sat {
  int n;
  G edge, group;
  vector<int> group_num;

  two_sat(int n) : n(n), edge(2 * n), group_num(2 * n){};

  void add_imp(int i, int j, bool pos_i, bool pos_j) {
    if (!pos_i) i += n;
    if (!pos_j) j += n;
    edge[i].push_back(j);
  }

  void add_edge(int i, int j, bool pos_i, bool pos_j) {
    add_imp(i, j, !pos_i, pos_j);
    add_imp(j, i, !pos_j, pos_i);
  }

  void calc() {
    SCC S(2 * n, edge);
    group = S.build();
    for (int i = 0; i < group.size(); i++) {
      for (auto v : group[i]) group_num[v] = i;
    }
  }

  bool check() {
    for (int i = 0; i < n; i++) {
      if (group_num[i] == group_num[i + n]) return false;
    }
    return true;
  }

  vector<bool> assign() {
    vector<bool> ret(n, false);
    for (int i = 0; i < n; i++) {
      if (group_num[i] > group_num[i + n]) {
        ret[i] = true;
      }
    }
    return ret;
  }
};
