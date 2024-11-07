#include "../../src2/others/template.hpp"
#include "../../src2/data_structure/BIT2D.hpp"

int main() {
  vector<vector<ll>> A{{3, 1, 4}, {1, 5, 9}};
  
  ll h = A.size(), w = A[0].size();
  BIT2D fw(h, w);
  rep(i, h) rep(j, w) fw.add(i, j, A[i][j]);
  
  rep(i, h+1) {rep(j, w+1) cout << fw.sum(i, j) << ' '; cout << endl;}
  
  cout << fw.sum(0, 1, 2, 3) << ' ' << fw.sum(1, 0, 2, 2) << '\n';
  // [[0, 0, 0, 0], [0, 3, 4, 8], [0, 4, 10, 23]]
  // 19, 6
  
  return 0;
}