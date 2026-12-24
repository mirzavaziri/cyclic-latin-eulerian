// Complete enumeration of pi in S_n with pi(1)=0; all counts are multiplied by n (free Z_n action).
// Writes support sizes R_n, the rows T_n^c(m), and D_n on all balanced profiles.
// Usage: ./inventory NMAX   (NMAX <= 12)
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <unordered_map>
#include <map>
#include <vector>
using namespace std;
typedef uint64_t u64;
int n; unordered_map<u64,u64> D;            // profile packed with 4 bits per part
void rec(int v,unsigned used,int k,u64 prof){
  if(k==n){D[prof]++;return;}
  for(int w=1;w<n;w++) if(!(used>>w&1)){int d=(w-v+n)%n; rec(w,used|1u<<w,k+1,prof+(1ULL<<(4*(d-1))));}
}
int main(int c,char**a){
  int N=c>1?atoi(a[1]):10;
  FILE*r=fopen("../data/support_sizes.csv","w"),*t=fopen("../data/total_ascents.csv","w"),*b=fopen("../data/balanced_profiles.csv","w");
  fprintf(r,"n,R_n\n");fprintf(t,"n,m,T_n^c(m)\n");fprintf(b,"n,profile m_1..m_{n-1},sum mod n,D_n\n");
  for(n=1;n<=N;n++){
    D.clear();rec(0,1,1,0);u64 tot=0,f=1;for(int i=2;i<=n;i++)f*=i;
    map<int,u64>T;map<u64,u64>S(D.begin(),D.end());
    for(auto&x:S){int s=0;for(int d=1;d<n;d++)s+=d*((x.first>>(4*(d-1)))&15);T[n*(n-1)-s]+=n*x.second;tot+=n*x.second;}
    if(tot!=f){puts("ERROR");return 1;}
    fprintf(r,"%d,%zu\n",n,S.size());printf("n=%d R=%zu\n",n,S.size());fflush(stdout);
    for(int m=n-1;m<=(n-1)*(n-1);m++)fprintf(t,"%d,%d,%llu\n",n,m,(unsigned long long)T[m]);
    if(n>=5){int h=(n-1)/2,p=1;for(int i=0;i<h;i++)p*=3;
      for(int x=0;x<p;x++){vector<int>m(n,0);int y=x,s=0;for(int l=1;l<=h;l++){int e=y%3-1;y/=3;m[l]=1+e;m[n-l]=1-e;}if(n%2==0)m[n/2]=1;
        u64 q=0;fprintf(b,"%d,",n);for(int d=1;d<n;d++){q|=(u64)m[d]<<(4*(d-1));s+=d*m[d];fprintf(b,d<n-1?"%d ":"%d",m[d]);}
        auto it=S.find(q);fprintf(b,",%d,%llu\n",s%n,(unsigned long long)(it==S.end()?0:n*it->second));}}
  }
}
