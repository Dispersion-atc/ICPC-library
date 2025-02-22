#include "../../merge_src_docs/template/24_template.hpp"

void solve() {
  ll N;
  cin >> N;
  vector<ll> A(N);
  for(auto &a : A) cin >> a;

  ll sum = accumulate(all(A), 0LL);
  if(deb) print(A);

  cout << sum << endl;

  return;
}

int main() {
  ll T = 1;
  while(T--) { solve(); }

  return 0;
}
