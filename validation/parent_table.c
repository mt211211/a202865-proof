// Checks the reading against the parent table A202864: T(n,k) = number of n X n 0..k arrays
// with row and column sums one greater than the previous row and column. Compares this reading
// with two alternative readings of the title (both are impossible and give 0).
// Expected: T(1,1..2)=2,3; T(2,1..4)=2,6,12,20; T(3,1..3)=2,42,228; T(4,1..3)=2,1346,41852.
#include <stdio.h>
// count n x n arrays over 0..k under reading R
int N,K; int x[16]; long cnt[3];
void rec(int p){
  if(p==N*N){
    int r[4]={0},c[4]={0};
    for(int i=0;i<N;i++)for(int j=0;j<N;j++){r[i]+=x[i*N+j];c[j]+=x[i*N+j];}
    int ok0=1,ok1=1,ok2=1;
    for(int i=1;i<N;i++){ if(r[i]!=r[i-1]+1||c[i]!=c[i-1]+1) ok0=0; }           // ours
    // interleaved r1,c1,r2,c2,...
    int seq[8];for(int i=0;i<N;i++){seq[2*i]=r[i];seq[2*i+1]=c[i];}
    for(int i=1;i<2*N;i++) if(seq[i]!=seq[i-1]+1) ok1=0;
    // row i = column i + 1
    for(int i=0;i<N;i++) if(r[i]!=c[i]+1) ok2=0;
    cnt[0]+=ok0;cnt[1]+=ok1;cnt[2]+=ok2;return;}
  for(int v=0;v<=K;v++){x[p]=v;rec(p+1);}
}
int main(){int cases[][2]={{1,1},{1,2},{2,1},{2,2},{2,3},{2,4},{3,1},{3,2},{3,3},{4,1},{4,2},{4,3}};
 for(int t=0;t<12;t++){N=cases[t][0];K=cases[t][1];cnt[0]=cnt[1]=cnt[2]=0;rec(0);
  printf("T(%d,%d): ours=%ld interleaved=%ld row=col+1=%ld\n",N,K,cnt[0],cnt[1],cnt[2]);}}
