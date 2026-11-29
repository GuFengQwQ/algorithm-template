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

void solve()
{
    int a,b,mod;
    int x,y;
    //求ax+by=gcd(a,b)的一组解(可能为负数)
    Exgcd(a,b,x,y);

    //求模mod下a的逆元，Exgcd调用后x为a的逆元(可能为负数)
    Exgcd(a,mod,x,y);
}

signed main(void){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int T=1;cin >> T;
    while(T--) solve();
    return 0;
}