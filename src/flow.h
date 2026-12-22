#include "course.h"
#include "preferences.h"
#include "fajr_call.h"
#include "passage.h"
#include "watchflow.h"
static void toVows(void){int book=watching,reads=readingBook;titleScreen();readingBook=reads;watchBook=book;loadVows();ledger=1;}
static void vowFight(void){
 if(!preview)original=run;
 ledger=0;duel=preview=1;
 run=fresh;run.chapter=selection;run.mirror=run.rift=1;run.blade=1;
 startFight();
}
void update(int k){
 int p=k&~old;old=k;
 if((k&(START|SEL))==(START|SEL)||(state==PAUSE&&(k&SEL))){
  if(++exitHold>=60)quit=1;
  return;
 }
 exitHold=0;
 if(state==PAUSE){
  if(p&(START|A))state=paused;
  else if(p&B){if(duel)toVows();else if(paused==PLAY&&!preview)camp();else titleScreen();}
  else if(p&Y){assist=!assist;writeSettings();}
  else if(p&X){calm=!calm;writeSettings();}
  return;
 }
 if((p&START)&&(state==PLAY||state==TRAIL||state==RAIN||state==LESSON||state==SLUICE||state==GATE||state==EXPLORE)){
  paused=state;state=PAUSE;return;
 }
 age++;frame++;
 if(noteOpen){
  if(p&(A|B|SEL|Y))noteOpen=0;
  return;
 }
 if(state==CLEAR&&!duel&&(p&Y)){noteOpen=ch+1;return;}
 quietRiver=state==SLUICE&&heard.gap&&riverEcho()>=-12&&riverEcho()<=heard.gap+19;
 if(state==TITLE&&overture){patrolTick(p);return;}
 if(state==TITLE){
 dec(notice);
 if(ledger){
  if((p&RT)&&!watchBook&&!readingBook){
   if(noteAvailable(selection))noteOpen=selection+1;
   else fx(4);
   return;
  }
  if(p&(B|L|R|SEL)){ledger=watchBook=readingBook=0;return;}
  if(p&(UP|DOWN|LEFT|RIGHT)){selection=(selection+((p&(UP|LEFT))?6:1))%7;fx(4);}
  if(p&Y){readingBook=!readingBook;watchBook=0;loadVows();fx(4);return;}
  if(p&X){readingBook=0;watchBook=!watchBook;loadVows();fx(4);return;}
  if(p&A){if(watchBook)watchStart();else vowFight();}
  return;
 }
 if(p&(L|R)){toVows();watchBook=!!(p&L);loadVows();return;}
 if(p&SEL)quit=1;
 if(p&(LEFT|RIGHT)){selection=(selection+(p&LEFT?6:1))%7;fx(4);}
 if(p&Y){chapterVisit();return;}
 if(p&X){armory=-1;wave(0,0);mode(STUDY);attention=posture=settleHands=0;guardView=0;guardPhase=0;portrait=emote=wide=0;studyAngle=-2.08;return;}
 if(p&(A|START)){if(!memcmp(&run,&fresh,sizeof run))patrol();else resumeGame();}return;}
 if(state==STUDY){
 if(armory>=0){
  if(p&(B|DOWN)){armory=-1;return;}
  if(p&(LEFT|RIGHT)){armory=(armory+(p&LEFT?7:1))%8;fx(4);}
  if(p&A)armoryZoom=(armoryZoom+1)%3;
  armoryTime++;
  armoryAngle+=.038f*(!!(k&R)-!!(k&L));
  if(p&UP){armoryAngle=0;armoryTime=0;armoryZoom=0;}
  return;
 }
 if(!portrait&&(p&DOWN)){armory=armoryZoom=armoryTime=0;armoryAngle=0;return;}
 if(p&START){cycleCuts=1;watchCut(0);return;}
 if(p&B){titleScreen();return;}
 if((p&SEL)&&portrait>=3){cycleCuts=0;watchCut(ch);return;}
 if(p&(X|Y)){portrait=p&X?(portrait<3||portrait>=9?3:portrait+1):portrait>=2?0:portrait+1;
 attention=posture=settleHands=0;emote=0;wide=portrait>=3;
 if(portrait>=3){ch=portrait-3;mob[1]=(Actor){.p=hero.p,.hp=100,.maxhp=100,.type=ch%3};stage=maps[ch];}else{stage=0;ch=min(6,run.chapter);}
 studyAngle=portrait?0:-2.08;hero.atk=0;}
 if(portrait==1){
  if(p&SEL){guardView=(guardView+1)%3;if(!wide)wide=2;}
  guardPhase+=clamp(guardView-guardPhase,-.043f,.043f);
 }else guardView=guardPhase=0;
 if(portrait){if(p&A)emote=!emote;if(p&UP)wide=wide==1?0:1;else if(p&DOWN)wide=wide==2?0:2;p&=~A;}
 // Tick on the simulation clock, even when a frame is skipped.
 if(portrait){
  // A sets an intention. Two critically damped stages carry it into
  // the face before the rib cage responds. Keep momentum on reversal.
  static float intent,breathe;
  if(p&(X|Y))intent=breathe=0;
  intent+=(emote-intent)*.144f;
  attention+=(intent-attention)*.142f;
  posture+=(attention-posture)*.129f;
  breathe+=(posture-breathe)*.124f;
  settleHands+=(breathe-settleHands)*.131f;
 }else{
  attention+=(emote-attention)*.128f;
  posture+=(attention-posture)*.142f;
  settleHands+=(posture-settleHands)*.126f;
 }
 studyAngle+=.035*(!!(k&(R|RIGHT))-!!(k&(L|LEFT)));
 if((p&A)&&!hero.atk){combo=chain?(combo+1)%3:0;chain=1;hero.atk=duration(combo);fx(combo==0?0:combo==1?8:9);}
 if(frame%3==0&&hero.atk)hero.atk--;return;}
 if(state==TRUCE){answerSignal(p);return;}
 if(state==PLAY&&defeatHold){
  groundStep(0,0);
  if(!--defeatHold){mode(LOST);return;}
  for(int i=1;i<=count;i++)dec(mob[i].atk);
  return;
 }
 if(state==PLAY&&guardExit){
  if(!--guardExit){reward();return;}
  if(impact){impact--;return;}
  rememberMotion();respond();dec(hero.atk);dec(shake);dec(guard);
  dec(hero.hurt);dec(shield);dec(storm);dec(mirrorFlash);dec(riftFlash);
  hero.speed*=.78f;
  for(int i=1;i<=count;i++){
   dec(mob[i].hurt);
   // Hold the grounded pose until the reward screen covers it.
   if(mob[i].fall>1)mob[i].fall--;groundStep(i,0);
  }
  return;
 }
 if(state==PLAY&&offerSignal(p))return;
 if(state==CAMP){
 dec(notice);
 if(!preview&&(p&X)){commission=commission==ch+1?0:ch+1;notice=0;fx(4);return;}
 if(p&(UP|DOWN)){menu=(menu+(p&UP?7:1))%8;fx(4);notice=0;}
 if(p&A)trade();else if(p&B)titleScreen();return;}
 if(state==FORGE){hammerTick(p);return;}
 if(state==EXPLORE){passageTick(k,p);return;}
 if(state>=RAIN){courseTick(k,p);return;}
 if(state==FREE){
 if(age==486||age==514)silkTap(age==514);
 if(age==120)say(1);
 // He closes the distance during her reply. Approach along the
 // actual line of sight so the end pose also works from the side.
 if(age>=254&&age<=329){
  V to=sub(add(princessPos,v(.06,0,.25)),hero.p);
  float u=ease(age,253,329),prev=ease(age-1,253,329);
  hero.p=along(hero.p,unit(to),max(0,len(to)-.713f)*(u-prev)/max(.0001f,1-prev));
  hero.ang=yaw(to);
 }
 if(age==262)say(2);
 if(age==392)say(5);
 if(age==40){scatter(v(0,1.36,-7.78),GOLD,7);}
 if(age==90){run.chapter=8;checkpoint();}
 if(age>=568||((p&A)&&age>120)){say(-1);if(preview)endVisit();else mode(ENDING);}return;}
 if(state==ENDING){
  if(p&B)titleScreen();
  else if(p&Y){original=run;preview=1;run.chapter=7;beginWalk();}
  else if(p&A)mode(RESTART);
  else if(p&SEL)quit=1;
  return;
 }
 if(state==RESTART){if(p&X){
   Journey completed=run;run=fresh;checkpoint();
   if(saveError){run=completed;mode(ENDING);}else patrol();
  }else if(p&B)mode(ENDING);return;}
 if(duel&&(state==CLEAR||state==LOST)){
  if(p&B)toVows();
  else if(watching){
   if(state==CLEAR&&watchLeg<2){if(p&(A|X))watchNext(!!(p&A));}
   else if(p&A)watchStart();
  }
  else if(p&A)vowFight();
  else if(state==CLEAR&&(p&X)){selection=(selection+1)%7;vowFight();}
  return;
 }
 if(state==LOST){groundStep(0,0);if(p&A)startFight();else if(p&B){if(preview)titleScreen();else camp();}return;}
 if(state==CLEAR){if(p&A){if(preview&&ch!=0&&ch!=2&&ch!=6&&!eastStair())endVisit();else resumeGame();}return;}
 if(state==FINALE){
 cutBeat();
 if(cut<7&&(age==firstBind()||(age==41&&(cut==3||cut==6))||(age==63&&cut==6)))accent((cut+age/11)%3);
 int dt=age-cuts[cut].hit;
 if(dt==-15)accent(DRAW);
 if(dt==0){ringSteel(3);accent(ROOM);bodyCue(1,fallen,ch);}
 if(dt==(cut==7?25:50))bodyCue(2,fallen,ch);
 if(dt==24)accent(STOP);
 if(age>=cuts[cut].end||(age>cuts[cut].hit+(cut==7?28:56)&&(p&A))||(replay&&(p&B))){
 if(replay&&cycleCuts&&!(p&B)&&ch<6){watchCut(ch+1);return;}
 if(replay){replay=cycleCuts=0;wave(maps[ch],0);hero.p=v(0,0,1.3);mob[1]=(Actor){.p=hero.p,.hp=100,.maxhp=100,.type=ch%3};
 mode(STUDY);portrait=ch+3;wide=1;studyAngle=0;emote=0;}
 else if(!alive)reward();
 else{state=PLAY;age=fightAge;mob[fallen].fall=1;ground[fallen].time=45;ground[fallen].landed=1;curse=0;shield=max(shield,36);impact=0;shake=0;resetBind();
 memset(sparks,0,sizeof sparks);}
 }return;}

 if(state==TRAIL){walk(k,p);return;}
 if(duel&&duelTicks<8640000)duelTicks++;
 int crest=duel&&curse==1&&magicType==2&&leap>=7&&leap<=34;
 if(!duel&&!ch&&age==1)say(3);
 combat(k,p);
 if(duel){
  if(storm)stormUsed=1;
  if(crest&&!curse&&!hero.hurt)clearedCrest=1;
 }
}
