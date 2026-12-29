// Adversarial second implementation: transpose of census.cpp.
// Columns are now the 3-exponent b (increasing); antichain => 2-exponent a
// strictly decreasing. dp[a] = sums, last part having 2-exponent a.
// Recomputes a(n) for n<=N (default 1e6) and compares with data/a401291.txt.
#include <bits/stdc++.h>
using namespace std;
int main(int argc,char**argv){
 int N=argc>1?atoi(argv[1]):1000000; int W=(N+64)/64;
 vector<int> smooth;
 for(long long p3=1;p3<=N;p3*=3) for(long long v=p3;v<=N;v*=2) smooth.push_back((int)v);
 sort(smooth.begin(),smooth.end());
 vector<int> ans(N+1,0); int remaining=N;
 for(int mi=(int)smooth.size()-1;mi>=0&&remaining>0;mi--){
  int m=smooth[mi]; struct Part{int a,b,v;}; vector<Part> parts; int AMAX=0;
  for(long long p3=1,b=0;p3<=N;p3*=3,b++) for(long long v=p3,a=0;v<=N;v*=2,a++)
    if(v>=m){parts.push_back({(int)a,(int)b,(int)v}); AMAX=max(AMAX,(int)a);}
  int B=AMAX+2;
  vector<vector<uint64_t>> dp(B,vector<uint64_t>(W,0)),ndp; dp[B-1][0]=1;
  int bmax=0; for(auto&p:parts)bmax=max(bmax,p.b);
  for(int b=0;b<=bmax;b++){
   vector<vector<uint64_t>> suf(B,vector<uint64_t>(W,0));
   for(int a=B-2;a>=0;a--) for(int w=0;w<W;w++) suf[a][w]=suf[a+1][w]|dp[a+1][w];
   ndp=dp;
   for(auto&p:parts) if(p.b==b){int ws=p.v/64,bs=p.v%64;
     for(int w=W-1;w>=0;w--){uint64_t sh=0; if(w-ws>=0){sh=suf[p.a][w-ws]<<bs; if(bs&&w-ws-1>=0)sh|=suf[p.a][w-ws-1]>>(64-bs);} ndp[p.a][w]|=sh;}}
   dp.swap(ndp);
  }
  vector<uint64_t> reach(W,0);
  for(int a=0;a<B;a++)for(int w=0;w<W;w++)reach[w]|=dp[a][w];
  for(int n=1;n<=N;n++) if(!ans[n]&&(reach[n/64]>>(n%64)&1)){ans[n]=m;remaining--;}
 }
 if(remaining){printf("UNASSIGNED %d\n",remaining);return 1;}
 FILE*f=fopen("data/a401291.txt","r"); if(!f){perror("data");return 1;}
 long long sum=0; int bad=0;
 for(int n=1;n<=N;n++){int nn,v; if(fscanf(f,"%d %d",&nn,&v)!=2||nn!=n||v!=ans[n]){bad++; if(bad<5)printf("mismatch n=%d file=%d verify2=%d\n",n,v,ans[n]);} sum+=ans[n];}
 fclose(f);
 printf("verify2 N=%d sum=%lld mismatches=%d a(N)=%d\n",N,sum,bad,ans[N]);
 return bad?1:0;
}
