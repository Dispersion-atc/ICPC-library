// T ⊂ S ⊂ {1, 2, ..., N} を満たす (T, S) の組を全列挙するやつ
int N;
rep(S, 1 << N) {
  int T = S;
  while (true) {
    // T ⊂ S がここで列挙
    if (T == 0) break;
    T = (T - 1) & S;
  }
}