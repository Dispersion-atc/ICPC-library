#include "../../src2/template/template.hpp"
#include "../../src2/data_structure/pbds.hpp"

// https://judge.yosupo.jp/problem/ordered_set
void solve1() {
  ordered_set< int > ost;
  int N, Q; cin >> N >> Q;
  rep(i, N) {
    int a; cin >> a;
    ost.insert(a);
  }
  
  while (Q--) {
    int t, x; cin >> t >> x;
    
    if (t == 0) ost.insert(x);
    else if (t == 1) ost.erase(x);
    else if (t == 2) {
      x--;
      auto itr = ost.find_by_order(x);
      cout << (itr == ost.end() ? -1 : *itr) << '\n';
    }
    else if (t == 3) {
      int ans = ost.order_of_key(x + 1);
      cout << ans << '\n';
    }
    else if (t == 4) {
      auto itr = ost.upper_bound(x);
      cout << (itr == ost.begin() ? -1 : *prev(itr)) << '\n';
    }
    else if (t == 5) {
      auto itr = ost.lower_bound(x);
      cout << (itr == ost.end() ? -1 : *itr) << '\n';
    }
    
  }
  
  return;
}

// https://judge.yosupo.jp/problem/associative_array
using ull = unsigned long long;
const ull base = 998244353;

ull H[6] = {314159, 2653589, 3238462, 643383, 27950, 28841971};

struct CustomHash {
  ull operator() (const ull &x) const {
    ull y = 0;
    rep(i, 6) y ^= (x >> (10 * i)) * H[i];
    return y;
  }
};

void solve2() {
  ull Q; cin >> Q;
  gp_hash_table<ull, ull, CustomHash> hmp;
  // gp_hash_table<ull, ull> hmp;
  // unordered_map<ull, ull, CustomHash> hmp;
  
  while (Q--) {
    ull t; cin >> t;
    
    if (t == 0) {
      ull k, v; cin >> k >> v;
      hmp[k] = v;
    }
    else if (t == 1) {
      ull k; cin >> k;
      cout << hmp[k] << '\n';
    }
    
  }
  
  return;
}

int main() {
  // solve1();
  solve2();
  
  return 0;
}
