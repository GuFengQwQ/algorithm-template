#include<bits/stdc++.h>
using namespace std;
#define int long long

int Exgcd(int a,int b,int &x,int &y){
    if(!b){
        x=1,y=0;
        return a;
    }
    int gc=Exgcd(b,a%b,x,y);
    int tmp=x;
    x=y;
    y=tmp-(a/b)*y;
    return gc;
}

int CRT(int k,vector<int>& a,vector<int>& mod){
    int n=1,ans=0;
    for(int i=1;i<=k;i++) n*=mod[i];
    for(int i=1;i<=k;i++){
        int m=n/mod[i],x,y;
        Exgcd(m,mod[i],x,y);
        ans=(ans+a[i]*m*x)%n;
    }
    return ans;
}

void solve()
{
    int n;cin >> n;
    vector<int> a(n+1),mod(n+1);
    cout << CRT(n,a,mod) << endl;
}

signed main(void)
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    int T=1;cin >> T;
    while(T--) solve();
    return 0;
}