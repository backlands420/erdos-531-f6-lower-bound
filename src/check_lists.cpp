// Second, independently organised check: no a1<...<a6 with a1+...+a6 <= N whose 63 subset sums all have one colour.
// Candidate LISTS (no word shifting): L = numbers that can still be appended; after choosing x keep y>x with y+x in L-closure.
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <thread>
#include <atomic>
#include <string>
static int N; static std::string W; static const int K=6;
static std::atomic<long> found{0}; static std::atomic<int> nextA{1};
struct Work {
  int c; int el[K]; int sums[64]; std::vector<int> cand[K+1];
  std::vector<unsigned char> mark[K+1]; // mark[d][v]=1 iff v + every subset sum of the first d elements has colour c
  inline bool col(int v){ return W[v-1]-'0'==c; }
  void rec(int d,int nsum,int total){
    // cand[d]: all y > el[d-1] with y+s coloured c for every subset sum s of the chosen d elements
    int rem=K-d;
    for(size_t i=0;i<cand[d].size();i++){
      int x=cand[d][i];
      if((long)rem*x+(long)rem*(rem-1)/2 > N-total) break;
      el[d]=x; for(int j=0;j<nsum;j++) sums[nsum+j]=sums[j]+x;
      if(d==K-1){ long f=++found; if(f<=5){ printf("MONO"); for(int k=0;k<K;k++) printf(" %d",el[k]); printf("\n"); } continue; }
      std::vector<int>&nx=cand[d+1]; nx.clear();
      int rem2=rem-1; int ymax=N-total-x-(rem2-1)*(x+1); // largest value any later element can take
      for(size_t j=i+1;j<cand[d].size();j++){
        int y=cand[d][j]; if(y>ymax) break;
        bool ok=true; for(int s=0;s<nsum && ok;s++){ int v=y+x+sums[s]; if(v>N || !col(v)) ok=false; }
        if(ok) nx.push_back(y);
      }
      if((int)nx.size()>=rem2) rec(d+1,nsum*2,total+x);
    }
  }
};
int main(int argc,char**argv){
  FILE*f=fopen(argv[1],"r"); if(!f) return 2; int ch; while((ch=fgetc(f))!=EOF) if(ch=='0'||ch=='1') W+=(char)ch; fclose(f); N=W.size();
  int T=argc>2?atoi(argv[2]):4; std::vector<std::thread> th;
  for(int t=0;t<T;t++) th.emplace_back([](){
    static thread_local Work w;
    int a; while((a=nextA.fetch_add(1)) <= (N-15)/6){
      w.c=W[a-1]-'0'; w.el[0]=a; w.sums[0]=0; w.sums[1]=a;
      std::vector<int>&nx=w.cand[1]; nx.clear();
      int ymax=N-a-4*(a+1);
      for(int y=a+1;y<=ymax;y++) if(w.col(y)&&w.col(y+a)) nx.push_back(y);
      w.rec(1,2,a);
    }});
  for(auto&t:th) t.join();
  printf("N=%d monochromatic 6-sets: %ld\n",N,found.load()); return found?1:0;
}
