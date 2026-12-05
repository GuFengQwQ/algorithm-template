struct MinCostFlow{
    //define int long long
    using PII=pair<int,int>;
    const int INF=numeric_limits<int>::max();
    struct Edge{
        int v,c,f;
        Edge(int v,int c,int f):v(v),c(c),f(f){}
    };
    const int n;
    vector<Edge> e;
    vector<vector<int>> g;
    vector<int> h,dis;
    vector<int> pre;
    MinCostFlow(int n):n(n),g(n){};
    void add(int u,int v,int c,int f){
        g[u].push_back(e.size());
        e.emplace_back(v,c,f);
        g[v].push_back(e.size());
        e.emplace_back(u,0,-f);
    }
    bool dijkstra(int s,int t){
        dis.assign(n,INF);
        pre.assign(n,-1);
        priority_queue<PII,vector<PII>,greater<PII>> que;
        dis[s]=0;
        que.emplace(0,s);
        while(!que.empty()){
            auto [d,u]=que.top();
            que.pop();
            if(dis[u]<d) continue;
            for(int i:g[u]){
                auto [v,c,f]=e[i];
                if(c>0&&dis[v]>d+h[u]-h[v]+f){
                    dis[v]=d+h[u]-h[v]+f;
                    pre[v]=i;
                    que.emplace(dis[v],v);
                }
            }
        }
        return dis[t]!=INF;
    }
    pair<int,int> flow(int s,int t){
        int flow=0;
        int cost=0;
        h.assign(n,0);
        while(dijkstra(s,t)){
            for(int i=0;i<n;i++){
                if(dis[i]<INF) h[i]+=dis[i];
            }
            int aug=numeric_limits<int>::max();
            for(int i=t;i!=s;i=e[pre[i]^1].v){
                aug=min(aug,e[pre[i]].c);
            }
            for(int i=t;i!=s;i=e[pre[i]^1].v){
                e[pre[i]].c-=aug;
                e[pre[i]^1].c+=aug;
            }
            flow+=aug;
            cost+=aug*h[t];
        }
        return {flow,cost};
    }
};