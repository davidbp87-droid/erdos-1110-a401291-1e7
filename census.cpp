// Exact A401291(n) for n<=N: max possible smallest part in a partition of n
// into 3-smooth parts 2^a 3^b, no part dividing another (antichain:
// a strictly increasing => b strictly decreasing).
// a(n) >= m iff n is a sum of antichain parts each >= m.
// For each 3-smooth m descending, bitset DP over a (columns):
// dp[b] = sums using processed columns, last chosen part having 3-exponent b
// (b = BMAX+1 sentinel = nothing chosen yet). Transition at column a with
// part 2^a 3^b (>= m): dp_new[b] |= (union_{b'>b} dp[b']) << part.
// First (largest) m reaching n is a(n). Checkpoint: prints each m with
// newly assigned count; table written to data/a401291.txt at end.
#include <bits/stdc++.h>
using namespace std;
int main(int argc,char**argv){
 int N = argc>1?atoi(argv[1]):1000000;
 int W = (N+64)/64;
 vector<int> smooth;
 for(long long p2=1;p2<=N;p2*=2) for(long long v=p2;v<=N;v*=3) smooth.push_back((int)v);
 sort(smooth.begin(),smooth.end());
 vector<int> ans(N+1,0); int remaining=N;
 vector<vector<uint64_t>> dp, ndp;
 for(int mi=(int)smooth.size()-1; mi>=0 && remaining>0; mi--){
   int m=smooth[mi];
   // parts >= m, grouped by a
   struct Part{int a,b,v;}; vector<Part> parts;
   int BMAX=0;
   for(long long p2=1,a=0;p2<=N;p2*=2,a++) for(long long v=p2,b=0;v<=N;v*=3,b++)
     if(v>=m){parts.push_back({(int)a,(int)b,(int)v}); BMAX=max(BMAX,(int)b);}
   int B=BMAX+2; // index B-1 sentinel
   dp.assign(B, vector<uint64_t>(W,0)); dp[B-1][0]=1;
   int amax=0; for(auto&p:parts)amax=max(amax,p.a);
   for(int a=0;a<=amax;a++){
     // suffix unions suf[b] = union_{b'>b} dp[b']
     vector<vector<uint64_t>> suf(B, vector<uint64_t>(W,0));
     for(int b=B-2;b>=0;b--) for(int w=0;w<W;w++) suf[b][w]=suf[b+1][w]|dp[b+1][w];
     ndp=dp;
     for(auto&p:parts) if(p.a==a){
       int ws=p.v/64, bs=p.v%64;
       for(int w=W-1;w>=0;w--){ uint64_t sh=0;
         if(w-ws>=0){ sh=suf[p.b][w-ws]<<bs; if(bs&&w-ws-1>=0) sh|=suf[p.b][w-ws-1]>>(64-bs); }
         ndp[p.b][w]|=sh; }
     }
     dp.swap(ndp);
   }
   vector<uint64_t> reach(W,0);
   for(int b=0;b<B;b++) for(int w=0;w<W;w++) reach[w]|=dp[b][w];
   int newly=0;
   for(int n=1;n<=N;n++) if(!ans[n] && (reach[n/64]>>(n%64)&1)){ans[n]=m; newly++; remaining--;}
   printf("m=%d newly=%d remaining=%d\n",m,newly,remaining); fflush(stdout);
 }
 if(remaining){printf("UNASSIGNED %d\n",remaining); return 1;}
 FILE*f=fopen("data/a401291.txt","w");
 for(int n=1;n<=N;n++) fprintf(f,"%d %d\n",n,ans[n]);
 fclose(f);
 // stats
 long long sum=0; int mx=0,mxn=0;
 for(int n=1;n<=N;n++){sum+=ans[n]; if(ans[n]>mx){mx=ans[n];mxn=n;}}
 printf("N=%d sum=%lld max=%d at n=%d\n",N,sum,mx,mxn);
 for(int n:{1000,10000,50000,100000,200000,500000,1000000}) if(n<=N) printf("a(%d)=%d\n",n,ans[n]);
 // records and minima of a(n) over (N/2,N], ratio
 int rec=0; double minratio=1e9; int minn=0;
 for(int n=1;n<=N;n++){ if(ans[n]>rec){rec=ans[n]; printf("record n=%d a=%d\n",n,rec);} }
 for(int n=N/2+1;n<=N;n++){ double r=(double)ans[n]/n; if(r<minratio){minratio=r;minn=n;} }
 printf("min a(n)/n on (N/2,N]: %.6f at n=%d a=%d\n",minratio,minn,ans[minn]);
 return 0;
}
