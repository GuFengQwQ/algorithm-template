#include<bits/stdc++.h>
using namespace std;
#define int long long
const int M=2e5+5;

vector<int> NotPrime(M,0),Prime;

void pre()
{
    NotPrime[1]=1;
    for(int i=2;i<M;i++)
    {
        if(!NotPrime[i]) Prime.push_back(i);
        for(int p:Prime)
        {
            if(i*p>=M) break;
            NotPrime[p*i]=1;
            if(i%p==0) break;
        }
    }
}