#include "../../merge_src_docs/template/24_template.hpp"
#include "../../merge_src_docs/geometry/arg_sort.hpp"

using ld = long double;

// https://atcoder.jp/contests/typical90/tasks/typical90_i
void solve1() {
  ll N; cin >> N;
  vector<pair<ll, ll>> pos(N);
  rep(i, N) {
    ll x, y; cin >> x >> y;
    pos[i] = {x, y};
  }
  
  const ld PI = acos(-1);
  const ld EPS = 1e-9;
  auto calc_arg = [&](P a, P b) -> ld {
    ld ta = atan2(a.second, a.first);
    ld tb = atan2(b.second, b.first);
    ld ret = abs(ta - tb);
    if(ret > 2*PI - EPS) ret = abs(ret - 2*PI);   
    ret = 180 - (ret / PI * 180);
    return ret;
  };
  
  ld res = 0.0;
  rep(i, N) {
    vector<pair<P, ll>> diff;
    auto [cx, cy] = pos[i];
    rep(j, N) {
      if(j == i) continue;
      auto [dx, dy] = pos[j];
      diff.emplace_back( make_pair(make_pair(dx-cx, dy-cy), j) );
      diff.emplace_back( make_pair(make_pair(-dx+cx, -dy+cy), N+j) );
    }
    sort(all(diff), [](auto &a, auto &b){
      return cmp(a.first, b.first);
    });
    
    ll D = diff.size();
    rep(j, (ll)diff.size()) {
      auto [p0, id0] = diff[j];
      auto [p1, id1] = diff[(j+1)%D];
      if((id0 < N) == (id1 < N)) continue;
      chmax(res, calc_arg(p0, p1));
      // print(j, id0, id1, res);
    }
  }
  cout << fixed << setprecision(20);
  cout << res << endl;
  
  return;
}

int main() {
  solve1();
  
  return 0;
}