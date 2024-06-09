
/*
区間をsetで管理するテク
区間は半開区間で持たせる[L,R)
*/
template<class T>
struct rangeset{
    set<pair<T,T>> S;
    T INF;

    rangeset(){
        INF=2e18;;
        S.insert({INF,INF});
        S.insert({-INF,-INF});
    }
    bool iscovered(T L,T R){
        //assert(L<=R);
        auto itr=S.lower_bound({L+1,L+1});
        itr=prev(itr);
        auto st=*itr;
        return (itr->first<=L&&R<=itr->second);
    }
    bool iscovered(T x){
        return iscovered(x,x+1);
    }
    pair<T,T> covered(T L,T R){
        //assert(L<=R);
        auto itr=S.lower_bound({L+1,L+1});
        itr--;
        auto st=*itr;
        if(itr->first<=L&&R<=itr->second){
            return st;
        }
        else{
            return {INF,INF};
        }
    }
    pair<T,T> covered(T x){
        return covered(x,x+1);
    }
    T insert(T L,T R){
        if(iscovered(L,R))return T(0);
        auto itr=S.lower_bound({L+1,L+1});
        itr=prev(itr);
        T res=T(0);
        auto st=*itr;
        if(itr->first<=L&&L<=itr->second){
            L=st.first;
            res-=itr->second-itr->first;
            itr=S.erase(itr);
        }
        else itr=next(itr);
        while(R>itr->second){
            res-=itr->second-itr->first;
            itr=S.erase(itr);
        }
        if(itr->first<=R&&R<=itr->second){
            res-=itr->second-itr->first;
            R=itr->second;
            itr=S.erase(itr);
        }
        S.insert({L,R});
        res+=R-L;
        return res;
    }
    T insert(T x){
        return insert(x,x+1);
    }

    T erase(T L,T R){
        auto itr=S.lower_bound({L+1,L+1});
        itr=prev(itr);
        T res=T(0);
        auto st=*itr;
        if(itr->first<=L&&R<=itr->second){
            if(itr->first<L)S.insert({itr->first,L});
            if(R<itr->second)S.insert({R,itr->second});
            S.erase(itr);
            return R-L;
        }
        if(itr->first<=L&&L<itr->second){
            res+=itr->second-L;
            if(itr->first<L)S.insert({itr->first,L});
            itr=S.erase(itr);
        }
        else itr=next(itr);

        while(itr->second<=R){
            res+=itr->second-itr->first;
            itr=S.erase(itr);
        }

        if(itr->first<R&&R<=itr->second){
            res+=R-itr->first;
            if(R<itr->second)S.insert({R,itr->second});
            S.erase(itr);
        }
        return res;
    }
    T erase(T x){
        return erase(x,x+1);
    }
};
