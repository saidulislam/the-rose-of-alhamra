#define main unusedGameMain
#include "storm.c"
#undef main
#include "grounddemo.h"
static void testFooting(void){
 setupFloor(1);
 loop(i,40)update(0);
 assert(ground[2].dead&&mob[2].fall>0);
 hero.p=along(mob[2].p,dir(0),.255f);
 V prev=along(mob[2].p,dir(0),.443f);
 altitude=.53f;assert(!stumble(0,prev));altitude=0;
 assert(stumble(0,prev));
 assert(ground[0].time&&!hero.atk&&!guard&&!dash);
 update(START);int ageAtPause=ground[0].time;
 loop(i,32)update(0);
 assert(state==PAUSE&&ground[0].time==ageAtPause);update(START);update(0);
 update(B);loop(i,59)update(0);
 assert(!ground[0].time&&hero.hp&&ground[0].grace);
 assert(!stumble(0,prev));
 assert(ground[2].dead&&mob[2].fall==1);
 startFight();
 loop(i,N+1)assert(!ground[i].time&&!ground[i].dead&&!ground[i].low);
 puts("PASS same swept crossing with jump, grounded trip, buffered rise, pause freeze, grace, corpse persistence, clean restart");
}
static void testRival(int attack){
 setupFloor(2);
 int saw=0;
 for(int t=0;t<180;t++){
  int k=attack&&lowTarget()&&!hero.atk?A:0;
  update(k);if(ground[1].time)saw=1;
  if(state!=PLAY)break;
 }
 assert(saw);
 if(attack)assert(state==CLEAR&&ground[1].dead&&!mob[1].hp&&!alive&&kills==2&&run.chapter==2);
 else assert(mob[1].hp>0&&!ground[1].time);
 puts(attack?"PASS enemy lunge trip, low attack and one victory":"PASS enemy recovers when spared");
}
static void testDefeat(int rise){
 setupFloor(1);
 int saw=0;
 for(int t=0;t<320&&state==PLAY;t++){
  int k=t>=43&&!saw?aimTo(v(0,0,-1)):0;
  if(ground[0].time){saw=1;if(rise&&ground[0].time==31)k=B;}
  update(k);
 }
 assert(saw);
 if(rise)assert(hero.hp&&!ground[0].time);
 else assert(state==LOST&&!hero.hp&&ground[0].dead);
 puts(rise?"PASS recovery avoids execution":"PASS ignored recovery, enemy winds up and strikes, defeat");
}
int main(void){
 testing=1;preview=1;
 setupFloor(1);
 dropActor(0,0);
 loop(t,42)groundStep(0,B);
 assert(ground[0].rising==12&&lowOpen(0));
 float before=lie(0);hero.hp=0;dropActor(0,1);
 assert(lie(0)==before);
 loop(t,6){float w=lie(0);groundStep(0,0);assert(lie(0)>=w&&lie(0)-w<.13f);}
 assert(ground[0].dead&&lie(0)==1);
 puts("PASS fatal contact during the vulnerable portion of recovery settles gradually");
 testFooting();testRival(0);testRival(1);testDefeat(0);testDefeat(1);
 for(int i=0;i<7;i++){
  watchCut(i);int half=0;
  while(age<cuts[i].end-1){update(0);if(age>=cuts[i].hit-5&&age<cuts[i].hit+16)half++;}
  assert(fallWeight(1)==1&&half==21);
 }
 puts("PASS all seven finishers reach full rest and have 21 slowed ticks");
}
