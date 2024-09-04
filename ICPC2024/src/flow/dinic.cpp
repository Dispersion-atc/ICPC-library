#include <bits/stdc++.h>

//using ll=long long;
struct Dinic{
    struct Edge{
        int to,rev;
        ll cap;
    };
    static constexpr ll INF=2e18;

    vector<vector<Edge>> G;
    vector<int> level,iter;

    Dinic()=default;
    explicit Dinic(int V):G(V),level(V),iter(V){}

    void add_edge(int u,int v,ll cap){
        G[u].push_back({v,(int)G[v].size(),cap});
        G[v].push_back({u,(int)G[u].size()-1,0});
    }
    ll max_flow(int s,int t){
        ll flow=0;
        while(bfs(s,t)){
            fill(iter.begin(),iter.end(),0);
            ll f=0;
            while((f=dfs(s,t,INF))>0)flow+=f;
        }
        return flow;
    }

    set<int> min_cut(int s){
        stack<int> st;
        set<int> visited;
        st.push(s);
        visited.insert(s);
        while(!st.empty()){
            int v=st.top();
            st.pop();
            for(auto& e:G[v]){
                if(e.cap>0&&!visited.count(e.to)){
                    visited.insert(e.to);
                    st.push(e.to);
                }
            }
        }
        return visited;
    }

    bool bfs(int s,int t){
        fill(level.begin(),level.end(),-1);
        level[s]=0;
        queue<int> q;
        q.push(s);
        while(!q.empty()&&level[t]==-1){
            int v=q.front();
            q.pop();
            for(auto &e: G[v]){
                if(e.cap>0&&level[e.to]==-1){
                    level[e.to]=level[v]+1;
                    q.push(e.to);
                }
            }
        }
        return level[t]!=-1;
    }
    ll dfs(int v,int t,ll f){
        if(v==t)return f;
        for(int&i=iter[v];i<(int)G[v].size();++i){
            Edge&e=G[v][i];
            if(e.cap>0&&level[v]<level[e.to]){
                ll d=dfs(e.to,t,min(f,e.cap));
                if(d>0){
                    e.cap-=d;
                    G[e.to][e.rev].cap+=d;
                    return d;
                }
            }
        }
        return 0;
    }
};