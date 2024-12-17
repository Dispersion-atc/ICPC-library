// `auto [vs, es] = eulerian(n, edges, true);` :
// オイラー路を取得する．第三引数は有向なら `true`, 無向なら `false`．`vs, es`
// にはオイラー路の頂点列および辺列が返ってくる．もしオイラー路が存在しない場合は
// `vs = {-1}, es = {}` になる
pair<vi, vi> eulerian(int n, vector<pair<int, int>> &edge, bool directed) {
  int m = edge.size();
  vector<vector<pair<int, int>>> G(n);
  rep(i, m) {
    auto [u, v] = edge[i];
    G[u].push_back({v, i});
    if(!directed) G[v].push_back({u, i});
  }
  int s = -1;
  if(directed) {
    vi deg(n, 0);
    for(auto [u, v] : edge) {
      deg[u]++;
      deg[v]--;
    }
    rep(i, n) {
      if(abs(deg[i]) > 1) return {{-1}, {}};
      elif(deg[i] == 1) {
        if(s != -1) return {{-1}, {}};
        s = i;
      }
    }
  }
  else {
    int c = 0;
    rep(i, n) {
      if(G[i].size() & 1) {
        s = i;
        c++;
        if(c > 2) return {{-1}, {}};
      }
    }
  }
  if(s == -1) {
    s = 0;
    rep(i, n) {
      if(G[i].size() > 0) {
        s = i;
        break;
      }
    }
  }

  vi vs, es, used(m, 0);
  vector<pair<int, int>> stc = {{s, -1}};
  while(!stc.empty()) {
    auto [v, e] = stc.back();
    while(G[v].size() > 0) {
      int e_id = G[v].back().second;
      if(used[e_id]) {
        G[v].pop_back();
        continue;
      }
      break;
    }
    if(G[v].size() == 0) {
      vs.push_back(v);
      if(e != -1) es.push_back(e);
      stc.pop_back();
    }
    else {
      auto [v2, e2] = G[v].back();
      G[v].pop_back();
      used[e2] = 1;
      stc.push_back({v2, e2});
    }
  }
  if(es.size() != m) return {{-1}, {}};
  reverse(vs.begin(), vs.end());
  reverse(es.begin(), es.end());
  return {vs, es};
}