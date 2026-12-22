#include "command.h"
#include "pledge.h"
#include "floorplay.h"
void damageAt(Actor*a,int dmg,V push,int c,V at,int melee){
 if(!a->hp||heldBack(a-mob))return;
 // In the mirror hall the third consecutive cut rebounds. Waiting out
 // the double echo (or stepping off line) gives Zayd the next opening.
 if(ch==5&&a==mob+1&&melee&&!ground[1].time){
  if(echoWait){scatter(at,VIO,17);signalTone(0);echoWait=0;echoBeat=0;exposed=0;return;}
  if(++echoBeat>=2){echoWait=42;echoBeat=0;echoAnswer=combo;}
 }
 int braced=a==mob+1&&!exposed&&!ground[1].time;
 // The opening guard breaks on a timed catch or a clean sidestep.
 // Nadir's ward drops only when the crest is cleared or reversed.
 if(braced&&(ch<=3)){
  burst(at,push,.79f,0xff892e);cueSteel(WALL_STOP,combo+ch);scatter(at,ch==2?VIO:WHITE,9);fx(4);return;
 }
 if(braced)dmg=max(1,dmg/(ch>=4?5:3));
 a->hp=max(0,a->hp-dmg);a->hurt=13;
 float weight=melee?((float[]){.91f,1.02f,1.55f})[combo]:1.12f;
 if(dmg<10)weight*=.64f;
 receive(a-mob,push,at,weight,melee?(combo==1?-1:1):0);
 if(melee)thump(lunging()?2:combo);
 burst(at,push,weight,melee?0xff963b:c);if(melee&&weight>1.3f)cueAir(BREAKER);scatter(at,c,19);shake=4;focus=min(100,focus+6);
 if(!a->hp){
 int id=a-mob,prone=ground[id].time;
 dropActor(id,1);alive--;kills++;a->wind=a->atk=0;fx(2);
 if(ch==6&&alive==1&&mob[1].hp){
  Actor*z=mob+1;
  // He waits on his fighting mark. Release the ward in place.
  z->ang=yaw(sub(hero.p,z->p));z->delay=44;magicWait=76;exposed=0;
  if(council()){
   // A single opening, after every escort has fallen. The summons does
   // not skip the fight or cancel the second phase.
   rallyTicks=exposed=126;magicWait=142;z->delay=122;z->stagger=32;
   signalTone(1);tell("The watch answers!   A   Strike Zahir");
  }else tell("The ward falls. Face Zahir.");
 }
 // A remaining guard can take the tail of the same attack just
 // after the captain's cinematic. Finish it on the court, preserving
 // the original reward time, instead of staging a second duel.
 if(prone){
  // Never resurrect a grounded victim for a standing finisher.
  ground[id].landed=1;balance[id]=(Balance){0};
  if(!alive){guardExit=67;lastLow=1;queue=chain=answerTicks=curse=0;}
  burst(at,push,1.5f,GOLD);cueAir(BREAKER);impact=6;
 }else if(!alive&&state==PLAY&&!duel&&a!=mob+1&&cut==ch&&fallen==1&&
    age>=fightAge&&age-fightAge<24&&melee&&!leap&&!dash){
  guardExit=cuts[7].end;queue=chain=answerTicks=curse=0;
 }else if((a==mob+1||!alive)&&state!=FINALE)beginCut(a-mob,0);}
 else if(!braced&&(!a->wind||combo==2||c==JADE)&&!a->atk){a->stagger=14;a->wind=0;a->delay=20;}
}
void strike(Actor*a,int dmg,V push,int c){damageAt(a,dmg,push,c,rise(a->p,1.27),0);}
float cap(float a,float b){return a>b?b:a;}
void bound(Actor*a){
 if(ch==6){V offset=sub(a->p,princessPos);if(len(offset)<1.5)a->p=along(princessPos,len(offset)>.01?unit(offset):v(0,0,1),1.5);}
 float d=len(a->p);if(d>6.85f)a->p=mul(a->p,6.85f/d);
 // At the tower, a projection onto the rail can put a fighter straight
 // back through Layla. Use the nearer intersection of the two circles.
 if(ch==6&&dot(sub(a->p,princessPos),sub(a->p,princessPos))<2.24998f){
  float r=len(princessPos);
  if(r>5.35f&&r<8.35f){
   V radial=unit(princessPos),tangent=cross(up,radial);
   float x=(6.85f*6.85f-2.25f+r*r)/(2*r);
   float y=sqrtf(max(0.f,6.85f*6.85f-x*x));
   a->p=along(mul(radial,x),tangent,dot(tangent,a->p)<0?-y:y);
  }
 }
}
// Project spacing constraints repeatedly, including at the ring boundary.
static void separate(void){
 for(int pass=0;pass<6;pass++){
  int moved=0;
  loop(i,count+1){
   Actor*a=mob+i;if(!a->hp)continue;
   int fixed=heldBack(i)||ground[i].time;
   if(!fixed)bound(a);
   loop(j,i){
    Actor*b=mob+j;if(!b->hp)continue;
    int fixedB=heldBack(j)||ground[j].time;if(fixed&&fixedB)continue;
    V d=sub(a->p,b->p);float sep=(!a->hp||!b->hp)?.81f:j?1.08f:dash?1.03f:1.37f;
    if(dot(d,d)>=sep*sep)continue;
    float l=len(d);V away=l>.0001?mul(d,1.f/l):dir(i*2.39996f);
    float w=fixed?0:fixedB?1:j?.5f:dash?.15f:.52f;
    a->p=along(a->p,away,(sep-l)*w);b->p=along(b->p,away,-(sep-l)*(1-w));
    if(!fixed)bound(a);
    if(!fixedB)bound(b);
    if(l+.001f<sep)moved=1;
   }
  }
  if(!moved)break;
 }
}
#include "dispatch.h"
#include "magic.h"
void combat(int k,int p){
 session++;
 float ax=moveX(k),az=moveY(k);
 V move=stickMove(add(mul(dir(camYaw+PI/2),ax),mul(dir(camYaw),az)));
 V prior[N+1];loop(i,count+1)prior[i]=mob[i].p;
 int down=ground[0].time!=0;
 if(down){if(p&B)ground[0].request=1;move=zero;p=k=queue=0;}
 else p=readCommands(p,move);
 if(impact){impact--;return;}
 loop(i,count+1)groundStep(i,p);
 dec(insight);dec(rival.memory);dec(rival.remaining);
 rememberMotion();respond();
 if(echoWait&&ch==5&&mob[1].hp&&(--echoWait==0||(p&B&&!cool))){
  meetTask(5);echoWait=0;exposed=90;scatter(rise(mob[1].p,1.4),JADE,18);fx(4);
 }
 int previousCast=curse;
 magic(k,p);if(state!=PLAY)return;
 if(ch==2&&mirrorFlash==26){reflectedPhase=previousCast;reflectedOrigin=hero.p;}
 dec(guard);dec(cool);dec(dash);dec(shield);dec(storm);dec(recover);dec(hero.hurt);dec(shake);dec(chain);dec(queue);dec(hero.atk);
 if(!hero.atk){riposteId=0;ground[0].low=0;}
 int counter=0;
 if(answerTicks){
  if(!mob[answerId].hp||riftFlash==22||mirrorFlash==26||(p&X))answerTicks=0;
  else if(p&B){
   // Peel away from the bind, banking focus without spending a dodge.
   focus=min(100,focus+20);cool=0;answerTicks=0;counter=-1;
   scatter(rise(hero.p,1.1f),JADE,14);fx(5);
  }else if(queue){
   counter=answerId;answerTicks=chain=0;
  }else answerTicks--;
 }
 if((p&B)&&!cool){releasePart();accent(DRAW);dash=15;shield=20;cool=counter<0?0:32;roll=inputBuffer.defenseAim;showHand(ESCAPE,roll);hero.atk=guard=queue=chain=0;fx(0);}
 if(!dash&&(p&X)&&!recover){
  releasePart();
  guard=16+(assist?3:0);recover=26;hero.atk=queue=chain=0;fx(4);
  guardDir=inputBuffer.defenseAim;showHand(SHELTER,zero);
  guardId=threatId();catchId=guardWindow()?guardId:0;
 }
 if(guard)hero.ang+=wrap(yaw(guardDir)-hero.ang)*.48f;
 if((p&Y)&&potions&&hero.hp<125){potions--;hero.hp=min(125,hero.hp+50);fx(5);scatter(rise(hero.p,.7),JADE,26);}
 if(p&RT){
 if(focus>=50&&!storm){storm=32;cueAir(BREAKER);focus-=50;shield=30;fx(3);
 loop(i,count){Actor*a=&mob[i+1];V v1=sub(a->p,hero.p);if(a->hp&&!heldBack(i+1)&&len(v1)<4.1)strike(a,32,unit(v1),JADE);}
 if(state==FINALE)return;}}
 if(queue&&!guard&&!hero.atk&&!dash){
 continued=chain>=15&&combo<2;queue=hitMask=hitsSwing=turnChecked=0;combo=chain?(combo+1)%3:0;
 pierce=combo==1&&len(inputBuffer.attackAim)>.44f;
 showHand(FLOURISH,zero);hero.atk=duration(combo);chain=pierce?0:hero.atk+16;
 float best=99;V target=dir(hero.ang);
 loop(i,count){Actor*a=&mob[i+1];if(!a->hp||heldBack(i+1))continue;V delta=sub(a->p,hero.p);
 float score=len(delta)-dot(unit(delta),inputBuffer.attackAim)*1.55f;
 if(score<best){best=score;target=unit(delta);}}
 if(ch==5&&echoCount<2){echoSequence[echoCount++]=combo;}
 riposteId=counter>0?counter:0;
 if(riposteId)target=unit(sub(mob[riposteId].p,hero.p));
 int low=lowTarget();
 if(low&&!riposteId){ground[0].low=low;combo=pierce=chain=0;hero.atk=duration(0);target=unit(sub(mob[low].p,hero.p));}
 headingGoal=yaw(target);fx(combo==0?0:combo==1&&!pierce?8:9);}
 if(hero.atk&&swingTime()<=.21f){int left=(int)(duration(combo)*.21f)-(duration(combo)-hero.atk)+1;
 hero.ang+=wrap(headingGoal-hero.ang)/max(1,left);}
 if(dash){
 float t=(15-dash)/15.f;
 float slide=2.55f*(smooth(t+1.f/15)-smooth(t));
 hero.p=along(hero.p,roll,slide);
 }
 else{
 if(!hero.atk&&!guard&&len(move)>.1)hero.ang+=wrap(yaw(move)-hero.ang)*.32;
 if(ground[0].low)move=zero;
 hero.p=along(hero.p,move,hero.atk?.025f:guard?.034f:.076f);
 if(hero.atk){
 if(hero.atk==duration(combo)-(combo==2?8:4))cueAir(combo==2?AIR_HEAVY:AIR_EDGE);
 float t=swingTime(),dt=1.f/duration(combo);
 float lunge=(combo==2?.42f:.34f)*(ease(t,.09f,.395f)-ease(t-dt,.09f,.395f));
 if(lunging())lunge=1.11f*(ease(t,.145f,.51f)-ease(t-dt,.145f,.51f));
 if(!ground[0].low)hero.p=along(hero.p,dir(hero.ang),lunge);
 else{
  V lane=sub(mob[ground[0].low].p,hero.p);
  float advance=min(max(0.f,len(lane)-1.49f),lunge);
  hero.p=along(hero.p,unit(lane),advance);
 }}}
 stumble(0,prior[0]);
 separate();
 hero.speed+=(len(move)-hero.speed)*.28;hero.step+=hero.speed*.198f;
 if(hero.atk){
 int f=duration(combo)-hero.atk;
 if(f>2&&swingTime()<.78f){
 loop(i,count){Actor*a=&mob[i+1];if(!a->hp||heldBack(i+1)||(hitMask&(1<<i)))continue;
 V at;int low=ground[0].low;
 if(low){
  if(low!=i+1||f!=13||!lowOpen(low)||len(sub(hero.p,a->p))>1.76f)continue;
  at=rise(a->p,.24f);
 }else if(ground[i+1].time||!contact(0,i+1,&at))continue;
 hitMask|=1<<i;int before=a->hp;
 V impulse=unit(sub(a->p,hero.p));
 int riposte=i+1==riposteId;
 int damage=(combo==2?38:lunging()?34:combo==1?23:18)+4*run.blade;
 if(riposte)damage+=23+8*(i==0&&known);
 if(low)damage=a->hp;
 damageAt(a,damage,impulse,riposte?JADE:GOLD,at,1);
 if(a->hp<before){
  if(riposte){ringSteel(2);meetTask(3);}
  if(!i&&rival.tactic==SHELTER)readReward();
  if(combo==2&&alive==1&&a->hp>0&&swingTime()<.42f)turnChecked=1;
  if(!low)contactDuet(0,i+1,0,at);
  hitsSwing++;landed++;recordHit=max(recordHit,hitsSwing);
  scatter(at,WHITE,10);fx(combo==2||lunging()?10:1);
 }else if(!guard){
  contactDuet(0,i+1,1,at);
  receive(0,mul(impulse,-1.f),rise(hero.p,1.3f),.51f,combo==1?-1:1);
  fx(2);
 }
 impact=low?6:combo==2?4:lunging()?3:2;
 if(state==FINALE)return;}}}
 int threats=!!curse,overlap=curse&&curse<13;
 for(int id=1;id<=count;id++){
  Actor*a=mob+id;
  dec(a->hurt);if(a->fall>1)a->fall--;dec(a->stagger);dec(a->atk);dec(a->delay);
  if(!a->hp||heldBack(id)||ground[id].time)continue;
  if(!a->atk)ground[id].low=0;
  int captain=id==1;
  V d=sub(hero.p,a->p);float rangeTo=len(d);V unitD=unit(d);
  float speed=0;
  int driving=captain&&ch==4&&secondPhase;
  if(driving&&(a->wind||(a->atk>10&&a->atk<22))){
   int phase=a->wind?1-a->wind:22-a->atk;
   a->p=along(a->p,dir(a->ang),keeperDrive(phase)-keeperDrive(phase-1));
  }
  if(a->wind){
   threats++;if(a->wind<13)overlap++;
   if(--a->wind==0){
    a->atk=22;ground[id].low=ground[id].target&&lowOpen(0);a->delay=(captain?captainBeat[ch].rest:53)+rand()%15;fx(8);
   }
  }else if(a->atk>10){
   if(a->atk>17&&!driving){
    float step=captain&&ch==4?.079f:captain&&!ch?.071f:.044f;
    a->p=along(a->p,dir(a->ang),step);
   }
   if(stumble(id,prior[id]))continue;
   V at;
   if(ground[id].low){
    if(a->atk==12&&lowOpen(0)&&rangeTo<1.85f){
     hero.hp=0;if(duel)undamaged=0;
     burst(rise(hero.p,.24f),unitD,1.5f,GOLD);cueAir(BREAKER);fx(7);
     dropActor(0,1);defeatHold=44;curse=0;return;
    }
   }else if(!ground[0].time&&contact(id,0,&at)){
    if(captain)orders.armed=0;
    int aligned=guard&&dot(guardDir,mul(unitD,-1))>(assist?.12f:.38f);
    if(aligned&&catchId==id){
     // One guard may bind one blade. Reward technique with an opening and
     // focus. Healing is reserved for supplies, not chained invulnerability.
     if(captain&&rival.tactic!=SHELTER)readReward();
     startBind(id);ringSteel((ch+id+parries)&1);cueSteel(a->type==1?BEAT_BACK:GLIDE,id+parries+ch);guard=0;a->atk=0;
     if(captain&&ch!=1&&ch!=2)exposed=(ch?70:104)+known*24;
     answerId=id;answerTicks=answerLength();queue=0;
     if(id==1&&canSignal())accordWait=SIGNAL_LIMIT;
     // A second guard or an old buffered cut cannot spend the choice.
     inputBuffer.defense=0;cool=0;
     if(captain){
      if(++catchCount>=2)meetTask(0);
      meetTask(6);
     }
     parries++;fx(2);accent((id+parries)%3);shield=10;impact=3;focus=min(100,focus+8);
     a->stagger=43;recover=8;
     if(state==FINALE)return;
    }else if(!shield){
     int damage=captain?captainBeat[ch].damage:12+ch;
     if(aligned){guard=0;damage=(damage+2)/3;fx(4);}
     if(duel&&damage>0)undamaged=0;
     hero.hp=max(0,hero.hp-damage);
     contactDuet(id,0,aligned,at);
     receive(0,unitD,at,aligned?.5f:.91f,a->type==1?-1:1);
     burst(at,unitD,aligned?.94f:.69f,0xff7926);hero.hurt=17;shield=13;shake=aligned?3:8;
     scatter(at,aligned?WHITE:RED,aligned?9:23);if(!aligned)fx(7);
     if(!hero.hp){dropActor(0,1);mode(LOST);return;}
    }
   }
   evadeDuet(id,unitD,rangeTo);
   if(captain&&a->atk==11&&!hero.hurt&&ch!=1&&ch!=2&&rangeTo<4.8f){
    if(ch==4)spillOrders();
    exposed=(ch?46:106)+known*20;
   }
  }else if(!a->stagger&&!a->atk){
   a->ang+=wrap(yaw(d)-a->ang)*.19f;
   int flanking=id==3&&ch==2&&(run.route==1||run.route==2)&&flankTicks<32;
   int echoReply=captain&&ch==5&&secondPhase&&echoWait;
   int ready=!flanking&&!(captain&&(curse||spellStep))&&!(captain&&ch&&magicWait<=0);
   float reach=captain&&ch==4&&secondPhase?3.06f:1.89f;
   int adapt=captain&&replyStep()&&!echoReply&&!exposed;
   if(adapt&&rival.tactic!=ESCAPE)ready=0;
   if(ground[0].time){ready=lowOpen(0);reach=1.75f;}
   if(ready&&rangeTo<reach&&(echoReply||!a->delay)&&dot(dir(a->ang),unitD)>.94f&&reserveStrike(steelWind(a),0)){
    if(captain&&ch==0)a->type=secondPhase?1:2;
    if(captain&&ch==2)a->type=1;
    if(captain&&ch==5&&(echoCount||echoReply)){
     echoCut=echoReply?echoAnswer:echoSequence[echoIndex++%echoCount];
     if(echoReply){echoWait=0;exposed=0;}
    }
    if(captain&&ch==4)markThrust(a);
    ground[id].target=lowOpen(0);a->wind=steelWind(a);signalTone(0);
   }else if(!(captain&&curse)){
    float approach=rangeTo>1.58f?.034f+ch*.002f:rangeTo<1.14f?-.024f:0;
    float side=(id%2?-1:1)*.014f;
    if(adapt)rivalStep(unitD,rangeTo,&approach,&side);
    if(flanking){flankTicks++;side=-.062f;approach=.017f;}
    V travel=add(mul(unitD,approach),mul(cross(unitD,up),side));
    // In a measured approach the fighter can see the obstacle and skirt
    // its nearest end. A lunge, flank or knockback is already committed.
    if(!flanking&&rangeTo>1.42f&&!a->hurt&&!a->stagger){
     for(int m=1;m<=count;m++)if(ground[m].dead&&ground[m].time>=34){
      V line=ground[m].line,offset=sub(a->p,mob[m].p);
      float r=floorDistance(a->p,m);
      if(r<.36f||r>1.01f||floorDistance(along(a->p,unitD,.29f),m)>=r)continue;
      V end=along(mob[m].p,line,dot(offset,line)>0?1.33f:-1.33f);
      V step=mul(unit(sub(end,a->p)),.038f);
      if(floorDistance(add(a->p,step),m)<.43f)step=mul(step,.56f);
      travel=step;break;
     }
    }
    a->p=add(a->p,travel);speed=len(travel)*22;
   }
  }
  if(stumble(id,prior[id]))continue;
  a->speed+=(speed-a->speed)*.24f;a->step+=.185f*a->speed;
 }
 maxThreat=max(threats,maxThreat);maxOverlap=max(overlap,maxOverlap);
 separate();
 if(ch==4&&hero.hp){recoverOrders();if(orders.secured)meetTask(4);}
 if(frame%40==0)focus=min(100,focus+1);
}
