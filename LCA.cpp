#include<bits/stdc++.h>
using namespace std;
#define int long long

mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

void solve()
{
    int n;cin >> n;
    int u,v;
    vector<vector<int>> mp(n+1),fa(n+1,vector<int>(22,0));
    vector<int> dep(n+1);
    dep[1]=1;
    for(int i=1;i<n;i++)
    {
        cin >> u >> v;
        mp[u].push_back(v);
        mp[v].push_back(u);
    }
    auto dfs=[&](auto &self,int u,int from)->void
    {
        for(int i=0;fa[u][i];i++) fa[u][i+1]=fa[fa[u][i]][i];dep[u]=dep[fa[u][0]]+1;
        for(auto p:mp[u])
        {
            if(p==from) continue;
            fa[p][0]=u;
            self(self,p,u);
        }
    };
    auto lca=[&](int u,int v)
    {
        if(dep[u]<dep[v]) swap(u,v);for(int d=dep[u]-dep[v],i=0;d;d>>=1,i++) if(d&1) u=fa[u][i];
        if(u==v) return u;for(int i=21;i>=0;i--) if(fa[u][i]!=fa[v][i]) u=fa[u][i],v=fa[v][i];
        return fa[u][0];
    };
}

signed main(void)
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    int T;cin >> T;
    while(T--) solve();
    return 0;
}