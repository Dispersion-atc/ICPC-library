vll quotients(ll n) {
  vll res;
  ll i = 1;
  while (i <= n) {
    res.push_back(n / i);
    i = n / (n / i) + 1;
  }
  return res;
}