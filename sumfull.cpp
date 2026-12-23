// Exact exceptions of "n is a sum of at most r+1 r-full numbers" for 1<=n<=N.
// S_0={0}, S_{j+1}=S_j u (S_j+a) over all r-full a<=N, as bit arrays (shifted ORs). Exhaustive.
// usage: sumfull r N outfile
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <vector>
#include <algorithm>
#include <sys/mman.h>
typedef uint64_t u64; typedef unsigned __int128 u128;
static std::vector<u64> A; static std::vector<u64> P; static u64 N; static int r;
static void rec(size_t i,u64 m){           // m is r-full; extend by primes P[k], k>=i
  A.push_back(m);
  for(size_t k=i;k<P.size();k++){
    u128 v=m; for(int e=0;e<r;e++){v*=P[k]; if(v>N)break;}
    if(v>N)break;
    while(v<=N){rec(k+1,(u64)v);v*=P[k];}
  }
}
int main(int c,char**v){
  r=atoi(v[1]);N=strtoull(v[2],0,10);
  for(u64 p=2;;p++){u128 t=1;for(int e=0;e<r;e++){t*=p;if(t>N)break;} if(t>N)break;
    bool pr=true;for(u64 q=2;q*q<=p;q++)if(p%q==0)pr=false; if(pr)P.push_back(p);}
  rec(0,1);std::sort(A.begin(),A.end());
  u64 W=N/64+1, bytes=W*8;
  auto al=[&](){void*p=mmap(0,bytes+8192,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANONYMOUS,-1,0);if(p==MAP_FAILED){perror("mmap");exit(1);}madvise(p,bytes+8192,MADV_HUGEPAGE);return (u64*)p;};
  u64*S=al(),*T=al();S[0]=1;
  fprintf(stderr,"r=%d N=%llu |A|=%zu\n",r,(unsigned long long)N,A.size());
  printf("r=%d N=%llu A=%zu layers:",r,(unsigned long long)N,A.size());
  const u64 B=1<<15;                       // block of 32768 words = 256 KB
  for(int j=1;j<=r+1;j++){
    #pragma omp parallel for schedule(dynamic,4)
    for(u64 b=0;b<W;b+=B){
      u64 e=std::min(W,b+B); memcpy(T+b,S+b,(e-b)*8);
      for(u64 a:A){
        u64 w=a>>6;int s=a&63; if(w>=e)break;
        u64 st=std::max(b,w); u64*t=T; const u64*q=S;
        if(st==w){ t[w]|=q[0]<<s; st++; }
        if(s==0){ for(u64 i=st;i<e;i++)t[i]|=q[i-w]; }
        else { const int z=64-s; for(u64 i=st;i<e;i++)t[i]|=(q[i-w]<<s)|(q[i-w-1]>>z); }
      }
    }
    std::swap(S,T);
    u64 cnt=0;
    #pragma omp parallel for reduction(+:cnt)
    for(u64 i=0;i<W;i++){u64 x=S[i]; if(i==W-1){int k=N&63; if(k<63)x&=(1ULL<<(k+1))-1;} cnt+=__builtin_popcountll(x);}
    printf(" %llu",(unsigned long long)(cnt-1)); fprintf(stderr,"layer %d: %llu\n",j,(unsigned long long)(cnt-1));
  }
  FILE*f=fopen(v[3],"w"); u64 m=0,last=0;
  for(u64 i=0;i<W;i++){u64 x=~S[i]; while(x){int k=__builtin_ctzll(x);x&=x-1;u64 n=i*64+k; if(n>=1&&n<=N){fprintf(f,"%llu\n",(unsigned long long)n);m++;last=n;}}}
  fclose(f); printf("\nr=%d N=%llu exceptions=%llu largest=%llu\n",r,(unsigned long long)N,(unsigned long long)m,(unsigned long long)last);
}
