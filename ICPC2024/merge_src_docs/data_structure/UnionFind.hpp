struct dsu {
  int n;
  vi par;

  dsu(int n) : n(n), par(n, -1){};

  int find(int v) {
    if (par[v] < 0) return v;
    return par[v] = find(par[v]);
  }

  bool merge(int x, int y) {
    x = find(x);
    y = find(y);
    if (x == y) return false;
    if (par[x] > par[y]) swap(x, y);
    par[x] += par[y];
    par[y] = x;
    return true;
  }

  int size(int v) { return -par[find(v)]; }

  bool same(int x, int y) { return find(x) == find(y); }
};