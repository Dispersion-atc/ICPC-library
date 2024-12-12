#include "../../merge_src_docs/template/24_template.hpp"
#include "../../merge_src_docs/math/binom.hpp"

// https://atcoder.jp/contests/abc021/tasks/abc021_d
void solve1() {
  mod = 1e9 + 7;
  len = 2e5 + 100;
  precalc();
  
  ll N, K; cin >> N >> K;
  cout << binom(N-1+K, K) << '\n';
  
  return;
}

int main() {
  solve1();
  
  return 0;
}