using P = pair<ll, ll>;
bool cmp(P &a, P &b) {
  auto [ax, ay] = a;
  auto [bx, by] = b;
  if (ay < 0) {
    return (by >= 0 || ax * by - ay * bx > 0);
  }
  if (ay == 0) {
    return (ax >= 0 && (by > 0 || (by == 0 && bx < 0)));
  }
  return (by >= 0 && ax * by - ay * bx > 0);
}

int main() {
  int n;
  cin >> n;
  vector<P> points(n);
  rep(i, n) cin >> points[i].first >> points[i].second;
  sort(points.begin(), points.end(), cmp);
  for (auto [x, y] : points) {
    cout << x << ' ' << y << '\n';
  }
}