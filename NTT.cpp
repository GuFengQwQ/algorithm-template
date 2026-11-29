#include<bits/stdc++.h>
using namespace std;
#define int long long
const int M=(1LL<<21)+1;
const int MOD=998244353;
const int MOD1=1004535809;
const int MOD2=469762049;

int rev[M];

void init(int n){
    for(int i=0;i<n;i++){
        rev[i]=rev[i>>1]>>1;
        if(i&1) rev[i]|=n>>1;
    }
}

int qpow(int a,int b,int mod=MOD){
    int res=1;
    while(b){
        if(b&1) res=res*a%mod;
        a=a*a%mod;
        b>>=1;
    }
    return res;
}

int inv(int x){return qpow(x,MOD-2,MOD);}

void NTT(vector<int>& F,int n,int inverse){//1,NTT,-1,INTT
    int g=3,invg=inv(g);
    for(int i=0;i<n;i++) if(i<rev[i]) swap(F[i],F[rev[i]]);
    for(int len=2;len<=n;len<<=1){
        int step=qpow(inverse==1?g:invg,(MOD-1)/len,MOD);
        for(int i=0;i<n;i+=len){
            int cur=1;
            for(int j=i;j<i+len/2;j++){
                int e=F[j],o=F[j+len/2]*cur%MOD;
                F[j]=(e+o)%MOD,F[j+len/2]=(e-o+MOD)%MOD;
                cur=cur*step%MOD;
            }
        }
    }
    if(inverse==-1){
        int invn=inv(n);
        for(int i=0;i<n;i++) F[i]=F[i]*invn%MOD;
    }
}

vector<int> polymul(vector<int> a,vector<int> b){
    int n=a.size()+b.size()-1;
    int t=1;
    while(t<n) t<<=1;
    while(a.size()<t) a.push_back(0);
    while(b.size()<t) b.push_back(0);
    init(t);
    NTT(a,t,1);
    NTT(b,t,1);
    vector<int> res(t);
    for(int i=0;i<t;i++) res[i]=a[i]*b[i]%MOD;
    NTT(res,t,-1);
    return res;
}

void solve()
{
    int n,m;cin >> n >> m;//代表n次和m次，而不是数组长度为n
    int t=1;
    while(t<n+m+1) t<<=1;
    vector<int> a(t),b(t);
    for(int i=0;i<=n;i++) cin >> a[i];
    for(int i=0;i<=m;i++) cin >> b[i];
    init(t);//别忘了
    NTT(a,t,1),NTT(b,t,1);
    for(int i=0;i<t;i++) a[i]=a[i]*b[i]%MOD;
    NTT(a,t,-1);
    for(int i=0;i<=n+m;i++) cout << a[i] << " \n"[i==n+m];
}

signed main(void)
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    int T=1;
    while(T--) solve();
    return 0;
}