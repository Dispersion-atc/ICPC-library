ll bostan_mori(vll P, vll Q, ll K) {
  int s = Q.size();
  while (K) {
    // P(x)/Q(x) = P(x)Q(-x)/Q(x)Q(-x)
    vll a(s);
    rep(i, s) {
      if (i & 1)
        a[i] = Q[i];
      else
        a[i] = -Q[i];
    }
    vll P0 = convolution(P, a);
    vll Q0 = convolution(Q, a);
    rep(i, s - 1) P[i] = P0[(K & 1) + 2 * i];
    rep(i, s) Q[i] = Q0[2 * i];
    K >>= 1;
  }
  ll res = P[0] * modpow(Q[0], mod - 2) % mod;
  return (res + mod) % mod;
}

ll kth_term_of_linearly_recurrent_sequence(int d, ll K, vll A, vll C) {
  vll Q(d + 1, 1);
  rep(i, d) Q[i + 1] = -C[i];
  vll P = convolution(Q, A);
  P.resize(d);
  return bostan_mori(P, Q, K);
}