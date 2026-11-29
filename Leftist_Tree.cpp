#include<bits/stdc++.h>
using namespace std;
#define int long long

const int M=2e5+5;

class{
    public:
    int tot;
    int v[M],ls[M],rs[M],fa[M],dist[M],rt[M];
    void init(int n){
        tot=0;
        for(int i=0;i<=n;i++) v[i]=ls[i]=rs[i]=rt[i]=dist[i]=0;
    }
    int merge(int x,int y){
        if(!x||!y) return x+y;
        if(v[x]<v[y]) swap(x,y);
        rs[x]=merge(rs[x],y);
        if(dist[rs[x]]>dist[ls[x]]) swap(ls[x],rs[x]);
        dist[x]=dist[rs[x]]+1;
        return x;
    }
    void join(int x,int y){
        rt[y]=merge(rt[x],rt[y]);
        rt[x]=0;
    }
    int top(int x){return v[rt[x]];}
    void pop(int x){rt[x]=merge(ls[rt[x]],rs[rt[x]]);}
    void ins(int x,int val){
        tot++;
        v[tot]=val,ls[tot]=rs[tot]=dist[tot]=0;
        rt[x]=merge(rt[x],tot);
    }
    bool empty(int x){return rt[x]==0;}
}T;

void solve()
{
    
}

signed main(void)
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    solve();
    return 0;
}