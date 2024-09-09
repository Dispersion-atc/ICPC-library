
//(a∨￢b∨￢c)∧(￢a∨d∨￢e)のように各節に肯定が高々1つのsatは高速に解ける
struct HornSAT{
    int N,n_cl;
    bool valid=1;
    vector<int> pos,n_neg,res;
    vector<vector<int>> neg,lit_to_cl;
    HornSAT(int N):N(N),n_cl(0),lit_to_cl(N),res(N,-1){}
    
    void add_edge(vector<int> neg_lit, int pos_lit=-1){
        n_neg.push_back(neg_lit.size());
        neg.push_back(neg_lit);
        pos.push_back(pos_lit);
        for(int &t:neg_lit) lit_to_cl[t].push_back(n_cl);
        n_cl++;
    }

    void calc(){
        queue<int> conf_cl;
        for(int i=0;i<n_cl;i++)if(n_neg[i]==0&&pos[i]>=0) conf_cl.push(i);
        
        while(!conf_cl.empty()){
            int cur=conf_cl.front();
            conf_cl.pop();
            int r=pos[cur];
            if(r>=0&&res[r]<0){
                res[r]=1;
                for(int &x:lit_to_cl[r]){
                    n_neg[x]--;
                    if(n_neg[x]==0) conf_cl.push(x);
                }
            }
        }
        for(int i=0;i<N;i++)if(res[i]==-1) res[i]=0;
        for(int i=0;i<n_cl;i++){
            int T=0;
            for(int &x:neg[i])if(res[x]==0)T++;
            if(pos[i]>=0 && res[pos[i]]==1)T++;
            if(T==0) valid=0;
        }
    }
    bool check(){return valid;}
    vector<bool> assign(){
        vector<bool> ret(N,false);
        for(int i=0;i<N;i++)ret[i]=(res[i]==1);
        return ret;
    }
};
