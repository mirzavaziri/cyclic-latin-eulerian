#include <bits/stdc++.h>
using namespace std;int n;int m[20];
bool dfs(int v,unsigned used,int k){if(k==n)return true;for(int d=1;d<n;d++)if(m[d]){int w=(v+d)%n;if(used>>w&1)continue;m[d]--;bool r=dfs(w,used|1u<<w,k+1);m[d]++;if(r)return true;}return false;}
int main(int argc,char**argv){for(n=3;n<=16;n++){int h=(n-1)/2,t=1;for(int i=0;i<h;i++)t*=3;int Z=0,R=0;for(int x=0;x<t;x++){memset(m,0,sizeof m);int y=x;for(int l=1;l<=h;l++){int e=y%3-1;y/=3;m[l]=1+e;m[n-l]=1-e;}if(n%2==0)m[n/2]=1;int s=0;for(int d=1;d<n;d++)s+=d*m[d];if(s%n==0){Z++;continue;}R+=dfs(0,1,1);}printf("n=%d total %d Z=%d real %d\n",n,t,Z,R);fflush(stdout);}
// Williams order signs
for(n=5;n<=13;n+=2){int c=0;for(int x=0;x<1<<(n-1);x++){unsigned u=1;int v=0;bool ok=true;for(int j=1;j<n&&ok;j++){v=((v+((x>>(j-1)&1)?j:-j))%n+n)%n;if(u>>v&1)ok=false;u|=1u<<v;}c+=ok;}printf("williams %d: %d\n",n,c);}
// multisets of size k, nonzero sum, no ordering with distinct nonzero partial sums
for(n=5;n<=(argc>1?atoi(argv[1]):9);n++){printf("n=%d bad sizes:",n);for(int k=3;k<n;k++){bool bad=false;function<void(int,int,int)>g=[&](int d,int left,int s){if(bad)return;if(d==n){if(left||s%n==0)return;function<bool(int,unsigned,int)>f=[&](int v,unsigned u,int r){if(!r)return true;for(int e=1;e<n;e++)if(m[e]){int w=(v+e)%n;if(u>>w&1)continue;m[e]--;bool q=f(w,u|1u<<w,r-1);m[e]++;if(q)return true;}return false;};if(!f(0,1,k))bad=true;return;}for(int c=0;c<=left;c++){m[d]=c;g(d+1,left-c,s+c*d);}m[d]=0;};memset(m,0,sizeof m);g(1,k,0);printf(" %d:%d",k,bad);}puts("");}
}
