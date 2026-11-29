#include<bits/stdc++.h>
using namespace std;
#define int long long

const int M=1e5+5;

int n;
vector<int> a(M);

class{
    public:
    int v[M],son[M][2],fa[M];
    int rev[M],add[M],vadd[M],dlt[M];
    int sum[M],vsum[M],siz[M],vsiz[M],sizt[M];//辅助树子树和，虚子树和，辅助树子树siz，虚子树siz，辅助树子树虚子树siz和
    void init(){
        for(int i=0;i<=n;i++){
            v[i]=son[i][0]=son[i][1]=fa[i]=0;
            rev[i]=add[i]=vadd[i]=dlt[i]=0;
            sum[i]=vsum[i]=siz[i]=vsiz[i]=sizt[i]=0;
        }
    }
    void apply_rev(int p){
        if(!p) return;
        swap(son[p][0],son[p][1]);
        rev[p]^=1;
    }
    void apply_add(int p,int val){
        if(!p) return;
        v[p]+=val,sum[p]+=siz[p]*val;
        add[p]+=val;
    }
    void apply_vadd(int p,int val){
        if(!p) return;
        dlt[p]+=val,sum[p]+=sizt[p]*val;
        vadd[p]+=val;
    }
    void pushup(int p){
        sum[p]=sum[son[p][0]]+sum[son[p][1]]+vsum[p]+v[p]+vsiz[p]*dlt[p];
        siz[p]=siz[son[p][0]]+siz[son[p][1]]+1;
        sizt[p]=sizt[son[p][0]]+sizt[son[p][1]]+vsiz[p];
    }
    void pushdown(int p){
        if(rev[p]){
            apply_rev(son[p][0]),apply_rev(son[p][1]);
            rev[p]=0;
        }
        if(add[p]){
            apply_add(son[p][0],add[p]),apply_add(son[p][1],add[p]);
            add[p]=0;
        }
        if(vadd[p]){
            apply_vadd(son[p][0],vadd[p]),apply_vadd(son[p][1],vadd[p]);
            vadd[p]=0;
        }
    }
    int dir(int p){return son[fa[p]][1]==p;}
    int isroot(int p){return son[fa[p]][0]!=p&&son[fa[p]][1]!=p;}
    void rotate(int x){
        int y=fa[x],z=fa[y],k=dir(x);
        if(!isroot(y)) son[z][dir(y)]=x;
        son[y][k]=son[x][k^1],fa[son[x][k^1]]=y,son[x][k^1]=y;
        fa[x]=z,fa[y]=x;pushup(y),pushup(x);
    }
    void update(int p){
        if(!isroot(p)) update(fa[p]);
        pushdown(p);
    }
    void splay(int p){
        update(p);
        while(!isroot(p)){
            if(!isroot(fa[p])) rotate(dir(fa[p])==dir(p)?fa[p]:p);
            rotate(p);
        }
    }
    void del(int u,int v){//从u虚子树中删除
        if(!v) return;
        vsiz[u]-=siz[v]+sizt[v];
        vsum[u]-=sum[v];
        apply_add(v,dlt[u]),apply_vadd(v,dlt[u]);
    }
    void ins(int u,int v){//加入u虚子树
        if(!v) return;
        apply_add(v,-dlt[u]),apply_vadd(v,-dlt[u]);
        vsiz[u]+=siz[v]+sizt[v];
        vsum[u]+=sum[v];
    }
    int access(int p){
        int pre=0;
        while(p){
            splay(p),ins(p,son[p][1]),del(p,pre),son[p][1]=pre,pushup(p);
            pre=p,p=fa[p];
        }
        return pre;
    }
    void makeroot(int p){access(p),splay(p),apply_rev(p);}
    int find(int p){
        access(p),splay(p);
        while(son[p][0]) pushdown(p),p=son[p][0];
        splay(p);return p;
    }
    void split(int u,int v){makeroot(u),access(v),splay(v);}
    void link(int u,int v){
        makeroot(u);
        if(find(v)!=u){
            access(v),splay(v);
            fa[u]=v,ins(v,u),pushup(v);
        }
    }
    void cut(int u,int v){
        split(u,v);
        if(son[v][0]==u&&fa[u]==v&&!son[u][1]){son[v][0]=fa[u]=0,pushup(v);}
    }
    void subtree_add(int rt,int u,int val){
        split(rt,u);
        v[u]+=val,dlt[u]+=val,sum[u]+=(vsiz[u]+1)*val;
    }
    int query(int rt,int u){
        split(rt,u);
        return vsum[u]+v[u]+vsiz[u]*dlt[u];
    }
}LCT;

void solve()
{

}

signed main(void)
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    int T=1;cin >> T;
    while(T--) solve();
    return 0;
}