// chk file k [first] : count k-sets (distinct positive, sum<=N) with all nonempty subset sums one colour.
// State: chosen a1<..<ad, sum T, bitset C with bit x set iff colour(x+s)==c for every subset sum s (incl. 0).
// Adding x (needs C[x]): C'[y] = C[y] & C[y+x].
// Bound for next element x with r left: r*x + r(r-1)/2 <= N-T.
// Any index of C' ever read later is a sum of future elements, so <= N-T-x; and > x.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>
#include <atomic>
#include <algorithm>
#include <cstdint>
#include <omp.h>
typedef uint64_t u64;
static int N,K,W,FIRST;
static std::atomic<bool> stop_{false};
struct Ctx{
  std::vector<u64> buf; long long sol=0; long long nodes[16]={0}; int A[16];
  std::vector<std::vector<int>> found;
  u64* at(int d){return buf.data()+(size_t)d*(W+4);}
};
static void rec(Ctx&X,int d,int last,int T){
  int r=K-d; long long room=(long long)N-T-(long long)r*(r-1)/2;
  if(room<0) return;
  int mx=(int)(room/r);
  if(mx<=last) return;
  u64*C=X.at(d);
  for(int w=(last+1)>>6; w<=(mx>>6); w++){
    u64 m=C[w];
    while(m){
      int x=(w<<6)+__builtin_ctzll(m); m&=m-1;
      if(x<=last) continue;
      if(x>mx) return;
      X.A[d]=x; X.nodes[d+1]++;
      if(r==1){
        X.sol++; if(X.found.size()<100000) X.found.emplace_back(X.A,X.A+K);
        if(FIRST){stop_=true;return;}
        continue;
      }
      u64*D=X.at(d+1);
      int hi=N-T-x; if(hi<=x) continue;
      int w0=x>>6, w1=hi>>6, q=x>>6, s=x&63;
      long long cnt=0;
      if(s){ for(int i=w0;i<=w1;i++){u64 v=C[i]&((C[i+q]>>s)|(C[i+q+1]<<(64-s))); D[i]=v; cnt+=__builtin_popcountll(v);} }
      else { for(int i=w0;i<=w1;i++){u64 v=C[i]&C[i+q]; D[i]=v; cnt+=__builtin_popcountll(v);} }
      D[w1+1]=0; D[w1+2]=0;
      if(cnt<r-1) continue;   // not enough candidates left (cnt over-counts, so safe)
      rec(X,d+1,x,T+x);
      if(stop_) return;
    }
  }
}
int main(int argc,char**argv){
  if(argc<3){return 2;}
  FILE*f=fopen(argv[1],"rb"); if(!f){perror("open");return 2;}
  std::string col; int ch; while((ch=fgetc(f))!=EOF){ if(ch=='0'||ch=='1') col+=(char)ch; else if(ch!='\n'&&ch!='\r'){fprintf(stderr,"bad char %d\n",ch);return 2;} }
  fclose(f);
  N=col.size(); K=atoi(argv[2]); FIRST=argc>3&&!strcmp(argv[3],"first");
  W=(2*N)/64+4;   // room so shifted reads never leave the buffer
  long long sol=0,nodes[16]={0}; std::vector<std::vector<int>> found;
  std::atomic<int> done{0};
  double t0=omp_get_wtime();
  #pragma omp parallel num_threads(2)
  {
    Ctx X; X.buf.assign((size_t)(K+1)*(W+4),0);
    #pragma omp for schedule(dynamic,1) collapse(2) nowait
    for(int a=1;a<=N;a++) for(int c=0;c<2;c++){
      if(stop_) continue;
      if(col[a-1]-'0'!=c) continue;
      long long room=(long long)N-(long long)K*(K-1)/2;
      if(room<0 || a>room/K) continue;
      X.A[0]=a; X.nodes[1]++;
      if(K==1){X.sol++; X.found.emplace_back(1,a); continue;}
      u64*C=X.at(0); u64*D=X.at(1);
      memset(C,0,sizeof(u64)*(W+4));
      for(int x=1;x<=N;x++) if(col[x-1]-'0'==c) C[x>>6]|=1ULL<<(x&63);
      memset(D,0,sizeof(u64)*(W+4));
      int hi=N-a, q=a>>6, s=a&63;
      for(int i=0;i<=(hi>>6);i++){ u64 sh= s? ((C[i+q]>>s)|(C[i+q+1]<<(64-s))) : C[i+q]; D[i]=C[i]&sh; }
      rec(X,1,a,a);
      int n=++done; if(N>5000 && n%250==0) fprintf(stderr,"a1 done %d (a1~%d) %.0fs\n",n,a,omp_get_wtime()-t0);
    }
    #pragma omp critical
    { sol+=X.sol; for(int i=0;i<16;i++) nodes[i]+=X.nodes[i]; for(auto&v:X.found) found.push_back(v); }
  }
  std::sort(found.begin(),found.end());
  printf("N=%d K=%d solutions=%lld%s\n",N,K,sol,(FIRST&&sol)?" (stopped at first)":"");
  printf("nodes"); for(int i=1;i<=K;i++) printf(" d%d=%lld",i,nodes[i]); printf("\n");
  for(size_t i=0;i<found.size()&&i<100000;i++){ printf("S"); for(int v:found[i]) printf(" %d",v); printf("\n"); }
}
