## 使い方
- `extgcd(ll a, ll b, ll &x, ll &y)` : `ax + by = gcd(a, b)` を満たす `x, y` を格納する．`|x| + |y|` は最小化されるらしい
- `pair<ll, ll> crt(vll &r, vll &m)` : `x = r[i] (mod m[i])` を解く．解が存在しないなら `{-1, -1}`, 存在するなら `{x, lcm(m[1], m[2], ...)}` を返す．
