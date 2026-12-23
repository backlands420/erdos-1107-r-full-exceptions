// Independent check of sumfull.cpp with a different algorithm and a different listing of A.
// m(n) = least number of r-full summands of n, by m(n) = 1 + min m(n-a), one integer at a time
// (no bit arrays). The r-full numbers are listed as x^r*y with every prime of y dividing x
// (complete, since rad(n)^r divides an r-full n), and each one is confirmed by trial factorisation.
// usage: dpcheck r N outfile
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <vector>
#include <set>
typedef uint64_t u64;
static bool full(u64 n,int r){for(u64 p=2;p*p<=n;p++)if(n%p==0){int e=0;while(n%p==0){n/=p;e++;}if(e<r)return false;}return n==1;}
int main(int c,char**v){int r=atoi(v[1]);u64 N=strtoull(v[2],0,10);std::set<u64>s;s.insert(1);
 for(u64 x=2;;x++){__int128 t=1;bool o=false;for(int i=0;i<r;i++){t*=x;if(t>N){o=true;break;}}if(o)break;
  // every r-full n is x^r*y with x=rad(n) and y composed of primes of x
  u64 q=(u64)t;for(u64 y=1;y<=N/q;y++){u64 z=y;bool ok=true;
    if(y>1){u64 g=z;for(;;){u64 a=g,b=x;while(b){u64 h=a%b;a=b;b=h;}if(a==1)break;g/=a;}ok=(g==1);}
    if(ok&&full(q*y,r))s.insert(q*y);
    if(N/q>4000000&&y>=4000000){fprintf(stderr,"range\n");return 2;}}}
 std::vector<u64>A(s.begin(),s.end());std::vector<uint8_t>m(N+1,255);m[0]=0;FILE*f=fopen(v[3],"w");u64 k=0,l=0;
 for(u64 n=1;n<=N;n++){int b=254;for(u64 a:A){if(a>n)break;int w=m[n-a];if(w<b)b=w;}m[n]=b+1;if(b+1>r+1){fprintf(f,"%llu\n",(unsigned long long)n);k++;l=n;}}
 fclose(f);printf("dp r=%d N=%llu A=%zu exceptions=%llu largest=%llu\n",r,(unsigned long long)N,A.size(),(unsigned long long)k,(unsigned long long)l);}
