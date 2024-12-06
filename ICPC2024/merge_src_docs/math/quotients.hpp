// {floor (N/x) | 1<= x <= N} を列挙．N = 10 なら (10, 5, 3, 2, 1)
vll quotients(ll n) {
  vll res;
  ll i = 1;
  while(i <= n) {
    res.push_back(n / i);
    i = n / (n / i) + 1;
  }
  return res;
}