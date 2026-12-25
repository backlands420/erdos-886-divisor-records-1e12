// Erdos #886: smallest n with k divisors d in (sqrt n, sqrt n + n^(1/2-eps)). usage: r N
#include <bits/stdc++.h>
#include <omp.h>
using namespace std; typedef uint64_t u64;
int main(int argc,char**argv){
  u64 N=strtoull(argv[1],0,10); const double eps[4]={0.25,0.2,0.15,0.1}; const u64 S=1<<20;
  const int M=256; vector<array<u64,M>> first(4); for(auto&a:first) a.fill(~0ULL);
  #pragma omp parallel
  {
    vector<array<u64,M>> f(4); for(auto&a:f) a.fill(~0ULL);
    vector<uint8_t> c[4]; for(int e=0;e<4;e++) c[e].assign(S,0);
    #pragma omp for schedule(dynamic,16) nowait
    for(long long s=0;s<=(long long)(N/S);s++){
      u64 L=max<u64>(s*S,1), R=min<u64>((u64)(s+1)*S,N+1); if(L>=R) continue;
      u64 base=s*S;
      for(int e=0;e<4;e++) memset(c[e].data(),0,S);
      u64 dlo=(u64)sqrtl((long double)L), dhi=(u64)(sqrtl((long double)R)+powl(R,0.5L-0.1L))+2;
      for(u64 d=max<u64>(dlo,1);d<=dhi;d++){
        u64 sq=d*d; u64 top=min(R,sq); if(top<=L) continue;
        // smallest n that can satisfy the widest window: sqrt n >= d - d^0.8
        double w=pow((double)d,0.8); u64 nmin= d>w ? (u64)((d-w)*(d-w)) : 0;
        u64 from=max(L,nmin);
        for(u64 n=(from+d-1)/d*d;n<top;n+=d){
          double rn=sqrt((double)n), g=d-rn, ln=log((double)n);
          for(int e=3;e>=0;e--){ if(g<exp((0.5-eps[e])*ln)) c[e][n-base]++; else break; }
        }
      }
      for(int e=0;e<4;e++) for(u64 n=L;n<R;n++){ int k=c[e][n-base]; if(k && n<f[e][k]) f[e][k]=n; }
    }
    #pragma omp critical
    for(int e=0;e<4;e++) for(int k=0;k<M;k++) first[e][k]=min(first[e][k],f[e][k]);
  }
  for(int e=0;e<4;e++) for(int k=1;k<M;k++) if(first[e][k]!=~0ULL) printf("%.2f %d %llu\n",eps[e],k,(unsigned long long)first[e][k]);
}
