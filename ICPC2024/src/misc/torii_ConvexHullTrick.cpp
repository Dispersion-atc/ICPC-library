#define ll long long
using P = pair<ll, ll>;

struct ConvexHullTrick {
  // 直線の傾きは単調減少，クエリの x は単調増加
  deque<P> dq;

  void add_line(ll a, ll b) {
    // ax+b の追加
    P p0 = {a, b};
    while (dq.size() >= 2) {
      P p1 = dq[dq.size() - 1];
      P p2 = dq[dq.size() - 2];
      if ((p0.second - p1.second) * (p0.first - p2.first) <
          (p0.second - p2.second) * (p0.first - p1.first))
        break;
      else dq.pop_back();
    }
    dq.push_back(p0);
  }

  ll get_min(ll x) {
    while (dq.size() >= 2) {
      ll v0 = dq[0].first * x + dq[0].second;
      ll v1 = dq[1].first * x + dq[1].second;
      if (v0 <= v1) break;
      dq.pop_front();
    }
    return dq[0].first * x + dq[0].second;
  }
};
