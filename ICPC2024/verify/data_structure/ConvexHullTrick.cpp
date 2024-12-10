#include "../../merge_src_docs/template/24_template.hpp"
#include "../../merge_src_docs/data_structure/ConvexHullTrick.hpp"

// https://atcoder.jp/contests/jag2015summer-day4/tasks/icpc2015summer_day4_i
void solve1() {
  ll N, T; cin >> N >> T;
  vector<array<ll, 3>> ftp(N);
  rep(i, N) {
    ll t, p, f; cin >> t >> p >> f;
    ftp[i] = {f, t, p};
  }
  sort(all(ftp));
  
  const ll INF = 1e18;
  vector<CHT> cht(T+1);
  vector dp(T+1, vector<ll>(N, -INF));
  rep(i, N) {
    auto [f, t, p] = ftp[i];
    if(t <= T) dp[t][i] = p;
  }
  
  ll res = 0;
  for(ll t = 0; t <= T; ++t) {
    rep(i, N) {
      auto [f, s, p] = ftp[i];
      if(cht[t].dq.size() && t + s <= T) {
        ll tmp = - cht[t].get_min(f) + (p - f*f);
        chmax(dp[t+s][i], tmp);
        // print(t, i, tmp, f, s, p);
      }
      
      ll d = dp[t][i];
      if(d > -INF) {
        cht[t].add_line(-2*f, f*f - d);
      }
      chmax(res, d);
    }
  }
  cout << res << endl;
  
  return;
}

int main() {
  solve1();
  
  return 0;
}
