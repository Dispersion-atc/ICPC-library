#include "../../merge_src_docs/template/24_template.hpp"
#include "../../merge_src_docs/string/z_algo.hpp"

// https://atcoder.jp/contests/jag2018summer-day2/tasks/jag2018summer_day2_h
void solve1() {
  const ll MOD = 1e9 + 7;
  string S; cin >> S;
  ll N = S.length();
  
  vector<int> lcp = z_algo(S);
  vector<ll> imos(N+1, 0);
  // print(lcp);
  ll stock = 0;
  vector<ll> ban(N+1, 0);
  rep(i, N+1) {
    if(i == 0) continue;
    if(stock > 0) ban[i] = 1, stock--;
    chmax(stock, lcp[i]);
  }
  reverse(all(ban));
  ban.pop_back();
  assert((ll)ban.size() == N);
  
  // print(ban);
  
  // {
  //   vector<string> prefix;
  //   rep(i, N) prefix.push_back(S.substr(0, N-i));
  //   vector<string> rev = prefix;
  //   rep(i, N) reverse(all(rev[i]));
    
  //   vector<ll> naive(N, 0);
  //   rep(i, N) {
  //     rep2(j, i+1, N) {
  //       if(rev[j] == rev[i].substr(0, rev[j].size())) naive[i] = 1;
  //     }
  //   }
  //   print(naive);
  // }
  
  ll p26 = 1;
  ll minus = 0;
  rep(i, N) {
    if(ban[i] == 0) minus += p26, minus %= MOD;
    p26 *= 26;
    p26 %= MOD;
  }
  ll res = (p26 - minus + MOD) % MOD;
  cout << res << endl;
  
  return;
}

// https://atcoder.jp/contests/abc141/tasks/abc141_e
void solve2() {
  ll N; cin >> N;
  string S; cin >> S;
  
  ll res = 0;
  rep(i, N) {
    string T = S.substr(i);
    vector<int> lcp = z_algo(T);
    rep(j, N-i) chmax(res, min(j, (ll)lcp[j]));
  }
  cout << res << endl;
  
  return;
}

int main() {
  // solve1();
  solve2();
  
  return 0;
}