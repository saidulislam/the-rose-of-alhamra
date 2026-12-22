// A committed crossing resumes on its far shore. The landing, lesson,
// winch receipt and lever are all part of the same checkpoint as inventory.
#include "crossing_rule.h"
static V dock(int east){return v(east?3:-3,0,1.4);}
static V lever(void){return v(0,0,-4.7);}
static int closeTo(V p){return len(sub(p,hero.p))<1.21f;}
static void travel(V d,int k){
 if(len(d)>.1)hero.ang+=wrap(yaw(d)-hero.ang)*.32;
 hero.p=along(hero.p,d,k&B?.11:.068);
 if(len(hero.p)>6.79)hero.p=mul(unit(hero.p),6.79);
 hero.speed+=(len(d)*(k&B?1:.68)-hero.speed)*.27;
 hero.step+=hero.speed*.2;
}
static void lessonWave(void){
 magicType=2;castLength=curse=lessonCount%2?110:88;lessonCount++;leap=0;altitude=0;fx(3);
}
static void explore(void){
 clean();wave(maps[ch],0);mode(EXPLORE);hero.p=v(0,0,3.4);
 if(pathChoice)hero.p=ch==6?v(0,0,-3.4):v(pathChoice==1?-2.05:2.05,0,-1.35);
 centre=hero.p;
}
void takeTrail(void){
 if(!ch||ch==2||run.path)startFight();
 else{run.phase=PASSAGE;checkpoint();explore();}
}
static void endVisit(void){
 titleScreen();tell("Visit complete. Campaign unchanged.");
}
static void resumeGame(void){
 clean();
 switch(run.phase){
 case KNOT:say(4);ch=0;wave(0,0);hero.p=v(0,0,1.3);mode(GATE);break;
 case LANDING:
  wave(3,0);mode(RAIN);riverRide=run.route?100:0;
  hero.p=run.route?v(run.route==3?3:-3,0,-2.4):v(0,0,3.4);break;
 case TUTOR:
  wave(3,1);mob[1]=(Actor){.p=v(-1.6,0,-1.14),.ang=2.64,.type=1,.hp=100,.maxhp=100};hero.p=v(0,0,1.8);mode(LESSON);lessonDone=lessonCount=0;lessonWave();break;
 case OUTLET:case STAIRS:
  heard=(RiverCall){0};ch=2;wave(3,0);mode(SLUICE);sluiceOpen=run.phase==STAIRS?90:0;
  hero.p=v(0,0,sluiceOpen?-3.48:1.25);break;
 case PASSAGE:explore();break;
 default:if(run.chapter==8)mode(ENDING);else if(run.chapter==7)beginWalk();else if(!run.chapter&&!run.jobs&&!run.knowledge&&!run.blade&&!run.seals)startFight();else camp();
 }
}
static void setPhase(int phase){run.phase=phase;checkpoint();resumeGame();}
static void rainVisit(void){
 original=run;preview=1;run=fresh;run.chapter=2;run.phase=LANDING;
 run.seals=1;run.silver=24;resumeGame();
}
static void chapterVisit(void){
 if(selection==2){rainVisit();return;}
 original=run;preview=1;run=fresh;run.chapter=selection;run.silver=38;run.seals=selection==6?3:1;
 run.mirror=selection>=3;run.rift=selection>=4;run.blade=selection>=4;
 if(!selection)startFight();else explore();
}
static void depart(int route){
 run.route=route;riverRide=1;hero.p=dock(route==3);hero.ang=hero.speed=0;checkpoint();fx(4);
}
static void hammerTick(int p){
 if(smithDone){
  if((p&(A|B))||age-smithTime>=95){
   camp();menu=1;tell(smithDone==1?"Dawn tempered. Each cut deals 4 more damage.":"Salma paid wages. No tempering fee taken.");
  }
  return;
 }
 if(p&B){if(winchJob){winchJob=0;mode(RAIN);}else camp();return;}
 if(!workHits&&canQuench()&&(p&(LEFT|RIGHT|X))){smithChoice^=1;fx(4);return;}
 if(!(p&A))return;
 int success=hotStrike();perfectHits+=success;fx(success?2:7);
 smithGood=success;smithTime=age;smithMarks|=success<<workHits;
 if(++workHits!=3)return;
 int bit=1<<(winchJob?7:ch);
 earned=run.jobs&bit?0:4+perfectHits*5;
 if(smithChoice&&canQuench()){
  // Resolve everything before the receipt is drawn. A failed attempt
  // always earns the regular wage and can never debit the player.
  smithDone=perfectHits>=2?1:2;
  if(smithDone==1){earned=-10;run.blade++;accent(DRAW);}
 }
 run.jobs|=bit;run.silver+=earned;smiths++;
 if(smithDone){checkpoint();return;}
 if(winchJob){winchJob=0;mode(RAIN);depart(1);return;}
 checkpoint();camp();menu=1;tell(earned?"Salma paid you for the repairs.":"Practice complete. No silver earned.");
}
// The first sound is the blade on the latch. A distinct press supplies
// the second. Resolve a very quick double tap into two audible attacks.
static void listenAtGrille(int p){
 if(!cutting&&!heard.clock)return;
 if((p&A)&&!heard.gap&&heard.clock<=TAP_LIMIT)heard.queued=1;
 if(!heard.clock){
  if(cutting!=10)return;
  heard.clock=1;silkTap(0);return;
 }
 if(heard.clock<1000000)heard.clock++;
 if(!heard.gap&&heard.clock<=TAP_LIMIT+1&&((heard.queued&&heard.clock>=11)||(assist&&heard.clock>=29))){
  heard.gap=heard.clock-1;silkTap(1);
 }
 int t=riverEcho();
 if(t==0||t==heard.gap)silkTap(t!=0);
 if(t==heard.gap&&heard.gap&&!(run.lights&REPLY)){run.lights|=REPLY;checkpoint();}
}
static void courseTick(int k,int p){
 if(state==SLUICE)listenAtGrille(p);
 dec(notice);dec(blast);dec(mirrorFlash);
 if(state==LESSON){
  dec(leap);jumpHeight();
  if((p&B)||((p&A)&&lessonDone)){setPhase(CAMPFIRE);return;}
  if(lessonDone){if(p&X){lessonDone=0;lessonWave();}return;}
  if(!curse){if(!blast)lessonWave();return;}
  if((p&SEL)&&!leap){leap=39;fx(0);}
  if(p&L){lessonDone=2;mirrorFlash=26;curse=0;fx(2);}
  else if(--curse==0){blast=23;lessonDone=altitude>.52;fx(lessonDone?4:3);}
  else if(curse==34)signalTone(1);
  if(lessonDone)scatter(rise(hero.p,1.2),JADE,28);
  return;
 }
 V d=stickMove(v(moveX(k),0,-moveY(k)));
 if(state==RAIN){
  if(riverRide>0&&riverRide<100){
   riverRide++;hero.p.z=1.4-3.8*smooth(.01f*riverRide);
   if(run.route==3){hero.step+=.12;hero.speed=.47;hero.p.y=.15*fabsf(sinf(riverRide*PI/25));}
   if(riverRide==100){hero.p.y=0;fx(4);}
   return;
  }
  travel(d,k);hero.p.x=clamp(hero.p.x,-3.52f,3.52f);
  if(run.route){
   hero.p.z=clamp(hero.p.z,-5.7f,-2.36f);
   if(closeTo(v(0,0,-3.9)))setPhase(TUTOR);
  }else{
   hero.p.z=max(hero.p.z,1.28f);
   if(closeTo(dock(0))){
    if(p&A){winchJob=1;openSmith();}
    else if(p&X){if(run.seals){run.seals--;depart(2);}else tell("No seal. Repair the winch or take the east bank.");}
   }else if(closeTo(dock(1))&&(p&A))depart(3);
  }
  return;
 }
 if(state==GATE&&pathTicks){if(++pathTicks>=90){if(preview)endVisit();else setPhase(CAMPFIRE);}return;}
 if(cutting){
  cutting++;dec(hero.atk);
  if(cutting==11){fx(2);scatter(rise(lever(),1.1),JADE,48);}
  if(cutting==29){cutting=0;if(state==GATE){pathTicks=1;fx(6);}else{sluiceOpen=1;run.phase=STAIRS;checkpoint();fx(6);}}
  return;
 }
 if(sluiceOpen&&state==SLUICE&&sluiceOpen<90){sluiceOpen++;return;}
 V prev=hero.p;travel(d,k);limitCrossing(prev);
 if(state==GATE||!sluiceOpen){
  hero.p.z=max(hero.p.z,-4.15f);
  if(closeTo(lever())&&(p&A)){hero.ang=yaw(sub(lever(),hero.p));hero.atk=27;combo=0;cutting=1;fx(0);}
 }else if(closeTo(v(0,0,-6.46))&&hero.p.z<-6.05){
  if(preview){titleScreen();tell("Rain Court complete. Campaign unchanged.");}else setPhase(CAMPFIRE);
 }
}
