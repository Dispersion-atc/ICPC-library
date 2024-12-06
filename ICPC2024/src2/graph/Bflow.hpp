// depend on "PrimalDual.hpp"
template<class ft = ll, class ct = ll, template<class, class> class MCF = PrimalDual>
struct Bflow {
  const ct INF = 1e18;
  struct edge {
    ll from, to;
    ft low, high;
    ct cost;

    edge() = default;
    edge(ll f, ll t, ft l, ft h, ct c)
        : from(f), to(t), low(l), high(h), cost(c) {}
  };

  ll N;
  ll S, T; // super vertex
  ll base;
  vector<ft> B;
  MCF<ft, ct> mcf;

  Bflow() = default;
  Bflow(ll n) : N(n + 2), S(n), T(n + 1), base(0), B(N, 0), mcf(N) { }

  void add_edge(ll from, ll to, ft low, ft high, ct cost) {
    if(cost >= 0) {
      base += low * cost;
      B[from] -= low;
      B[to] += low;
      mcf.add_edge(from, to, high - low, cost);
    }
    else {
      base += high * cost;
      B[from] -= high;
      B[to] += high;
      mcf.add_edge(to, from, high - low, -cost); // Be carefull to reverse edge
    }
    return;
  }

  void add_flow(ll s, ll t, ft f) {
    B[s] += f;
    B[t] -= f;
    return;
  }

  pair<ll, ct> calc_min_cost() {
    ft in = 0;
    rep(i, N - 2) {
      if(B[i] > 0) {
        mcf.add_edge(S, i, B[i], ct(0));
        in += B[i];
      }
      else if(B[i] < 0) { mcf.add_edge(i, T, -B[i], ct(0)); }
    }
    auto [F, C] = mcf.min_cost_flow(S, T, in);
    if(F < in) return {0, C + base};  // Infeasible
    else return {1, C + base};  // Possible
  }
};
