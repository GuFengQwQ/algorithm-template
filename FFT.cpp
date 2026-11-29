#define _USE_MATH_DEFINES
#include<bits/stdc++.h>
using namespace std;
#define int long long
//#define double long double
const int M=(1LL<<21)+1;
const int MOD=998244353;

using Comp = std::complex<double>;

int rev[M];

void init(int n){
    for(int i=0;i<n;i++){
        rev[i]=rev[i>>1]>>1;
        if(i&1) rev[i]|=n>>1;
    }
}

//rev=1,FFT,rev=-1,IFFT
void FFT(vector<Comp>& F,int n,int inverse)
{
    for(int i=0;i<n;i++) if(i<rev[i]) swap(F[i],F[rev[i]]);
    for(int len=2;len<=n;len<<=1){
        Comp step(cosl(2*M_PI/len),sinl(2*M_PI*inverse/len));
        for(int i=0;i<n;i+=len){
            Comp cur(1,0);
            for(int j=i;j<i+len/2;j++){
                Comp e=F[j],o=F[j+len/2]*cur;
                F[j]=e+o,F[j+len/2]=e-o;
                cur*=step;
            }
        }
    }
    if(inverse==-1) for(int i=0;i<n;i++) F[i]/=n;
}

void solve()
{
    int n,m;cin >> n >> m;
    int t=1;
    while(t<n+m+1) t<<=1;
    vector<Comp> a(t,0),b(t,0);
    for(int i=0;i<=n;i++) cin >> a[i];
    for(int i=0;i<=m;i++) cin >> b[i];
    init(t);//别忘了
    FFT(a,t,1),FFT(b,t,1);
    for(int i=0;i<t;i++) a[i]=a[i]*b[i];
    FFT(a,t,-1);
    for(int i=0;i<=n+m;i++) cout << (int)(a[i].real()+0.5) << " \n"[i==n+m];
}

signed main(void)
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    int T=1;
    while(T--) solve();
    return 0;
}