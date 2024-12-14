#include "../../merge_src_docs/template/24_template.hpp"
#include "../../merge_src_docs/geometry/convex.hpp"

// https://onlinejudge.u-aizu.ac.jp/services/ice/?problemId=0068
void solve1() {
  while(1) {
    ll N; cin >> N;
    if(N == 0) break;
    
    auto parse = [&](string s) -> pair<ll, ll> {
      ll n = s.size();
      ll id = 0, num = 0;
      for(ll i = 0; i < n; ++i) {
        if('0' <= s[i] && s[i] <= '9') num = num * 10 + (s[i] - '0');
        if(s[i] == '.') id = n-1-i;
      }
      if(s[0] == '-') num *= -1;
      return {num, id};
    };
    
    vector<array<pair<ll, ll>, 2>> vec(N);
    ll f = 0;
    rep(i, N) {
      string S; cin >> S;
      ll id = 0;
      rep(j, (ll)S.size()) {
        if(S[j] == ',') id = j;
      }
      string s1 = S.substr(0, id), s2 = S.substr(id+1);
      // print(s1, s2);
      
      auto [n1, f1] = parse(s1);
      auto [n2, f2] = parse(s2);
      vec[i][0] = {n1, f1};
      vec[i][1] = {n2, f2};
      chmax(f, max(f1,f2));
    }
    
    vector<P> pos(N);
    rep(i, N) {
      auto& [n1, f1] = vec[i][0];
      while(f1 < f) {
        n1 *= 10;
        f1++;
      }
      auto& [n2, f2] = vec[i][1];
      while(f2 < f) {
        n2 *= 10;
        f2++;
      }
      
      assert(max(n1, n2) <= (ll)(1.1e9));
      pos[i] = {n1, n2};
    }
    
    vector<P> conv = convex(pos);
    ll res = N - conv.size();
    cout << res << endl;
  }
  
  return;
}

int main() {
  solve1();
  
  return 0;
}