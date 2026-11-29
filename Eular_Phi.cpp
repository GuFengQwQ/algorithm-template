#include<bits/stdc++.h>
using namespace std;
#define int long long
const int M=2e5+5;

int phi[M];
vector<int> notprime(M,0),prime;

int Eular_Phi(int n)//求单个数的欧拉函数值
{
    int ans=n;
    for(int i=2;i*i<=n;i++)
    {
        if(n%i==0)
        {
            ans=ans/i*(i-1);
            while(n%i==0) n/=i;
        }
    }
    if(n>1) ans=ans/n*(n-1);
    return ans;
}

void pre()//线性筛预处理欧拉函数
{
    phi[1]=1,notprime[1]=1;
    for(int i=2;i<M;i++)
    {
        if(!notprime[i])
        {
            prime.push_back(i);
            phi[i]=i-1;
        }
        for(int p:prime)
        {
            if(i*p>=M) break;
            notprime[i*p]=1;
            if(i%p==0)
            {
                phi[i*p]=phi[i]*p;
                break;
            }
            phi[i*p]=phi[i]*phi[p];
        }
    }
}

int main(void)
{

}