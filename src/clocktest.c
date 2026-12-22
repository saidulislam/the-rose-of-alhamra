#define main gameplay
#include "storm.c"
#undef main
int main(){
 testing=1;
 int clocks[]={25,30,40,50,60,30,27,30};
 loop(j,8){
  int fps=clocks[j],slow=(j==5||j==6);
  CutClock c={0};run=fresh;cycleCuts=1;watchCut(0);
  int n=0,ticks=0,seen[7]={0},hits=0;
  double time=0;
  while(state==FINALE&&n<1200){
   update(0);score();halfSpeed=slow;
   ticks+=state==FINALE?advanceCut(&c,0):1;
   if(state==FINALE){
    seen[cut]+=contactFrame(age);hits+=age==cuts[cut].hit;
   }
   double dt=(j==7&&n%97==17)?.13:1./fps;
   tallyCut(&c,dt);time+=dt;n++;
  }
  printf("%d Hz %s%s %.3fs %d poses %d ticks %d impacts, contacts",fps,slow?"half":"standard",j==7?" + stalls":"",time,n,ticks,hits);
  loop(i,7)printf(" %d",seen[i]);puts("");
  if(n>=1200||ticks!=1044||hits!=7||fabs(time-(slow?34.8:17.4))>.95)return 1;
  loop(i,7)if(seen[i]!=(i==6?4:i==3?3:2))return 2;
 }
 return 0;
}
