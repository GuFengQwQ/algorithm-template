#include<bits/stdc++.h>
using namespace std;
#define int long long
const int M=2e5+5;

class {
    public:
    int belong[M],siz[M];
    void init(int n){
      for(int i=0;i<=n;i++) belong[i]=i,siz[i]=1;
    }
    int find(int x){return belong[x]==x?x:belong[x]=find(belong[x]);}
    void merge(int x,int y){
      int fx=find(x),fy=find(y);
      belong[fx]=fy;
      siz[fy]+=siz[fx];
    }
}DSU;