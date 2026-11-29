#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=205,M=5005;
const int inf=0x3f3f3f3f;

int tot=1;
int from[N],flow[N];
int head[N],nxt[M<<1],to[M<<1],capacity[M<<1];//剩余容量

void add(int u,int v,int w){
    nxt[++tot]=head[u],head[u]=tot,to[tot]=v,capacity[tot]=w;
    nxt[++tot]=head[v],head[v]=tot,to[tot]=u,capacity[tot]=0;
}

int maxflow(int s,int t){
    int res=0;
    while(1)
    {
        queue<int> q;
        memset(flow,-1,sizeof(flow));
        flow[s]=1e18;q.push(s);
        while(q.size())
        {
            auto u=q.front();q.pop();
            for(int e=head[u];e;e=nxt[e])
            {
                int v=to[e];
                if(capacity[e]&&flow[v]==-1)
                {
                    flow[v]=min(flow[u],capacity[e]);
                    from[v]=e;q.push(v);
                }
            }
        }
        if(flow[t]==-1) return res;
        res+=flow[t];
        for(int u=t;u!=s;u=to[from[u]^1])
        {
            capacity[from[u]]-=flow[t];
            capacity[from[u]^1]+=flow[t];
        }
    }
}

void init(int n,int m){
    tot=1;
    for(int i=0;i<=n;i++) head[i]=0;
}

void solve()
{
    int n,m,s,t;cin >> n >> m >> s >> t;
    init(n,m);
    for(int i=1,u,v,w;i<=m;i++)
    {
        cin >> u >> v >> w;
        add(u,v,w);
    }
    cout << maxflow(s,t) << endl;
}

signed main(void)
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    solve();
    return 0;
}