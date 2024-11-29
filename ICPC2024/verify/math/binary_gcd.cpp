#include "../../src2/template/template.hpp"
#include "../../src2/math/binary_gcd.hpp"

ll GCD(ll a, ll b) {
  if(b == 0) return a;
  return GCD(b, a % b);
}

// https://atcoder.jp/contests/abc118/tasks/abc118_c
void solve1() {
  ll N; cin >> N;
  vector<ll> A(N);
  for(auto &a : A) cin >> a;
  
  ll g = 0;
  for(auto a : A) g = binary_gcd(g, a);
  cout << g << endl;
  
  return;
}

int main() {
  solve1();
  
  return 0;
}