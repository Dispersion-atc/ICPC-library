#include "../../merge_src_docs/template/24_template.hpp"
#include "../../merge_src_docs/math/fast_prime.hpp"

// https://yukicoder.me/problems/1967
void solve1() {
  ll T; cin >> T;
  while(T--) {
    ll N; cin >> N;
    cout << N << ' ' << is_prime(N) << '\n';
  }
  
  return;
}

// https://codeforces.com/gym/100753
// Problem F
void solve2() {
  ll N; cin >> N;
  vector<ll> primes = factor(N);
  
  unordered_map<ll, ll> ump;
  for(auto p : primes) {
    ump[p] += 1;
  }
  
  ll res = 1;
  for(auto [p, val] : ump) {
    res *= (val + 1);
  }
  cout << res << '\n';
  
  return;
}

int main() {
  // solve1();
  solve2();
  
  return 0;
}