#include <../graph/SCC.hpp>

struct two_sat {
  int n;
  vector<pair<int, int>> edge;

  two_sat(int n) : n(n) {}

  void add_clause(int i, int f, int j, int g) {
    edge.push_back({2 * i + (1 - f), 2 * j + g});
    edge.push_back({2 * j + (1 - g), 2 * i + f});
  }

  vi calc() {
    SCC scc(2 * n, edge);
    vvi group = scc.group;
    vi res(2 * n);
    rep(i, group.size()) {
      for(auto j : group[i]) res[j] = i;
    }
    vi ans(n);
    rep(i, n) {
      if(res[2 * i] == res[2 * i + 1]) return {};
      ans[i] = (res[2 * i] < res[2 * i + 1]) ? 1 : 0;
    }
    return ans;
  }
};