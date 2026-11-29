#include<bits/stdc++.h>
using namespace std;
#define int long long
const int M=2e5+5;

mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

class{
    public:
    int root,tot,pri[M],v[M],siz[M],lazy[M],son[M][2];
    void init(int n){
        root=tot=0;
        for(int i=0;i<=n;i++) pri[i]=v[i]=siz[i]=lazy[i]=son[i][0]=son[i][1]=0;
    }
    int newnode(int x){
        tot++;
        pri[tot]=rng(),v[tot]=x,siz[tot]=1;
        return tot;
    }
    void apply(int p){
        if(!p) return;
        swap(son[p][0],son[p][1]),lazy[p]^=1;
    }
    void pushdown(int p){
        if(!p) return;
        if(lazy[p]){
            apply(son[p][0]),apply(son[p][1]);
            lazy[p]=0;
        }
    }
    void pushup(int p){
        siz[p]=siz[son[p][0]]+siz[son[p][1]]+1;
    }
    int merge(int rt1,int rt2){
        if(!rt1||!rt2) return rt1+rt2;
        pushdown(rt1),pushdown(rt2);
        if(pri[rt1]<pri[rt2]){
            son[rt1][1]=merge(son[rt1][1],rt2);
            pushup(rt1);
            return rt1;
        }else{
            son[rt2][0]=merge(rt1,son[rt2][0]);
            pushup(rt2);
            return rt2;
        }
    }
    void split(int p,int k,int &rt1,int &rt2){//按值分裂
        if(!p){
            rt1=rt2=0;
            return;
        }
        pushdown(p);
        if(v[p]<=k){
            rt1=p;
            split(son[p][1],k,son[p][1],rt2);
        }else{
            rt2=p;
            split(son[p][0],k,rt1,son[p][0]);
        }
        pushup(p);
    }
    void _split(int p,int k,int &rt1,int &rt2){
        if(!p){
            rt1=rt2=0;
            return;
        }
        pushdown(p);
        if(siz[son[p][0]]<k){
            rt1=p;
            _split(son[p][1],k-siz[son[p][0]]-1,son[p][1],rt2);
        }else{
            rt2=p;
            _split(son[p][0],k,rt1,son[p][0]);
        }
        pushup(p);
    }
    void ins(int x){//现在是按值插入
        int rt1,rt2;
        split(root,x,rt1,rt2);
        root=merge(merge(rt1,newnode(x)),rt2);
    }
    void del(int x){
        int a,b,c;
        split(root,x,a,c);
        split(a,x-1,a,b);
        b=merge(son[b][0],son[b][1]);
        root=merge(merge(a,b),c);
    }
    int kth(int p,int k){
        while(p){
            pushdown(p);
            if(k<=siz[son[p][0]]) p=son[p][0];
            else if(k==siz[son[p][0]]+1) return p;
            else k-=siz[son[p][0]]+1,p=son[p][1];
        }
        return 0;
    }
    int rnk(int x){
        int a,b,ans;
        split(root,x-1,a,b);
        ans=siz[a]+1;
        root=merge(a,b);
        return ans;
    }
}T;

signed main(void)
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;cin >> n;
    vector<int> a(n+1);for(int i=1;i<=n;i++) cin >> a[i];
    for(int i=1;i<=n;i++) T.ins(a[i]);
}