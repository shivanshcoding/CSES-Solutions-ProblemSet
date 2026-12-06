#include <bits/stdc++.h>
using namespace std;
struct custom_hash{
    static uint64_t splitmix64(uint64_t x) noexcept{
        x+=0x9e3779b97f4a7c15ULL;
        x=(x^(x>>30))*0xbf58476d1ce4e5b9ULL;
        x=(x^(x>>27))*0x94d049bb133111ebULL;
        return x^(x>>31);
    }
    size_t operator()(uint64_t x) const noexcept{
        static const uint64_t salt=
            static_cast<uint64_t>(chrono::steady_clock::now().time_since_epoch().count());
        return splitmix64(x+salt);
    }
};
#define prDouble(x) (cout<<fixed<<setprecision(10)<<(x))
#define fastio() do{ios::sync_with_stdio(false);cin.tie(nullptr);}while(false)
#define all(x) (x).begin(),(x).end()
#define rall(x) (x).rbegin(),(x).rend()
#define pb push_back
#define f first
#define s second
#define sz(x) (static_cast<int>((x).size()))
using ll=long long;
using ld=long double;
using pll=pair<ll,ll>;
using tll=tuple<ll,ll,ll>;
using vll=vector<ll>;
using vpll=vector<pll>;
using vi=vector<int>;
using vvi=vector<vi>;
using vvll=vector<vll>;
using pii=pair<int,int>;
using vpii=vector<pii>;
constexpr array<int,4> dx{1,-1,0,0},dy{0,0,1,-1};
constexpr array<int,8> ddx{1,1,0,-1,-1,-1,0,1},ddy{0,1,1,1,0,-1,-1,-1};
constexpr ll INF=1'000'000'000'000'000'000LL;
constexpr ll MOD=1'000'000'007LL;
template<typename T>
bool ckmin(T& cur,const T& pick){
    if(pick<cur){
        cur=pick;
        return true;
    }
    return false;
}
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
template<typename T>
void printv(const vector<T>& bag){
    for(int i=0;i<sz(bag);++i){
        if(i) cout<<' ';
        cout<<bag[i];
    }
}
template<typename T>
void print2d(const vector<vector<T>>& grid){
    for(const auto& row:grid){
        printv(row);
        cout<<'\n';
    }
}
void solve(){
    int n,q;
    cin>>n>>q;
    vll a(n+1),bit(n+1);
    for(int u=1;u<=n;++u) cin>>a[u];
    vvi g(n+1);
    for(int i=1;i<n;++i){
        int u,v;
        cin>>u>>v;
        g[u].pb(v);
        g[v].pb(u);
    }

    vi tin(n+1),tout(n+1);
    vpii st;
    st.reserve(n);
    st.pb({1,0});
    int timer=0;
    while(!st.empty()){
        auto [u,p]=st.back();
        st.pop_back();
        if(u<0){
            tout[-u]=timer;
            continue;
        }
        tin[u]=++timer;
        bit[timer]=a[u];
        st.pb({-u,0}); // Exit event.
        for(int v:g[u]){
            if(v!=p) st.pb({v,u});
        }
    }

    for(int i=1;i<=n;++i){
        int j=i+(i&-i);
        if(j<=n) bit[j]+=bit[i];
    }
    auto pref=[&](int i){
        ll sum=0;
        for(;i>0;i-=i&-i) sum+=bit[i];
        return sum;
    };
    while(q--){
        int type,u;
        cin>>type>>u;
        if(type==1){
            ll x;
            cin>>x;
            ll delta=x-a[u];
            a[u]=x;
            for(int i=tin[u];i<=n;i+=i&-i) bit[i]+=delta;
        }else{
            cout<<pref(tout[u])-pref(tin[u]-1)<<'\n';
        }
    }
}
int main(){
    fastio();
    solve();
    return 0;
}