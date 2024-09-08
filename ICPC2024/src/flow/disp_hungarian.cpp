#include <bits/stdc++.h>
using namespace std;

// https://ei1333.github.io/library/graph/flow/hungarian.hpp
/*
hungarian(A) : 重み付き行列 A の最小重み最大マッチングを返す。
  返り値は (最小重み、(各列のマッチング先)) のペア
  [重要！！！]
  A は 1-indexed で N <= M を満たす必要がある (0 行目・0 列目はすべて 0 埋めする)
  O(N^2 M) timie
*/
template <typename T>
pair<T, vector<int>> hungarian(vector<vector<T>> &A) {
  const T infty = numeric_limits<T>::max();
  const int N = (int)A.size();
  const int M = (int)A[0].size();
  vector<int> P(M), way(M);
  vector<T> U(N, 0), V(M, 0), minV;
  vector<bool> used;

  for (int i = 1; i < N; i++) {
    P[0] = i;
    minV.assign(M, infty);
    used.assign(M, false);
    int j0 = 0;
    while (P[j0] != 0) {
      int i0 = P[j0], j1 = 0;
      used[j0] = true;
      T delta = infty;
      for (int j = 1; j < M; j++) {
        if (used[j]) continue;
        T curr = A[i0][j] - U[i0] - V[j];
        if (curr < minV[j]) minV[j] = curr, way[j] = j0;
        if (minV[j] < delta) delta = minV[j], j1 = j;
      }
      for (int j = 0; j < M; j++) {
        if (used[j]) U[P[j]] += delta, V[j] -= delta;
        else minV[j] -= delta;
      }
      j0 = j1;
    }
    do {
      P[j0] = P[way[j0]];
      j0 = way[j0];
    } while (j0 != 0);
  }
  return {-V[0], P};
}

// https://judge.yosupo.jp/submission/194097
int main() {
  int N;
  cin >> N;
  vector<vector<long long>> A(N + 1, vector<long long>(N + 1, 0));
  for (int i = 1; i <= N; ++i) {
    for (int j = 1; j <= N; ++j) {
      cin >> A[i][j];
    }
  }

  auto [x, P] = hungarian(A);
  cout << x << endl;
  vector<int> res(N);
  for (int i = 1; i <= N; ++i) {
    res[P[i] - 1] = i - 1;
  }
  for (auto &p : res) cout << p << " ";
  cout << endl;

  return 0;
}
