#include<bits/stdc++.h>
using namespace std;
#define int long long
const int M=2e5+5;

int n,q;
vector<int> a(M);

//维护区间最大值的线段树
class {
    public:
    int v[M<<2];//记录当前区间的值

    int l[M<<2],r[M<<2];//记录当前区间的左右端点

    int lazy[M<<2];//存储懒标记 要注意的是该区间打上懒标记时该区间的值已经被修改好了

    void pushup(int p)//合并子区间
    {
        v[p]=max(v[p<<1],v[p<<1|1]);
    }
    void pushdown(int p)//下传懒标记
    {
        if(lazy[p])
        {
            lazy[p<<1]+=lazy[p];
            lazy[p<<1|1]+=lazy[p];
            v[p<<1]+=lazy[p];
            v[p<<1|1]+=lazy[p];
            lazy[p]=0;
        }
    }
    void build(int p,int L,int R)//建树
    {
        l[p]=L,r[p]=R;
        lazy[p]=0;
        if(L==R)
        {
            v[p]=a[L];
            return;
        }
        int mid=l[p]+r[p]>>1;
        build(p<<1,L,mid);
        build(p<<1|1,mid+1,R);
        pushup(p);//合并子区间
    }
    int query(int p,int L,int R){//区间查询
        pushdown(p);
        if(l[p]>=L&&r[p]<=R){//如果当前节点代表的区间包含在查询的区间内，直接返回节点存储的值
            return v[p];
        }
        int mid=l[p]+r[p]>>1;
        //左儿子:p<<1,[L,mid],右儿子:p<<1|1,[mid+1,R]
        if(mid<L) return query(p<<1|1,L,R);//左儿子的区间在查询的区间之外，则只查询右儿子
        else if(mid>=R) return query(p<<1,L,R);//右儿子的区间在查询的区间之外，则只查询左儿子
        else return max(query(p<<1,L,R),query(p<<1|1,L,R));//左右儿子的区间都有一部分包含在查询的区间以内，都查询
    }
    void Modify(int p,int L,int R,int va){//区间修改,将区间[L,R]增加va
        pushdown(p);
        if(l[p]>=L&&r[p]<=R){
            v[p]+=va;//修改当前区间
            lazy[p]+=va;//添加懒标记
            return;
        }
        //逻辑和query差不多就不再赘述
        int mid=l[p]+r[p]>>1;
        if(mid<L) Modify(p<<1|1,L,R,va);
        else if(mid>=R) Modify(p<<1,L,R,va);
        else Modify(p<<1,L,R,va),Modify(p<<1|1,L,R,va);
        pushup(p);//合并子区间
        return;
    }
    void Modify(int p,int x,int va){//单点修改,将x改为v(对于单点和区间修改显然要增加，减少，修改都是可以的，这里只是写两个演示)
        pushdown(p);
        if(l[p]==r[p]){
            v[p]=va;
            return;
        }
        int mid=l[p]+r[p]>>1;
        if(x<=mid) Modify(p<<1,x,va);//x在左半区间
        else Modify(p<<1|1,x,va);//x在右半区间
        pushup(p);//合并子区间
    }
}T;

void solve()
{
    cin >> n >> q;
    for(int i=1;i<=n;i++) cin >> a[i];
    T.build(1,1,n);
    while(q--)
    {
        int op;cin >> op;
        if(op==0)
        {
            int l,r;
            cin >> l >> r;
            cout << T.query(1,l,r) << endl;
        }else if(op==1)
        {
            int l,r,v;
            cin >> l >> r >> v;
            T.Modify(1,l,r,v);
        }else
        {
            int x,v;
            cin >> x >> v;
            T.Modify(1,x,v);
        }
    }
}

signed main(void)
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    int T;cin >> T;
    while(T--) solve();
    return 0;
}