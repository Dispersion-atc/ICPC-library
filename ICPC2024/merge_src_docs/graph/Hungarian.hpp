/*
N x N$ 行列 A に対して sum A[i][P[i]] (1 <= i <= N) を最小化する順列 P を返す
最大化したい場合は各要素を -1 倍する
*/

vi hungarian(vector<vll> a) {
  ll inf = 1LL << 60;
  int n = (int)a.size();
  vi p(n);
  rep(i, n) p[i] = i;
  vll h = {0};

  rep2(i, 1, n) {
    h.push_back(0);
    vll d(i + 1, inf);
    vi pre(i + 1, -1), used(i + 1, 0);
    d[i] = 0;
    pre[i] = i;

    rep(_, i + 1) {
      ll min_d = inf;
      int v = -1;
      for(int j = 0; j <= i; j++) {
        if(used[j] == 0 && min_d > d[j] - h[j]) {
          min_d = d[j] - h[j];
          v = j;
        }
      }
      used[v] = 1;
      rep(j, i + 1) {
        if(used[j] == 0 || j == i) {
          ll nd = d[v] - a[v][p[v]] + a[j][p[v]];
          if(d[j] > nd) {
            d[j] = nd;
            pre[j] = v;
          }
        }
      }
    }

    int cur = i;
    while(pre[cur] != i) {
      swap(p[cur], p[pre[cur]]);
      cur = pre[cur];
    }
    h = d;
  }
  return p;
}