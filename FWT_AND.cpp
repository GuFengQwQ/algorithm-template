#include<bits/stdc++.h>
using namespace std;
#define int long long
const int MOD=998244353;

int qpow(int a,int b,int mod=MOD){
    int res=1;
    while(b){
        if(b&1) res=res*a%mod;
        a=a*a%mod;
        b>>=1;
    }
    return res;
}

int inv(int x){return qpow(x,MOD-2,MOD);}

void FWT(vector<int>& a,bool inverse){//与卷积
    int n=a.size();
    for(int len=1;len<n;len<<=1)
    {
        for(int i=0;i<n;i+=len<<1)
        {
            for(int j=0;j<len;j++)
            {
                int u=a[i+j],v=a[i+j+len];
                if(!inverse){
                    a[i+j]=(u+v)%MOD;
                    a[i+j+len]=v;
                }else{
                    a[i+j]=(u-v+MOD)%MOD;
                    a[i+j+len]=v;
                }
            }
        }
    }
}

void FWT(vector<int>& a,bool inverse){//或卷积
    int n=a.size();
    for(int len=1;len<n;len<<=1)
    {
        for(int i=0;i<n;i+=len<<1)
        {
            for(int j=0;j<len;j++)
            {
                int u=a[i+j],v=a[i+j+len];
                if(!inverse){
                    a[i+j]=u;
                    a[i+j+len]=(u+v)%MOD;
                }else{
                    a[i+j]=u;
                    a[i+j+len]=(v-u+MOD)%MOD;
                }
            }
        }
    }
}

signed main(void)
{
    int n;cin >> n;//n必须是2的幂
    vector<int> a(n),b(n);
    for(int i=0;i<n;i++) cin >> a[i];
    for(int i=0;i<n;i++) cin >> b[i];
    FWT(a,0),FWT(b,0);
    for(int i=0;i<n;i++) a[i]=(a[i]*b[i])%MOD;
    FWT(a,1);
    for(int i=0;i<n;i++) cout << a[i] << " \n"[i==n-1];
}
