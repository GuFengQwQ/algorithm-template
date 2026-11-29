#include<bits/stdc++.h>
using namespace std;
#define int long long
const int M=2e5+5;
const int N=26;
const int inf=1e18;

vector<int> sa(M),tmp(sa),rnk(sa),height(sa),cnt(sa);


class{
    public:
    int v[M<<2],l[M<<2],r[M<<2];
    void pushup(int p){v[p]=min(v[p<<1],v[p<<1|1]);}
    void build(int p,int L,int R){
        v[p]=inf,l[p]=L,r[p]=R;
        if(L==R){
            v[p]=height[L];
            return;
        }
        int mid=(L+R)>>1;
        build(p<<1,L,mid),build(p<<1|1,mid+1,R);
        pushup(p);
    }
    int query(int p,int L,int R){
        if(l[p]>=L&&r[p]<=R) return v[p];
        int mid=(l[p]+r[p])>>1;
        if(mid<L) return query(p<<1|1,L,R);
        else if(mid>=R) return query(p<<1,L,R);
        return min(query(p<<1,L,R),query(p<<1|1,L,R));
    }
}T;

signed main(void){
    int n;cin >> n;
    string s;cin >> s;s=" "+s;
    function<void()> getsa=[&](){
        if(n==1){
            sa[1]=rnk[1]=1;
            return;
        }
        for(int i=0;i<N;i++) cnt[i]=0;
        for(int i=1;i<=n;i++){
            cnt[s[i]-'a']++;
            rnk[i]=s[i]-'a'+1;
        }
        for(int i=1;i<N;i++) cnt[i]+=cnt[i-1];
        for(int i=n;i>=1;i--) sa[cnt[s[i]-'a']--]=i;
        for(int len=1;len<n;len<<=1){
            int p=0;
            //按照第二关键字排序
            for(int i=n-len+1;i<=n;i++) tmp[++p]=i;
            for(int i=1;i<=n;i++) if(sa[i]>len) tmp[++p]=sa[i]-len;
            //按照第一关键字排序
            for(int i=0;i<=max(N,n);i++) cnt[i]=0;
            for(int i=1;i<=n;i++) cnt[rnk[tmp[i]]]++;
            for(int i=1;i<=max(N,n);i++) cnt[i]+=cnt[i-1];
            for(int i=n;i>=1;i--) sa[cnt[rnk[tmp[i]]]--]=tmp[i];

            function<pair<int,int>(int)> getrnk=[&](int x){return make_pair(rnk[x],x+len<=n?rnk[x+len]:0);};
            p=0;
            for(int i=1;i<=n;i++) tmp[sa[i]]=getrnk(sa[i-1])==getrnk(sa[i])?p:++p;
            for(int i=1;i<=n;i++) rnk[i]=tmp[i];
            if(p==n) return;
        }
    };
    function<void()> getheight=[&](){
        int k=0;
        for(int i=1;i<=n;i++){
            if(rnk[i]==1) continue;
            if(k) k--;
            int j=sa[rnk[i]-1];
            while(j+k<=n&&i+k<=n&&s[j+k]==s[i+k]) k++;
            height[rnk[i]]=k;
        }
    };
    getsa();
    getheight();
    T.build(1,1,n);
    int q;cin >> q;
    while(q--){
        int u,v;
        cin >> u >> v;
        if(u==v){
            cout << n-u+1 << endl;
            continue;
        }
        if(rnk[u]>rnk[v]) swap(u,v);
        cout << T.query(1,rnk[u]+1,rnk[v]) << endl;
    }
}