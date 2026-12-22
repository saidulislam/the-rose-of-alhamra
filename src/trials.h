int testRoute=1,testSide;
static int visitInput(int side){
 if(ch==6)side=1;
 if(pathChoice){
  if(closeTo(north()))return pathTicks>=40&&!(old&A)?A:0;
  return B|aimTo(sub(north(),hero.p));
 }
 if(pathAction){
  if(ch==1&&side==1)return pathTime<25?RIGHT|B:0;
  if((ch==3||ch==4)&&side==1)return A;
  if(ch==3)return pathTime==54?L:0;
  if(ch==5&&side==2)return pathTime==38?(pathStep?A:X):0;
  return 0;
 }
 if(closeTo(station(side))){
  int key=side==1?A:ch==3?L:ch==4?R:ch==5?X:A;
  return old&key?0:key;
 }
 return B|aimTo(sub(station(side),hero.p));
}
int wonTrials,rests,walks;
int trialInput(){
 if(state==PLAY&&ground[0].time)return (old&B)?0:B;
 if(state==TITLE)return overture?(age==24||age==52?A:0):age==3?A:0;
 if(state==EXPLORE)return visitInput(testSide?testSide:(ch==3||ch==5?2:1));
 if(state==CLEAR&&age==3){wonTrials++;printf("Victory %d of 7, life %d, saved chapter %d\n",ch+1,hero.hp,run.chapter);}
 if(state==RAIN||state==SLUICE||state==GATE){
  V goal=state==RAIN?(run.route?v(0,0,-3.9):dock(testRoute==3)):state==SLUICE&&sluiceOpen?v(0,0,-6.45):lever();
  if(state==RAIN&&run.route&&riverRide<100)return 0;
  if(closeTo(goal)&&!(state==RAIN&&run.route)&&!(state==SLUICE&&sluiceOpen))return (old&(A|X))?0:state==RAIN&&testRoute==2?X:A;
  return B|aimTo(sub(goal,hero.p));
 }
 if(state==LESSON)return lessonDone?((old&A)?0:A):curse==23?SEL:0;
 if(state==TRAIL){V delta=sub(threadPoint(),hero.p);if(cutting)return 0;
 if(run.chapter==7&&len(delta)<2.15)return !silkCount||signalTime>=30?A:0;
 return B|(fabsf(delta.x)>.24?(delta.x>0?RIGHT:LEFT):0)|(fabsf(delta.z)>.24?(delta.z>0?DOWN:UP):0);}
 if(state==FORGE)return abs(hammer()-300)<20&&!(old&A)?A:0;
 if(state==CAMP){
 int want=0;
 if(ch==1&&!smiths)want=1;
 else if(run.seals&&!(testRoute==2&&ch==1))want=2;
 else if(!ch&&!known)want=5;
 else if(ch==2&&!run.mirror)want=6;
 else if(ch==3&&run.blade<1)want=4;
 else if(ch==4&&!run.rift)want=7;
 else if(ch==5&&run.vials<4&&run.silver>=8)want=3;
 else if(ch==6&&!known)want=5;
 if(age%2==0||age<=3)return 0;
 return menu==want?A:DOWN;}
 if(state==PLAY){
 if(curse&&run.mirror&&focus>=30&&!spellLock&&curse<=41)return L;
 if(ch>=4&&run.rift&&!spellLock&&focus>=45&&age==12)return R;
 if(curse&&curse==19&&magicType==2)return SEL;
 if(curse&&curse==11&&magicType==1)return B;
 return bot();}
 if(state==LOST&&age==5)rests++;
 return bot();
}
void unitTrials(){
 run=fresh;camp();menu=1;trade();
 for(int i=0;i<3;i++){age=37;update(A);update(0);}
 if(run.silver!=31)exit(61);
 menu=5;trade();if(!known||run.silver!=21)exit(62);
 menu=3;trade();if(run.vials!=3)exit(63);
 run.chapter=3;run.mirror=1;run.rift=1;checkpoint();run=fresh;loadGame();
 if(!run.mirror||run.chapter!=3||run.silver!=13)exit(64);
 startFight();hero.hp=36;combat(Y,Y);if(potions!=2||hero.hp!=86)exit(65);
 curse=30;castLength=45;magicType=1;magic(L,L);if(!returned||curse)exit(66);
 spellLock=0;focus=100;magic(R,R);if(!phased||focus!=61)exit(67);
 startFight();curse=1;magicType=2;shield=0;hero.hp=2;magic(0,0);if(state!=LOST)exit(68);
 startFight();if(potions!=3||hero.hp!=125)exit(69);
 curse=18;magicType=2;magic(SEL,SEL);loop(i,17)magic(0,0);if(hero.hp!=125)exit(70);
 startFight();curse=1;magicType=1;rune=v(5,0,5);magic(0,0);if(hero.hp!=125)exit(71);
 startFight();combat(L|R,L|R);if(!storm)exit(72);
 puts("PASS forge, economy, save round trip, medicine, death, retry, Mirror, Rift, wave, pillar and Storm");
 run=fresh;checkpoint();titleScreen();old=frame=smiths=returned=phased=0;
}

// Gallery playback must never write a checkpoint or modify inventory.
void motionTrials(void){
 Journey seed=run;
 for(int j=0;j<7;j++){
  titleScreen();old=0;update(X);update(0);
  for(int i=0;i<=j;i++){update(X);update(0);}
  update(SEL);
  if(state!=FINALE||cut!=j||!replay)exit(74);
  int ticks=0;
  while(state==FINALE&&ticks++<200){
   Acting a=scenePose(0,age),b=scenePose(1,age);
   if(fabsf(len(a.grip.axis)-1)>.001||fabsf(len(b.grip.axis)-1)>.001)exit(75);
   if(age==firstBind()||(age==41&&(cut==3||cut==6))||(age==63&&cut==6)){
    V mark=meetAt(age);
    for(int k=0;k<2;k++){
     Pose q=k?b.grip:a.grip;
     float u=(len(sub(mark,q.hand))-.143)/steels[q.kind].length;
     if(u<0||u>1||len(sub(bladePoint(q,u),mark))>.008f)exit(76);
    }
   }
   update(0);
  }
  if(state!=STUDY||memcmp(&run,&seed,sizeof seed))exit(77);
 }
 for(int d=0;d<4;d++){
  ch=0;wave(0,0);old=0;hero.p=zero;
  loop(i,15)update((1<<d)|(i?0:B));
  if(fabsf(len(hero.p)-2.55f)>.002)exit(78);
 }
 puts("PASS gallery 7/7, crossed blades within 8 mm, four dodges 2.55 m");
 frame=old=0;run=seed;titleScreen();
}
