#include "../../src2/others/template.hpp"
#include "../../src2/data_structure/BIT.hpp"

int main() {
  vector<ll> A{3, 1, 4, 1, 5};
  
  ll n = A.size();
  BIT fw(n);
  rep(i, n) fw.add(i, A[i]);
  rep(i, n+1) cout << fw.sum(i) << ' ';
  cout << endl;
  // [0, 3, 4, 8, 9, 14] -> OK
  
  return 0;
}