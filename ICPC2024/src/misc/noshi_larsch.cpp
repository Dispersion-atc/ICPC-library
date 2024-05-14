#include <bits/stdc++.h>
using namespace std;

// https://noshi91.hatenablog.com/entry/2023/02/18/005856

// dp[i] = min_k ( dp[k] + w(k, i) ) , w : Monge を解く
// A[i][k] := dp[k] + w(k, i) とし、
// Monge 行列 A の行最小値を求める問題と捉える

// solve(l, r) の仕様
// <事前条件>
// (0, l] 行の最小値は完全に計算済み
// 第 r 行の最小値が第 [0, l] 列の範囲で計算済み
// <事後条件>
// (l, r] 行の最小値が完全に計算済み

vector<ll> mini(N + 1, 1e18);
vector<int> amin(N + 1, 0);

void check(int i, int k) {
  if (A[i][k] < mini[i]) {
    mini[i] = A[i][k];
    amin[i] = k;
  }
}

void solve(int l, int r) {
  if (r - l == 1) return;
  int m = (l + r) / 2;
  for (int k = amin[l]; k <= amin[r]; k++) check(m, k);
  solve(l, m);
  for (int k = l + 1; k <= m; k++) check(r, k);
  solve(m, r);
}

int main() {
  check(N, 0);
  solve(0, N);
}
