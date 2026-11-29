#include<bits/stdc++.h>
using namespace std;
#define int long long

int gcd(int x,int y){
    if(!y) return x;
    return gcd(y,x%y);
}

int lcm(int x,int y){return x/gcd(x,y)*y;}

int Exgcd(int a,int b,int &x,int &y){
    if(!b){
        x=1,y=0;
        return a;
    }
    int gc=Exgcd(b,a%b,x,y),tmp=x;
    x=y;
    y=tmp-a/b*y;
    return gc;
}

pair<int,int> merge(int r1,int m1,int r2,int m2){
    int gc=gcd(m1,m2),lc=m1/gc*m2;if((r2-r1)%gc!=0) return make_pair(-1,-1);
    int x,y;Exgcd(m1,m2,x,y);
    return make_pair((r1+((r2-r1)/gc*(x*m1%lc))%lc+lc)%lc,lc);
}

pair<int,int> ExCRT(vector<int> a,vector<int> mod){
    int siz=a.size();
    for(int i=1;i<siz-1;i++){
        auto [p,q]=merge(a[i],mod[i],a[i+1],mod[i+1]);
        if(q==-1) return make_pair(-1,-1);
        a[i+1]=p,mod[i+1]=q;
    }
    return make_pair(a[siz-1],mod[siz-1]);
}

signed main(void)
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;cin >> n;
    vector<int> a(n+1),mod(n+1);
    for(int i=1;i<=n;i++) cin >> mod[i] >> a[i];
    cout << ExCRT(a,mod).first << endl;
}