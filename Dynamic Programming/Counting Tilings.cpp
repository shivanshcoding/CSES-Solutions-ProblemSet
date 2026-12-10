// owner: Shivansh Rana (algoslayer)
#include <bits/stdc++.h>
using namespace std;

using ll=long long; using ull=unsigned long long; using ld=long double; using i128=__int128;
using pii=pair<int,int>; using pll=pair<ll,ll>;
using vi=vector<int>; using vl=vector<ll>; using vb=vector<bool>; using vs=vector<string>;
using vvi=vector<vi>; using vvl=vector<vl>; using vpii=vector<pii>; using vpll=vector<pll>;
template<class T> using minpq=priority_queue<T,vector<T>,greater<T>>;
template<class T> using maxpq=priority_queue<T>;

#define fastio() do{ios::sync_with_stdio(false);cin.tie(nullptr);}while(false)
#define all(x) (x).begin(),(x).end()
#define rall(x) (x).rbegin(),(x).rend()
#define sz(x) ((int)(x).size())
#define pb push_back
#define eb emplace_back
#define fi first
#define se second
#define rep(i,a,b) for(int i=(a);i<(b);++i)
#define per(i,a,b) for(int i=(b)-1;i>=(a);--i)
#define each(x,v) for(auto&x:(v))
#define YES cout<<"YES\n"
#define NO cout<<"NO\n"

constexpr int MOD=1'000'000'007, MOD9=998'244'353;
constexpr int IINF=0x3f3f3f3f; constexpr ll LINF=0x3f3f3f3f3f3f3f3fLL;
const int dx[]={1,0,-1,0,1,1,-1,-1}, dy[]={0,1,0,-1,1,-1,1,-1};

template<class T>bool ckmin(T&a,const T&b){return b<a?a=b,1:0;}
template<class T>bool ckmax(T&a,const T&b){return a<b?a=b,1:0;}
template<class... T>void read(T&... x){(cin>>...>>x);}
template<class T>istream&operator>>(istream&is,vector<T>&v){for(auto&x:v)is>>x;return is;}
template<class A,class B>istream&operator>>(istream&is,pair<A,B>&p){return is>>p.fi>>p.se;}
template<class A,class B>ostream&operator<<(ostream&os,const pair<A,B>&p){return os<<p.fi<<' '<<p.se;}
template<class T>ostream&operator<<(ostream&os,const vector<T>&v){for(int i=0;i<sz(v);++i)os<<(i?" ":"")<<v[i];return os;}
ll cdiv(ll a,ll b){return a/b+((a^b)>0&&a%b);}
ll fdiv(ll a,ll b){return a/b-((a^b)<0&&a%b);}
ll mpow(ll b,ll e,ll m=MOD){ll r=1%m;b%=m;if(b<0)b+=m;for(;e;e>>=1,b=b*b%m)if(e&1)r=r*b%m;return r;}
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
struct custom_hash{
    static ull sm(ull x){x+=0x9e3779b97f4a7c15ULL;x=(x^(x>>30))*0xbf58476d1ce4e5b9ULL;x=(x^(x>>27))*0x94d049bb133111ebULL;return x^(x>>31);}
    size_t operator()(ull x)const{static const ull R=chrono::steady_clock::now().time_since_epoch().count();return sm(x+R);}
};
#ifdef LOCAL
#define dbg(...) cerr<<"["<<#__VA_ARGS__<<"] =",[](auto&&...a){((cerr<<' '<<a),...);cerr<<'\n';}(__VA_ARGS__)
#else
#define dbg(...) 42
#endif

void solve(){
    int n,m; read(n, m);
    int lim=1<<n;
    vi f(lim),nx(lim);
    f[0]=1;
    rep(c,0,m) rep(r,0,n){
        fill(all(nx),0);
        int bit=1<<r, nbit=1<<(r+1);
        rep(msk,0,lim){
            int w=f[msk];
            if(!w) continue;
            if(msk&bit){
                int&d=nx[msk^bit];
                d+=w; if(d>=MOD) d-=MOD;
            }else{
                int&h=nx[msk|bit];
                h+=w; if(h>=MOD) h-=MOD;
                if(r+1<n&&!(msk&nbit)){
                    int&v=nx[msk|nbit];
                    v+=w; if(v>=MOD) v-=MOD;
                }
            }
        }
        swap(f,nx);
    }
    cout<<f[0]<<'\n';
}

int main(){
    fastio();
    int tc=1;
    while(tc--) solve();
    return 0;
}