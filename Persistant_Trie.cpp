#include<bits/stdc++.h>
using namespace std;
#define int long long
const int M=6e5+5;

class {
    public:
    int v[M*25][2]={0},root[M]={0},val[M*25]={0};
    int cnt=0;
    void insert(int x,int id)
    {
        root[id]=++cnt;
        int t1=root[id],t2=(id==0?0:root[id-1]);
        for(int i=24;i>=0;i--)
        {
            int cur=x>>i&1;
            v[t1][!cur]=v[t2][!cur],v[t1][cur]=++cnt;
            t1=v[t1][cur],t2=v[t2][cur];
            val[t1]=val[t2]+1;
        }
    }
    int query(int r,int l,int x)
    {
        int res=0;
        int t1=root[r],t2=(l<0?0:root[l]);
        for(int i=24;i>=0;i--)
        {
            int cur=(x>>i&1)^1;
            if(val[v[t1][cur]]-val[v[t2][cur]]<=0) cur=!cur;
            res|=cur<<i;
            t1=v[t1][cur],t2=v[t2][cur];
        }
        return x^res;
    }
}Trie;

void solve()
{
    
}

signed main(void)
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    int T=1;
    while(T--) solve();
    return 0;
}