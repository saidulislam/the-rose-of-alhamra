typedef struct{int chapter,silver,seals,blade,vials,knowledge,mirror,rift,route,jobs,phase,path,lights;} Journey;
const Journey fresh={0,12,0,0,2,0,0,0};
Journey run,original;
// Each promise is recorded in the same transaction as the route, loot or truce.
enum {ARCH=1,COURT=2,PAPER=4,PACT=8,REPLY=16};
static int overture,callAt,secondAt,replyAt;
static int watchCall,watchAge;
static int shelter(void){return run.chapter==1?ARCH:run.chapter==3?COURT:0;}
static int savedHomes(void){return !!(run.lights&ARCH)+!!(run.lights&COURT);}

enum{CAMPFIRE,LANDING,TUTOR,OUTLET,STAIRS,KNOT,PATH,PASSAGE};
int lessonDone,lessonCount,recovered,stageAge;
int ch,menu,notice,workHits,perfectHits,earned,paused,known,exposed,bossTime;
int curse,magicType,castLength,blast,magicWait,magicIndex,leap,spellLock,mirrorFlash,riftFlash,warning;
int silkCount,signalTime;
// Only the current visit remembers the player's rhythm. A saved open
// grille must resume silently and never play an unanswered call.
typedef struct{int clock,gap,queued;} RiverCall;
static RiverCall heard;
// The last reply must be visible before the first possible stair exit.
// 48 ticks + 60 ticks of lead time leave another 16 ticks to run upstairs.
enum{TAP_LIMIT=48};
static int riverResponseAt(void){return 60;}
static int canTap(void){return heard.clock>0&&heard.clock<=TAP_LIMIT&&!heard.gap;}
static int riverEcho(void){return heard.gap?heard.clock-riverResponseAt():-1;}
static float pulse(float,float,float,float);
static float lampAnswer(void){
 int t=riverEcho();
 if(t<0)return 0;
 float w=max(pulse(t,-1,3,10),pulse(t-heard.gap,-1,3,11));
 return calm?.49f*ease(t,0,12):w;
}
enum {SIGNAL_LIMIT=270};
typedef struct { V origin,forward,side,from,place; float start; int armed,remaining,limit,secured; } Dispatch;
static Dispatch orders;
static int rallyTicks,accordWait;
static int eastStair(void){return run.chapter==6&&run.path==2;}
// Zahir's own seal is awarded *after* his fight. Never count it as a vote.
static int council(void){return run.seals>=3+(run.chapter>=7);}
int trail,cutting,saveError,spellHits,returned,phased,jumps,smiths;
float altitude;
V rune,riftFrom,princessPos;
const char*msg;
const char*names[]={"Harith","Zahra","Nadir","Safiya","Bashir","Khalid","Zahir"};
const char*places[]={"Palace of Embers","Ash Gate","Rain Court","Jade Cascade","The Drowned Bell","Sunless Keep","Tower of Alhamra"};
const char*lines[]={
 "While you were on patrol, Zahir took Princess Layla. Find her before the ninth toll.",
 "A family is trapped at Ash Gate. Show a seal before entering battle.",
 "Idris knows the river. Learn Mirror or jump over Nadir's wave.",
 "The canal has risen to the roofs. Layla tied silk to a waterwheel.",
 "Who ordered the flood? Dodge Bashir's long thrust and take his orders.",
 "Your teacher guards the stair. Learn the echo to reach him without killing.",
 "Zahir needs one more toll to flood the city. Reach Layla."};
const char*secrets[]={"Catch his falling cut with X or dodge sideways and punish.",
 "Leave the circle, then dash across the wall before it rises.",
 "His second wave hangs back. Wait for the crest, then jump.",
 "Run against the current. Keep both feet inside the blue lane.",
 "Below half, dodge sideways to steal Bashir's orders.",
 "After two cuts, wait for his echo to fade or dash aside.",
 "When the last ring closes, rush to Zahir or reflect."};
int rivals[]={1,2,3,3,4,5,4},power[]={105,132,146,168,195,223,318},maps[]={0,0,3,3,1,2,2};
const char*offers[]={"Take the trail","Help Salma at the forge","Sell one seal","Buy medicine","Temper Dawn","Pay the spy","Learn Mirror","Learn Rift"};
const char*info[]={"Enter at full health. Follow the marks Layla left behind.",
 "Time three hammer blows. Earn 4 silver plus 5 per perfect strike.",
 "Keep three seals to rally the city against Zahir, or sell one now.",
 "Y restores 50 health. Carry up to five vials.",
 "Each temper adds 4 damage to each cut. Two upgrades.",
 "Reveal the second attack pattern and widen the parry window.",
 "L reflects a charging curse. Costs 30 focus.",
 "R steps behind a foe and breaks armor. Costs 45 focus."};
int prices[]={0,0,-14,8,32,10,24,38};
void tell(const char*m){msg=m;notice=130;}
#include "save.h"
#include "vows.h"
#include "letters.h"
// A paid ferryman carries Layla's message. Repairing the winch instead
// sends Salma's workers to the tower. Both survive old ROSE2 checkpoints.
static int ferrymen(void){return run.route==2;}
static int smithsReady(void){return run.route==1&&(run.jobs&128);}
void clean(){
 orders=(Dispatch){0};watchCall=watchAge=0;overture=0;
 accordWait=rallyTicks=silkCount=signalTime=0;
 pathChoice=run.path;pathTicks=pathChoice?90:0;pathStep=pathTime=pathAction=echoCut=echoWait=echoBeat=0;
 ch=min(6,run.chapter);known=(run.knowledge>>ch)&1;
 exposed=bossTime=curse=blast=magicIndex=leap=spellLock=mirrorFlash=riftFlash=warning=notice=cutting=trail=0;
 altitude=0;magicWait=65;princessPos=v(0,0,-5.8);
}
void titleScreen(){commission=noteOpen=0;say(-1);duel=ledger=watching=watchBook=readingBook=0;if(preview){run=original;preview=0;}winchJob=0;clean();wave(1,0);mode(TITLE);hero.p=zero;}
void camp(){winchJob=0;clean();wave(maps[ch],0);mode(CAMP);menu=0;hero.p=zero;}
void startFight(){
 clean();wave(maps[ch],rivals[ch]-(ch==6&&ferrymen())-eastStair());
 if(ch==6){
  if(ferrymen())tell("The skiffs drew a guard away. Two escorts remain.");
  if(smithsReady()){focus=100;tell("Salma's crew rang the forge bells. Full focus.");}
  if(eastStair())tell(ferrymen()?"Khalid and the skiffs drew two guards away. One remains.":"Khalid drew a guard away. Two escorts remain.");
 }potions=run.vials;
 hero.p=v(0,0,2.6);centre=zero;if(ch==0)camYaw=.72f;
 resetCommission();
 if(duel)vowReset();
 if(ch==2&&run.route==2){
  focus=90;hero.p=v(-2.15f,0,1.22f);centre=hero.p;
  tell("The ferryman landed you on Nadir's flank.");
 }

 // Routes affect one fight and remain in force on retry.
 if(pathChoice){
  if(ch==1){if(pathChoice==1)exposed=108;else focus=85;}
  if(ch==3){if(pathChoice==1)magicWait=125;else focus=100;}
  if(ch==4){if(pathChoice==1)magicWait=156;else{focus=95;hero.p=v(1.4,0,-.8);}}
  if(ch==5){if(pathChoice==1)exposed=104;else focus=100;}
 }
 for(int i=1;i<=count;i++){
 Actor*a=&mob[i];
 a->p=i==1?v(0,0,ch==6?-4.f:-2.25):mul(dir((i-2)*TAU/(count-1)+PI*.5),4.4);
 a->ang=yaw(sub(hero.p,a->p));a->type=i==1?((int[]){2,1,1,1,2,0,2})[ch]:(ch+i)%3;
 a->maxhp=a->hp=i==1?power[ch]+(duel?(ch==0?112:62):0):39+3*ch;a->delay=30+i*7;}
}
void beginWalk(){
 clean();wave(maps[ch],0);hero.p=v(0,0,3.4);centre=hero.p;mode(TRAIL);
}
void takeTrail(void);
// A local smith can temper Dawn once per district, in lieu of wages.
// jobs and blade already live in the same atomic checkpoint.
static int smithChoice,smithTime,smithGood,smithMarks,smithDone;
static int paidJob(void){return !!(run.jobs&(1<<ch));}
static int canQuench(void){return !winchJob&&!paidJob()&&run.silver>=10&&run.blade<2;}
static void openSmith(void){
 smithChoice=smithTime=smithGood=smithMarks=smithDone=0;
 workHits=perfectHits=0;mode(FORGE);
}
void trade(){
 int m=menu;if(!m){takeTrail();return;}
 if(m==1){openSmith();return;}
 if((m==6&&ch<2)||(m==7&&ch<4)){tell(m==6?"Reach Rain Court first.":"Reach the Drowned Bell first.");return;}
 if((m==4&&run.blade==2)||(m==5&&known)||(m==6&&run.mirror)||(m==7&&run.rift)){tell("Already acquired.");return;}
 if(run.silver<prices[m]){tell("Short of silver. Help Salma or sell a seal.");return;}
 switch(m){
 case 2:if(!run.seals){tell("Win a battle to earn a seal.");return;}run.seals--;break;
 case 3:if(run.vials==5){tell("Your medicine pouch is full.");return;}run.vials++;break;
 case 4:run.blade++;break;
 case 5:run.knowledge|=1<<ch;known=1;break;
 case 6:run.mirror=1;break;
 case 7:run.rift=1;break;}
 run.silver-=prices[m];checkpoint();fx(5);tell(m==5?secrets[ch]:"Trade complete");
}
int hammer(){return abs(age*8%1200-600);}
static int markCenter(void){return smithChoice?((int[]){300,439,178})[min(workHits,2)]:300;}
static int markWidth(void){return smithChoice?(assist?77:51):64;}
static int hotStrike(void){return abs(hammer()-markCenter())<markWidth();}
void reward(){
 if(duel){vowFinish();return;}
 if(ch==4&&orders.secured){run.knowledge|=1<<5;run.lights|=PAPER;}
 paid=commission==ch+1&&met&&!preview&&ch<6?6:0;
 commission=0;
 run.chapter=ch+1;run.silver+=12+ch*2+paid;run.seals++;run.vials=potions;run.path=0;run.phase=ch==0?KNOT:ch==1?LANDING:ch==2?OUTLET:CAMPFIRE;checkpoint();mode(CLEAR);
}
V threadPoint(){if(run.chapter>=7)return princessPos;
 return (V[]){v(1.9,0,.7),v(-1.45,0,-1.75),v(0,0,-5.4)}[min(trail,2)];}
void walk(int k,int p){
 if(cutting){
 cutting++;if(hero.atk)hero.atk--;
 if(cutting==10)scatter(along(rise(princessPos,1.024f),dir(hero.ang),-.33f),JADE,5);
 if(cutting==38){mode(FREE);hero.speed=0;}
 return;}
 float ax=moveX(k),az=moveY(k);
 V d=stickMove(v(ax,0,-az));if(len(d)>.1)hero.ang+=wrap(yaw(d)-hero.ang)*.29;
 hero.p=along(hero.p,d,k&B?.119:.078);
 if(len(hero.p)>6.82)hero.p=mul(unit(hero.p),6.82);
 hero.speed+=(len(d)-hero.speed)*.24;hero.step+=hero.speed*.2;
 V delta=sub(threadPoint(),hero.p);float dist=len(delta);
 if(run.chapter>=7){
 if(dist<2.11)hero.p=along(princessPos,dist>.001?unit(mul(delta,-1)):v(0,0,1),2.11);
 if(dist>=2.15){silkCount=signalTime=0;return;}
 if(silkCount){signalTime=min(signalTime+1,60);hero.speed*=.8f;}
 if((p&A)&&!silkCount){
  silkCount=1;hero.ang=yaw(delta);signalTone(1);

 }else if(silkCount&&((p&A)||(assist&&signalTime>=30))){
  silkCount=2;hero.ang=yaw(delta);hero.atk=23;combo=0;cutting=1;say(0);fx(0);
 }}
 else if(dist<1.15){scatter(rise(threadPoint(),.57),JADE,22);fx(4);if(++trail>=3){run.phase=CAMPFIRE;checkpoint();camp();}}
}
