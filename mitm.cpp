// Independent check that listed numbers are NOT sums of at most r+1 r-full numbers (r=10, 11 summands):
// n is such a sum iff n = u + v, u in S_5, v in S_6. S_3 is built by explicit triple sums, then
// S_5 = S_3+S_2 and S_6 = S_3+S_3 (at most k summands, 0 allowed). No shifted bit arrays are used.
// usage: mitm N < numbers     (also reports a control set given after the word "control")
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <vector>
#include <algorithm>
#include <iostream>
#include <string>
typedef uint64_t u64;typedef std::vector<u64> V;
static bool full(u64 n,int r){for(u64 p=2;p*p<=n;p++)if(n%p==0){int e=0;while(n%p==0){n/=p;e++;}if(e<r)return false;}return n==1;}
static void uniq(V&a){std::sort(a.begin(),a.end());a.erase(std::unique(a.begin(),a.end()),a.end());}
int main(int c,char**v){u64 N=strtoull(v[1],0,10);const int r=10;V A{0,1};
 // r-full n = product over primes of p^e, e>=r; list by trying n = prod over p in {2,3,5,7}, since 11^10 > N
 if(N>=25937424601ULL)return 2;
 for(u64 a=1;a<=N;a*=2)for(u64 b=a;b<=N;b*=3)for(u64 d=b;d<=N;d*=5)for(u64 e=d;e<=N;e*=7)if(full(e,r))A.push_back(e);
 uniq(A);V S2,S3,S5;for(u64 a:A)for(u64 b:A)if(a+b<=N)S2.push_back(a+b);uniq(S2);
 for(u64 a:S2)for(u64 b:A)if(a+b<=N)S3.push_back(a+b);uniq(S3);
 for(u64 a:S3)for(u64 b:S2){if(a+b>N)break;S5.push_back(a+b);if(S5.size()>400000000)uniq(S5);}uniq(S5);
 std::vector<bool> S6(N+1);for(size_t i=0;i<S3.size();i++)for(size_t j=i;j<S3.size();j++){u64 t=S3[i]+S3[j];if(t>N)break;S6[t]=1;}
 u64 c6=0;for(u64 i=1;i<=N;i++)c6+=S6[i];
 printf("N=%llu A=%zu S2=%zu S3=%zu S5=%zu S6=%llu (positive elements)\n",(unsigned long long)N,A.size()-1,S2.size()-1,S3.size()-1,S5.size()-1,(unsigned long long)c6);
 std::string w;bool ctl=false;u64 n0=0,b0=0,n1=0,b1=0;
 while(std::cin>>w){if(w=="control"){ctl=true;continue;}u64 n=strtoull(w.c_str(),0,10);if(n>N)continue;bool rep=false;for(u64 s:S5){if(s>n)break;if(S6[n-s]){rep=true;break;}}
  if(ctl){n1++;b1+=!rep;}else{n0++;b0+=rep;}}
 printf("listed: %llu checked, %llu representable; control: %llu checked, %llu not representable\n",(unsigned long long)n0,(unsigned long long)b0,(unsigned long long)n1,(unsigned long long)b1);
 return b0||b1;}
