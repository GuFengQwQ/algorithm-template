#include<bits/stdc++.h>
using namespace std;
#define int long long
const int MAXN=1e5+5;

int n,m,tot;
int rt[MAXN],ls[MAXN<<5],rs[MAXN<<5],sum[MAXN<<5];
int a[MAXN],ind[MAXN],len;


int getid(int &x)
{
    return lower_bound(ind+1,ind+len+1,x)-ind;
}

int build(int l,int r)
{
    int root=++tot;
    if(l==r) return root;
    int mid=(l+r)/2;
    ls[root]=build(l,mid);
    rs[root]=build(mid+1,r);
    return root;
}

int update(int k,int l,int r,int root)
{
    int dir=++tot;
    ls[dir]=ls[root];
    rs[dir]=rs[root];
    sum[dir]=sum[root]+1;
    if(l==r) return dir;
    int mid=(l+r)/2;
    if(k<=mid)
    {
        ls[dir]=update(k,l,mid,ls[dir]);
    }else
    {
        rs[dir]=update(k,mid+1,r,rs[dir]);
    }
    return dir;
}

int query(int u,int v,int l,int r,int k)
{
    if(l==r) return l;
    int mid=(l+r)/2;
    int x=sum[ls[v]]-sum[ls[u]];
    if(k<=x)
    return query(ls[u],ls[v],l,mid,k);
    else
    return query(rs[u],rs[v],mid+1,r,k-x);
}


signed main(void)
{
    cin >> n >> m;
    auto init=[&]()
    {
        tot=0,len=0;
        for(int i=0;i<=n<<5;i++) rt[i]=ls[i]=rs[i]=sum[i]=0;
        for(int i=0;i<=n;i++) a[i]=ind[i]=0;
    };
    init();
    for(int i=1;i<=n;i++) cin >> a[i];
    memcpy(ind,a,sizeof ind);
    sort(ind+1,ind+n+1);
    len=unique(ind+1,ind+n+1)-ind-1;
    rt[0]=build(1,len);
    for(int i=1;i<=n;i++) rt[i]=update(getid(a[i]),1,len,rt[i-1]);
    int l,r,k;
    while(m--)
    {
        cin >> l >> r >> k;
        cout << ind[query(rt[l-1],rt[r],1,len,k)] << endl;
    }
}