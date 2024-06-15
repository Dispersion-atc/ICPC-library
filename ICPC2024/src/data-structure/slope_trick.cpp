//using ll=long long;
struct slope_trick{
    ll maxsize=2e5+10;
    ll minf;
    priority_queue<ll> L;
    priority_queue<ll, vector<ll>, greater<ll>> R;
    ll addL, addR;
    slope_trick(int siz=-1){
        if(siz==-1)siz=maxsize;
        rep(i,siz){
            L.push(-1e18);
            R.push(1e18);
        }
        minf = 0;
        addL = 0;
        addR = 0;
    }
    ll get_min(){return minf;}
    //f(x)<-f(x)+max(x-a,0)
    void add_right(ll a){
        a-=addL;
        minf += max(L.top()-a,0ll);
        L.push(a);
        R.push(L.top()+addL-addR);
        L.pop();
    }

    //f(x)<-f(x)+max(a-x,0)
    void add_left(ll a){
        a-=addR;
        minf += max(a-R.top(),0ll);
        R.push(a);
        L.push(R.top()+addR-addL);
        R.pop();
    }

    //f(x)<-f(x)+|x-a|
    void add(ll a){
        add_left(a);
        add_right(a);
    }

    void add_all_left(ll a){
        addL+=a;
    }
    void add_all_right(ll a){
        addR+=a;
    }

    //g(x)=min{f(y)|y\in[x-b,x-a]}
    void sliding_minimum(ll b,ll a){
        add_all_left(a);
        add_all_right(b);
    }

};
