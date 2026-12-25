// find monochromatic k-sets {a1<...<ak}, sum<=N, all nonempty subset sums one colour.
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <vector>
#include <string>
#include <algorithm>
typedef uint64_t u64;
static int N,K,WN; static std::vector<u64> C[2]; static long nodes=0, found=0, maxf=10;
static std::vector<u64> buf[12];
static int sums[1<<10];
// candidates at depth d: cand bitset = x with x and x+s coloured c for all subset sums s so far
static void rec(int c,int d,int nsum,int total,int last){
  std::vector<u64>&cur=buf[d];
  int rem=K-d; // elements still to choose, including this one; x,x+1.. : rem*x+rem(rem-1)/2<=N-total
  int hi=(N-total-rem*(rem-1)/2)/rem; if(hi<=last) return;
  int wlo=(last+1)>>6, whi=hi>>6;
  for(int w=wlo;w<=whi;w++){
    u64 m=cur[w];
    if(w==wlo) m&=~0ULL<<((last+1)&63);
    if(w==whi) m&=(~0ULL)>>(63-(hi&63));
    while(m){
      int x=w*64+__builtin_ctzll(m); m&=m-1; nodes++;
      for(int i=0;i<nsum;i++) sums[nsum+i]=sums[i]+x;
      if(d==K-1){ found++; if(found<=maxf){printf("MONO c=%d:",c); for(int i=0;i<K;i++) printf(" %d",sums[1<<i]); printf("\n");} if(found>=maxf) return; continue; }
      // next candidates: cur(y) & cur(y+x)
      std::vector<u64>&nx=buf[d+1];
      int rem2=rem-1; int hi2=(N-total-x-rem2*(rem2-1)/2)/rem2; if(hi2<=x) continue;
      int q=x>>6,r=x&63, lo2=(x+1)>>6, h2=((N-total-x)>>6)+2; /* subset sums reach N-total-x */ u64 any=0;
      if(r==0) for(int v=lo2;v<=h2;v++){ nx[v]=cur[v]&cur[v+q]; any|=nx[v]; }
      else for(int v=lo2;v<=h2;v++){ nx[v]=cur[v]&((cur[v+q]>>r)|(cur[v+q+1]<<(64-r))); any|=nx[v]; }
      if(!any) continue;
      rec(c,d+1,nsum*2,total+x,x);
      if(found>=maxf) return;
    }
  }
}
int main(int argc,char**argv){
  K=atoi(argv[1]); FILE*f=fopen(argv[2],"r"); if(!f) return 2; std::string s; int ch; while((ch=fgetc(f))!=EOF) if(ch=='0'||ch=='1') s+=ch; fclose(f);
  N=s.size(); if(argc>3) maxf=atol(argv[3]); WN=N/64+4;
  for(int c=0;c<2;c++){C[c].assign(2*WN,0); for(int i=1;i<=N;i++) if(s[i-1]=='0'+c) C[c][i>>6]|=1ULL<<(i&63);}
  for(int d=0;d<12;d++) buf[d].assign(2*WN,0);
  for(int c=0;c<2&&found<maxf;c++){ buf[0]=C[c]; sums[0]=0; rec(c,0,1,0,0); }
  printf("N=%d k=%d found=%ld nodes=%ld\n",N,K,found,nodes); return found?1:0;
}
