#include "smithcheck.h"
#include "dispatchcheck.h"
#include "pledgecheck.h"
#include "watchcheck.h"
#include "duelcheck.h"
static int juryCheck(void){
 duelCheck();
 for(int r=1;r<=3;r++){
  run=fresh;run.chapter=6;run.route=r;run.jobs=r==1?128:0;
  checkpoint();loadGame();startFight();
  assert(count==(r==2?3:4)&&focus==(r==1?100:50));
 }
 run.chapter=7;beginWalk();old=0;hero.p=rise(princessPos,0);hero.p.z+=1.5f;
 update(A);loop(i,18)update(A);assert(silkCount==1&&!cutting);
 update(0);update(A);assert(cutting==1);
 puts("PASS three river outcomes at the tower and two separate rescue taps");
 specials();
 run=fresh;run.route=2;run.chapter=2;startFight();
 assert(focus==90&&hero.p.x<-2&&centre.x==hero.p.x);
 puts("PASS paid ferry landing and focus");
 readStick(1300,-1100);assert(!stickX&&!stickY);
 readStick(15600,0);assert(stickX>.32&&stickX<.43&&!stickY);
 readStick(32767,-32767);assert(fabsf(stickX-.7071f)<.001&&stickX==stickY);
 readStick(0,0);
 loop(i,3)remove(vowPath(i));
 run=fresh;run.chapter=4;Journey keep=run;titleScreen();checkpoint();old=0;
 update(R);update(0);assert(ledger&&!duel);
 selection=0;update(A);update(0);assert(duel&&preview&&state==PLAY&&ch==0);
 update(START);update(0);assert(state==PAUSE);int c=calm,a=assist;
 update(X);update(0);assert(calm!=c&&assist==a);update(START);update(0);
 for(int i=0;i<2400&&(state==PLAY||state==FINALE);i++)update(trialInput());
 assert(state==CLEAR&&laurels[0].ticks&&!vowError);
 Laurel win=laurels[0];update(0);update(A);update(0);assert(state==PLAY&&ch==0);
 duelTicks=win.ticks+120;parries+=2;vowFinish();
 assert(!vowBest&&laurels[0].marks==7&&!vowError);
 update(X);update(0);assert(state==PLAY&&ch==1&&duel);
 duelTicks=400;vowFinish();assert(!vowError&&laurels[1].ticks==400);
 update(B);update(0);assert(ledger&&!duel&&!preview&&!memcmp(&run,&keep,sizeof run));
 loadGame();assert(!memcmp(&run,&keep,sizeof run));
 FILE*f=fopen(vowPath(0),"w");assert(f);fputs("PETALS1\n1",f);fclose(f);loadVows();
 assert(laurels[0].ticks==win.ticks&&laurels[0].marks==7&&!laurels[1].ticks);
 loop(i,3)remove(vowPath(i));
 for(int i=0;i<7;i++){
  selection=i;vowFight();old=0;
  for(int t=0;t<4500&&(state==PLAY||state==FINALE);t++){int k=trialInput();update(i==2&&k==L?(curse==19?SEL:bot()):k);}
  printf("Vow %d state %d HP %d time %d marks %d phase %d\n",i,state,hero.hp,duelTicks,vowResult,secondPhase);
  assert(state==CLEAR&&!vowError&&(vowResult&2)&&secondPhase);toVows();
 }
 loop(i,3)remove(vowPath(i));
 testWatch();
 testCouncil();testTruce();dispatchCheck();smithCheck();
 puts("PASS choices, phases, analog, independent effects, trial victory, retry, best time, next, campaign isolation, backup recovery");
 return 0;
}
