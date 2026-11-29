#include<bits/stdc++.h>
using namespace std;
#define int long long
const int M=1e6+7;

int notprime[M],mu[M];
vector<int> prime;

void solve()
{

}

signed main(void)
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    mu[1]=1;
    for(int i=2;i<M;i++)
    {
        if(!notprime[i]) prime.push_back(i),mu[i]=-1;
        for(auto p:prime)
        {
            if(i*p>=M) break;
            notprime[i*p]=1;
            if(i%p==0)
            {
                mu[i*p]=0;
                break;
            }
            mu[i*p]=-mu[i];
        }
    }
}