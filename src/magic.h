// Scripted cadence is independent of the backdrop. A reserved strike owns
// its whole contact interval, not only the first frame of its swing.
typedef struct {int tell,rest,damage,chant,cooldown;} Cadence;
static const Cadence captainBeat[]={
 {51,58,17, 0,  0}, // Harith drops his shoulder before the overhead
 {43,45,15,62,100},
 {45,46,16,64, 88}, // Nadir delays the second crest
 {39,42,17,58, 88},
 {47,49,21,56, 82},
 {35,38,17,53, 76},
 {42,40,22,52, 68}
};
// The first half teaches a single tell. After the turning point, each
// captain develops it differently. Spells reserve every deadline separately
// so a guard cannot hide a second crest under the end of a sword attack.
static const char *phaseMove[]={
 "Backhand","Pillar then wall","Undertow","Crosscurrent",
 "Long thrust","Echo counter","Closing ring"
};
static const char *spellPattern[]={"","13","22","14","","","215"};
#include "fields.h"
static void turnFight(Actor*b){
 if(secondPhase||!b->hp||b->hp*2>b->maxhp||b->wind||b->atk||curse||warded())return;
 secondPhase=1;
 signalTone(1);scatter(rise(b->p,1.55f),GOLD,18);
 // Allow the finishing stroke of a combo, then restore the ward before
 // the next cast. A linked spell opens it again only after the last beat.
 exposed=min(exposed,12);
 if(*spellPattern[ch]){magicWait=min(magicWait,14);b->delay=max(b->delay,16);}
 else{
  // The old opening closes, with a fresh full warning before contact.
  b->delay=min(b->delay,9);b->stagger=min(b->stagger,12);
  if(ch==5)magicWait=max(magicWait,95);
 }
}
int steelWind(Actor*a){
 return (a==mob+1?captainBeat[ch].tell+known*13+(secondPhase&&!ch?-10:0):42-min(ch,5)+a->type*2)+(assist?12:0);
}
static int reserveStrike(int deadline,int spell){
 int busy=0;
 if(!spell&&curse){
  if(abs(deadline-curse)<26)return 0;
  busy++;
 }
 for(int n=1;n<=count;n++){
  Actor*a=mob+n;if(!a->hp||(!a->wind&&a->atk<=10))continue;
  if(abs((a->wind?a->wind:a->atk-22)-deadline)<25)return 0;
  busy++;
 }
 return busy<(ch<3?1:2);
}
static void openCaptain(int ticks){
 Actor*b=mob+1;
 exposed=ticks;b->wind=b->atk=0;b->stagger=26;b->delay=ticks-10;
 scatter(rise(b->p,1.42f),JADE,12);fx(2);
}
void magic(int k,int p){
 dec(exposed);dec(rallyTicks);dec(mirrorFlash);dec(riftFlash);dec(spellLock);dec(warning);dec(notice);dec(blast);dec(leap);
 if((p&SEL)&&!leap){leap=39;jumps++;fx(0);}
 jumpHeight();
 Actor*boss=&mob[1];bossTime++;
 if(!ground[1].time)turnFight(boss);
 int rage=ch==6&&secondPhase;
 const char*pattern=secondPhase?spellPattern[ch]:"";
 int paired=*pattern!=0;
 if(!boss->hp||warded())curse=0;
 int chant=captainBeat[ch].chant+known*13-rage*8+(assist?14:0);
 if(ch==2&&(paired?spellStep==1:magicIndex==1))chant+=22;
 if(ch==3&&(paired?spellStep==1:magicIndex%2==0))chant+=19;
 if(ch&&boss->hp&&!ground[1].time&&!warded()&&!curse&&--magicWait<=0&&!boss->wind&&!boss->atk&&reserveStrike(chant,1)){
 magicType=paired?pattern[spellStep]-'0':ch==1?1:ch==2?2:1+((magicIndex+(ch==3||ch==6))%2);magicIndex++;
 if(magicType==EYE)chant+=22;
 castLength=curse=chant;rune=hero.p;fieldStart();fx(3);}
 // Reflect or step through one beat. A linked spell still has a reply.
 int nextBeat=paired&&curse&&pattern[spellStep+1]?spellStep+1:0;
 if(!spellLock){
 if(p&L){
 if(!run.mirror)tell("Learn Mirror at Rain Court.");
 else if(!curse)tell("Wait for a violet spell.");
 else if(focus<30)tell("Mirror needs 30 focus.");
 else {focus-=30;mirrorFlash=26;cueAir(FRACTURE);spellLock=30;shield=26;curse=spellStep=0;magicWait=94;exposed=92;
 boss->wind=boss->atk=0;returned++;if(duel)reflections|=1<<magicType;strike(boss,38+11*known,unit(sub(boss->p,hero.p)),JADE);
 boss->stagger=54;fx(2);
 if(nextBeat&&boss->hp){spellStep=nextBeat;exposed=0;magicWait=24;}}}
 else if(p&R){
 if(!run.rift)tell("Learn Rift at the Drowned Bell.");
 else if(focus<45)tell("Rift needs 45 focus.");
 else{Actor*target=boss;
 if(!target->hp||warded()){
  for(int i=2;i<=count;i++)if(mob[i].hp&&!heldBack(i)){target=mob+i;break;}
 }
 V loc=along(target->p,dir(target->ang),-1.45);
 if(len(loc)>6.76)loc=along(target->p,unit(mul(target->p,-1)),1.48);
 riftFrom=hero.p;hero.p=loc;phased++;hero.ang=yaw(sub(target->p,hero.p));hero.atk=queue=dash=guard=0;
 focus-=45;shield=24;spellLock=32;riftFlash=22;cueAir(FRACTURE);if(!curse&&paired&&spellStep)nextBeat=spellStep;
 exposed=target==boss?80:0;curse=spellStep=0;magicWait=84;
 target->atk=target->wind=0;strike(target,37+4*run.blade,dir(hero.ang),VIO);target->stagger=39;fx(3);
 if(nextBeat&&boss->hp){spellStep=nextBeat;exposed=0;magicWait=24;}}}
 }
 drift();
 if(curse==35&&magicType==2)signalTone(1);
 // Preserve a valid last-beat Mirror while checking for a shoulder chord.
 int readingMirror=curse==1&&inputBuffer.shoulder==L&&run.mirror&&focus>=30&&!spellLock;
 if(curse&&!readingMirror&&--curse==0){blast=13;magicWait=rage?46:captainBeat[ch].cooldown;fx(3);
 int hit=magicType>=WALL?inField(hero.p):magicType==1?len(sub(hero.p,rune))<1.55f:altitude<.52f;
 // A dash must actually take the feet out of a pillar, just as on the trail.
 if(!hit){meetTask(1);if(magicType==2&&altitude>=.52f)meetTask(2);}
 if(duel&&!hit&&undertow())rodePull=1;
 int follow=paired&&pattern[spellStep+1];
 if(follow){spellStep++;magicWait=16;}else spellStep=0;
 if(hit){if(duel)undamaged=0;hero.hp=max(0,hero.hp-19-ch);receive(0,unit(sub(hero.p,boss->p)),rise(hero.p,magicType==1?1.3:.68),1,0);hero.hurt=15;shield=24;shake=8;spellHits++;fx(7);
 scatter(rise(hero.p,1.13),VIO,28);if(!hero.hp){dropActor(0,1);mode(LOST);}}
 else {if(!follow)openCaptain(ch==2||ch==1?96+known*14:62);focus=min(100,focus+9);}}
}
#include "matar_surge.h"
void sorcery(){
 if(state==PLAY&&ch==4&&secondPhase&&mob[1].wind){
  // Mark the locked path. No tracking once the tell begins.
  V point=rise(mob[1].p,.065f),fw=dir(mob[1].ang),side=cross(fw,up);
  for(int i=-1;i<=1;i+=2){
   V a=along(point,side,i*.42f),b=along(a,fw,3.3f-keeperDrive(-mob[1].wind));
   plane(a,b,along(b,side,.05f),along(a,side,.05f),zero,GOLD,225);
  }
 }
 if(state==PLAY&&mob[1].hp&&(ch<=3||warded())){
  // The halves open away from the fighter as the defense breaks.
  int steel=ch==0;
  int color=exposed?JADE:steel?0xe2ad53:VIO;
  float arc=exposed?.71f:2.72f;
  float radius=exposed?.72f:.63f;
  for(int side=0;side<2;side++){
   float angle=side*PI+.012f*frame;
   V base=rise(mob[1].p,.061f);
   ring(base,radius,.034f,angle,angle+arc,color,204,18);
   ring(base,radius+.076f,.019f,angle+.06f,angle+.41f,color,246,6);
  }
 }
 if(state==PLAY&&ch==5&&echoWait&&mob[1].hp){
  V b=rise(mob[1].p,.08f);
  loop(i,2)ring(b,.85f+.11f*i,.042f,i*PI,i*PI+TAU*echoWait/42.f,VIO,216,36);
 }
 if(state==PLAY||state==LESSON){
 if(state==PLAY&&ch==2&&!assist&&!calm&&magicType==2&&!curse&&mirrorFlash>10&&reflectedPhase>0)rainSurge(1-reflectedPhase/(float)max(1,castLength),1);
 if(curse||blast){
 float t=curse?1.f-curse/(float)castLength:1.f;V base=magicType==1?rune:zero;
 if(magicType>=WALL)fieldArt(t);else{
 float r=magicType==1?1.55:7.1;
 ring(rise(base,.044),r,.066,0,TAU,VIO,237,50);
 ring(rise(base,.053),r-.18,.117,0,TAU*t,0xf986ff,241,50);
 if(magicType==1){
 disc(rise(base,.046),1.55,VIO,35+52*t);
 loop(j,16){float a=TAU*j/16+t*3;V h=along(base,dir(a),1.47),g=along(base,dir(a+.046),1.47);
 float y=curse?.17+t*t*.97:4.5;
 plane(h,g,rise(g,y),rise(h,y),zero,VIO,blast?130:70);}}
 else{
 // A pair of ripples runs into the player's boots on the delayed
 // crest. The bright ring tracks the same launch band as the jump cue.
 int safe=curse>=7&&curse<=34;
 int twin=state==LESSON?castLength>88:ch==2&&(secondPhase?spellStep==1:magicIndex==2);
 if(curse){
  int hue=safe?JADE:0xde6bff;
  float radius=clamp(curse/34.f,0.f,1.8f)*1.52f;
  V mark=rise(hero.p,.074f);if(ch==2&&!assist&&!calm)mark.y=.074f;
  ring(mark,radius,.046f,0,TAU,hue,225,32);
  if(twin)ring(mark,radius+.17f,.028f,0,TAU,hue,182,32);
  if(state==PLAY&&undertow())loop(n,3){
   float k=fmodf(t*2+n/3.f,1);
   V p=between(mark,rise(mob[1].p,.07f),k),h=unit(sub(mob[1].p,hero.p));
   V side=cross(h,up);
   plane(along(p,h,.18f),along(p,side,.14f),p,along(p,side,-.14f),zero,WHITE,210);
  }
 }
 if(ch==2&&!assist&&!calm)rainSurge(t,0);else loop(j,4){float radius=fmodf(t*7+j*1.75f,7);
 ring(rise(base,blast?.25:.065),radius,blast?.34:.041,0,TAU,0xde6bff,blast?173:112,44);}
 if(blast)disc(rise(base,.14),7,VIO,72);}}
 V caster=rise(mob[1].p,state==LESSON?.17f:2.07f);ring(caster,.32,.054,0,TAU,VIO,225,26);}
 }
 if(state==TRAIL){
 V target=threadPoint();ring(rise(target,.048),.86,.052,0,TAU,JADE,220,30);
 if(run.chapter<7)loop(i,12){float t=frame*.041f+i*.3;
 V a=rise(along(target,dir(t),.17),.33f+i*.087f),b=rise(along(target,dir(t+.3),.17),.417f+i*.087f);
 plane(a,b,along(b,right,.155),along(a,right,.155),zero,i%4?0x48cafa:WHITE,245);}
 }}
