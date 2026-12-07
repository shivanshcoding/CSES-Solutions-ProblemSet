#include <bits/stdc++.h>
using namespace std;

#define fastio() do { ios::sync_with_stdio(false); cin.tie(nullptr); } while(false)
#define pb push_back
#define sz(x) (static_cast<int>((x).size()))
using vi=vector<int>;

template<typename T>
bool ckmax(T& cur,const T& pick){
    if(cur<pick){
        cur=pick;
        return true;
    }
    return false;
}

template<typename T>
void read(vector<T>& bag){
    for(auto& item:bag) cin>>item;
}

void solve(){
    int n; cin>> n;
    vi h(n);
    read(h);
    vi pl(n,-1),pr(n,-1),st;
    st.reserve(n);
    for(int i=0;i<n;++i){
        while(!st.empty() && h[st.back()]<=h[i]) st.pop_back();
        if(!st.empty()) pl[i]=st.back();
        st.pb(i);
    }
    st.clear();
    for(int i=n-1;i>=0;--i){
        while(!st.empty() && h[st.back()]<=h[i]) st.pop_back();
        if(!st.empty()) pr[i]=st.back();
        st.pb(i);
    }
    vi deg(n,0),dp(n,1),q;
    for(int i=0;i<n;++i){
        if(pl[i]!=-1) ++deg[pl[i]];
        if(pr[i]!=-1) ++deg[pr[i]];
    }
    q.reserve(n);
    for(int i=0;i<n;++i){
        if(deg[i]==0) q.pb(i);
    }
    for(int head=0;head<sz(q);++head){
        int u=q[head];
        for(int p:{pl[u],pr[u]}){
            if(p==-1) continue;
            ckmax(dp[p],dp[u]+1);
            if(--deg[p]==0) q.pb(p);
        }
    }
    cout<<ranges::max(dp)<<'\n';
}

int main(){
    fastio();
    solve();
    return 0;
}