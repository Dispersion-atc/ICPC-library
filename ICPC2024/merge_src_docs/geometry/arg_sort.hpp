/*
y = 0, x < 0 をベースとした偏角ソート, (0, 2π] で考える
arg(a) < arg(b)  <==>  cmp(a, b) == true
sort の比較関数にそのまま代入すればいい
*/

using P = pair<ll, ll>;
bool cmp(P &a, P &b) {
  auto [ax, ay] = a;
  auto [bx, by] = b;
  if(ay < 0) { return (by >= 0 || ax * by - ay * bx > 0); }
  if(ay == 0) { return (ax >= 0 && (by > 0 || (by == 0 && bx < 0))); }
  return (by >= 0 && ax * by - ay * bx > 0);
}
