#include "../../merge_src_docs/template/24_template.hpp"
#include "../../merge_src_docs/string/SA.hpp"
#include "../../merge_src_docs/string/LCP.hpp"

// https://atcoder.jp/contests/abc213/tasks/abc213_f
void solve1() {
  ll N; cin >> N;
  string S; cin >> S;
  
  vector<int> sa = fast_SA(S);
  vector<int> lcp = LCP(S, sa);
  
  vector<ll> L(N, 0), R(N, 0);
  const ll INF = 1e9;
  {
    stack<array<ll, 2>> stc; // (val, pos)
    stc.push({-INF, 0});
    L[0] = 0;
    for(ll i = 1; i < N; ++i) {
      ll val = lcp[i-1];
      while(stc.top()[0] >= val) stc.pop();
      ll pid = stc.top()[1];
      L[i] = L[pid] + val * (i - pid);
      stc.push({val, i});
    }
  }
  // print(lcp);
  // print(L);
  {
    stack<array<ll, 2>> stc; // (val, pos)
    stc.push({-INF, N-1});
    R[N-1] = 0;
    for(ll i = N-2; i >= 0; --i) {
      ll val = lcp[i];
      while(stc.top()[0] >= val) stc.pop();
      ll pid = stc.top()[1];
      R[i] = R[pid] + val * (pid - i);
      stc.push({val, i});
    }
  }
  // print(R);
  
  vector<ll> res(N, 0);
  rep(i, N) {
    ll id = sa[i];
    res[id] = L[i] + R[i] + (N - id);
  }
  // print(res);
  rep(i, N) cout << res[i] << '\n';
  
  return;
}

// https://atcoder.jp/contests/practice2/tasks/practice2_i
void solve2() {
  string S; cin >> S;
  vector<int> sa = SA(S);
  vector<int> lcp = LCP(S, sa);
  
  ll N = S.length();
  ll res = N * (N + 1) / 2;
  for(auto val : lcp) res -= val;
  cout << res << '\n';
  
  return;
}

int main() {
  // solve1();
  solve2();
  
  return 0;
}