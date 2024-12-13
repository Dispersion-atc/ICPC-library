/*
- `ll lagrange_hokan(int n, vll y, ll k)` : $f(i)=y_i\ (i=0,1,\dots,n)$ を満たす $n$ 次多項式 $f$ に対して $f(k)$ を $O(n)$ で求める．階乗の逆元が必要．
- `vll naive_lagrange_hokan(int n, vll x, vll y)` : $f(x_i)=y_i (i=0,1,\ldots,n)$ を満たす $n+1$ 次多項式の係数を $O(n^2)$ で求める．
*/

ll lagrange_hokan(int n, vll y, ll k) {
  k = (k % mod + mod) % mod;
  if(k <= n) return y[k];
  vll L(n + 1, 1), R(n + 1, 1);
  rep(i, n) L[i + 1] = L[i] * (k - i) % mod;
  for(int i = n; i >= 1; i--) R[i - 1] = R[i] * (k - i) % mod;
  ll ans = 0;
  rep(i, n + 1) {
    ll tmp = y[i] * L[i] % mod * R[i] % mod * finv[i] % mod * finv[n - i] % mod;
    ans -= ((n - i) & 1 ? tmp : -tmp);
  }
  return (ans % mod + mod) % mod;
}

vll naive_lagrange_hokan(int n, vll x, vll y) {
  rep(i, n + 1) {
    ll t = 1;
    rep(j, n + 1) {
      if(i != j) {
        t *= x[i] - x[j];
        t %= mod;
      }
    }
    y[i] *= inv(t);
    y[i] %= mod;
  }

  vll dp(n + 2, 0);
  dp[0] = -x[0], dp[1] = 1;
  rep2(i, 1, n + 1) {
    vll ndp(n + 2, 0);
    rep(j, n + 2) {
      ndp[j] = -dp[j] * x[i];
      if(j > 0) { ndp[j] += dp[j - 1]; }
      ndp[j] %= mod;
    }
    dp = ndp;
  }
  vll invs(n + 1);
  rep(i, n + 1) invs[i] = powll(x[i], mod - 2);
  vll ans(n + 1);
  rep(i, n + 1) {
    if(y[i] == 0) continue;
    if(x[i] == 0) {
      rep(j, n + 1) {
        ans[j] += dp[j + 1] * y[i];
        ans[j] %= mod;
      }
      continue;
    }
    ll pre = -dp[0] * invs[i] % mod;
    ans[0] += pre * y[i];
    ans[0] %= mod;
    rep2(j, 1, n + 1) {
      ans[j] -= (dp[j] - pre) * invs[i] % mod * y[i];
      ans[j] %= mod;
      pre = -(dp[j] - pre) * invs[i] % mod;
    }
  }
  rep(i, n + 1) ans[i] = (ans[i] % mod + mod) % mod;
  return ans;
}