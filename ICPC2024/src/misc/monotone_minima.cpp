//using ll=long long;
//f_i(i,x)を計算
ll f_i(int i,ll x){
    int p=lower_bound(D[i].begin(),D[i].end(),x)-D[i].begin();
    ll res=(SumD[i][M]-SumD[i][p])-SumD[i][p]+p*x-(M-p)*x;
    return res;
}

void Monotone_Minima(ll left,ll right,ll up,ll down){
    ll mid=(up+down)/2;
    ll mi=1e18;
    ll id=left;
    for(ll w=left;w<right;w++){
        ll nxt=f_i(w,R[mid].first);
        if(nxt<mi){
            id=w;
            mi=nxt;
        }
    }
    AN[R[mid].second]=id;
    if(mid-up>0){
        Monotone_Minima(left,id+1,up,mid);
    }
    if(down-mid>1){
        Monotone_Minima(id,right,mid+1,down);
    }
}

