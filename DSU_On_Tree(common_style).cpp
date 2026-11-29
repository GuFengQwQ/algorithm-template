#include<bits/stdc++.h>
using namespace std;
#define int long long
const int M=2e5+5;


vector<int> *vec[M];
int siz[M],son[M],col[M],cnt[M];
vector<vector<int>> mp(M);

void dfs1(int u,int from)
{
    siz[u]=1;
    for(auto p:mp[u])
    {
        if(p==from) continue;
        dfs1(p,u);
        siz[u]+=siz[p];
    }
}

void dfs2(int u,int from,int keep)
{
    int mx=-1,mxchild=-1;
    for(auto p:mp[u])
    {
        if(p==from) continue;
        if(siz[p]>mx)
        {
            mx=siz[p];
            mxchild=p;
        }
    }
    for(auto p:mp[u]) if(p!=from&&p!=mxchild) dfs2(p,u,0);
    if(mxchild!=-1) dfs2(mxchild,u,1),vec[u]=vec[mxchild];
    else vec[u]=new vector<int>();
    vec[u]->push_back(u);
    cnt[col[u]]++;
    for(auto p:mp[u])
    {
        if(p==from||p==mxchild) continue;
        for(auto q:*vec[p])
        {
            cnt[col[q]]++;
            vec[u]->push_back(q);
        }
    }
    if(!keep)
    {
        for(auto p:*vec[u])
        {
            cnt[col[p]]--;
        }
    }
}

void solve()
{

}

signed main(void)
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    int T;cin >> T;
    while(T--) solve();
    return 0;
}