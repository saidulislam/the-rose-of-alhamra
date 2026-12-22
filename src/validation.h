#undef NDEBUG

#include <assert.h>
void freshBattle(int c){
 run=fresh;run.chapter=c;run.mirror=run.rift=1;
 startFight();frame=old=returned=phased=parries=spellHits=0;srand(42);
}
static int checkInputs(void){
 testing=1;
 int tests=0;
 for(int order=0;order<2;order++)for(int freeze=0;freeze<=4;freeze++)
  for(int held=0;held<2;held++)for(int delay=0;delay<=4;delay++){
   freshBattle(4);impact=freeze;curse=castLength=45;magicType=1;
   int first=order?L:R,second=order?R:L;
   for(int i=0;i<13;i++)update((held||i==0?first:0)|(i==delay?second:0));
   if(delay<=3){assert(storm&&!returned&&!phased);}
   else if(order){assert(returned==1&&!phased&&!storm);}
   else assert(!returned&&phased==1&&!storm);
   tests++;
  }
 printf("shoulders %d accepted\n",tests);
 freshBattle(4);curse=castLength=2;magicType=2;
 update(L);update(0);update(0);update(0);assert(returned==1&&!spellHits);
 freshBattle(4);curse=castLength=45;magicType=1;
 update(L);update(START);assert(state==PAUSE);
 for(int i=0;i<50;i++)update(0);
 update(START);update(R);assert(storm&&!returned&&!phased);
 freshBattle(4);update(RT);assert(storm&&!returned&&!phased);
 freshBattle(4);impact=4;update(RIGHT|B);
 for(int i=0;i<4;i++)update(LEFT);assert(dash&&roll.x>.99f);
 freshBattle(0);hero.atk=5;combo=2;update(B);assert(!dash&&hero.atk==4);
 for(int i=0;i<4;i++)update(0);assert(dash);
 freshBattle(0);hero.atk=5;combo=2;update(X);assert(!guard&&hero.atk==4);
 for(int i=0;i<4;i++)update(0);assert(guard);
 puts("pause, RT, last-beat mirror, frozen aim, heavy buffer OK");
 for(int start=1;start<42;start++){
  freshBattle(2);curse=castLength=start;magicType=2;shield=50;
  for(int i=0;i<start;i++)update(i?0:SEL);
  assert((hero.hp==125)==(start>=7&&start<=34));
 }
 puts("wave jump safe only on 7..34, shield does not substitute.");
 for(int facing=0;facing<2;facing++)for(int start=1;start<10;start++){
  freshBattle(0);mob[1].p=v(0,0,1.03);mob[1].wind=start;
  mob[1].ang=PI;hero.ang=0;
  update(X|(facing?UP:DOWN));for(int i=0;i<23;i++)update(0);
  if((parries==1)!=(facing&&start<=5)){printf("bad facing=%d start=%d parries=%d hp=%d\n",facing,start,parries,hero.hp);return 5;}
 }
 for(int facing=0;facing<2;facing++)for(int late=0;late<4;late++){
  freshBattle(0);mob[1].p=v(0,0,1.03);mob[1].wind=1;
  mob[1].ang=PI;hero.ang=0;
  for(int i=0;i<=late;i++)update(0);
  assert(guardWindow()==(late<2));
  update(X|(facing?UP:DOWN));for(int i=0;i<23;i++)update(0);
  assert(parries==(facing&&late<2));
 }
 puts("guard 1..5 plus two release ticks, late or reversed guard fails");
 freshBattle(6);assert(warded());int hp=mob[1].hp;strike(mob+1,9999,dir(0),JADE);assert(mob[1].hp==hp);
 for(int i=2;i<=count;i++)strike(mob+i,9999,dir(0),JADE);assert(!warded()&&alive==1);
 strike(mob+1,9999,dir(0),JADE);assert(state==FINALE);
 puts("Zahir sealed through final escort");
 for(int route=1;route<4;route++){
  freshBattle(2);run.route=route;V initial=mob[3].p;
  for(int i=0;i<72;i++)update(0);
  assert((len(sub(initial,mob[3].p))>0)==(route==3));
  while(!magicIndex||curse)update(0);for(int i=0;i<25;i++)update(0);
  assert(len(sub(initial,mob[3].p))>1);
 }
 puts("route 1 & 2 delayed flank, 3 immediate");
 return 0;
}
static void checkCrossings(void){
 for(int ch0=0;ch0<=8;ch0++){
  remove("trial.sav");remove("trial.bak");
  FILE*f=fopen("trial.old","w");assert(f);
  fprintf(f,"BELL3 %d 22 3 1 2 0 1 0\n",ch0);fclose(f);
  loadGame();assert(run.chapter==ch0&&run.silver==22&&run.mirror&&recovered==3);
  resumeGame();assert(state==(ch0==8?ENDING:ch0==7?TRAIL:CAMP));
 }
 remove("trial.old");run=fresh;run.chapter=2;run.phase=LANDING;checkpoint();
 run.route=2;checkpoint();
 FILE*f=fopen("trial.sav","w");assert(f);fputs("ROSE1 8 82",f);fclose(f);
 loadGame();assert(run.phase==LANDING&&run.route==0&&recovered==1);checkpoint();
 puts("PASS 9 legacy checkpoints, recovery after truncated primary");
 for(testRoute=1;testRoute<=3;testRoute++){
  old=0;run=fresh;run.chapter=2;run.seals=1;setPhase(LANDING);
  for(int i=0;i<500&&!run.route;i++)update(trialInput());
  assert(run.route==testRoute&&run.silver==(testRoute==1?31:12)&&run.seals==(testRoute!=2));
  Journey paid=run;titleScreen();loadGame();resumeGame();
  assert(!memcmp(&paid,&run,sizeof run)&&riverRide==100&&state==RAIN);
  for(int i=0;i<150&&state==RAIN;i++)update(trialInput());
  assert(state==LESSON);loadGame();resumeGame();assert(state==LESSON);
  update(0);update(L);assert(lessonDone==2&&!run.mirror&&run.silver==paid.silver);
  update(0);update(X);for(int i=0;i<500&&!lessonDone;i++)update(trialInput());
  assert(lessonDone==1);update(0);update(A);assert(state==CAMP);
  update(0);menu=1;trade();for(int i=0;i<3;i++){age=37;update(A);update(0);}
  int paidOnce=run.silver;assert(paidOnce==paid.silver+19);
  update(0);menu=1;trade();for(int i=0;i<3;i++){age=37;update(A);update(0);}
  assert(run.silver==paidOnce);
  startFight();
  for(int i=0;i<3600&&state!=CLEAR&&state!=LOST;i++)update(control(1,0));
  assert(state==CLEAR&&run.phase==OUTLET);
  loadGame();resumeGame();assert(state==SLUICE&&!sluiceOpen&&run.chapter==3);
  for(int i=0;i<200&&run.phase!=STAIRS;i++)update(trialInput());
  loadGame();resumeGame();assert(state==SLUICE&&sluiceOpen==90);
  for(int i=0;i<120&&state!=CAMP;i++)update(trialInput());
  assert(state==CAMP&&ch==3);Journey before=run;
  titleScreen();old=0;update(Y);assert(preview&&state==RAIN);
  for(int i=0;i<3600&&state!=TITLE;i++)update(trialInput());
  assert(state==TITLE&&!preview&&memcmp(&before,&run,sizeof run)==0);
  loadGame();assert(!memcmp(&before,&run,sizeof run));
  printf("PASS route %d crossing, reload, two lessons, one paycheck, no-magic win, sluice, preview isolation\n",testRoute);
 }
 run=fresh;startFight();old=0;update(START);int tick=frame,when=age;
 for(int i=0;i<50;i++)update(i==20?Y:0);
 assert(assist==1&&frame==tick&&age==when);
 for(int i=0;i<59;i++)update(SEL);
 assert(!quit);update(SEL);assert(quit);
 puts("PASS pause clocks, assist, deliberate exit");quit=old=assist=0;
}
static void districtTests(void){
 // Cold resume from the last public format, including retired markers.
 const int ids[]={1,3,4,5,6};
 for(int j=0;j<5;j++){
  int chapter=ids[j];
  for(int side=1;side<=(chapter==6?1:2);side++){
   old=0;run=fresh;run.chapter=chapter;run.silver=run.vials=0;camp();trade();
   assert(state==EXPLORE&&!run.path);
   for(int t=0;t<450&&!pathChoice;t++)update(visitInput(side));
   assert(pathChoice==side&&run.path==side&&!run.mirror&&!run.rift);
   loadGame();resumeGame();assert(state==EXPLORE&&ch==chapter&&pathChoice==side&&pathTicks==90);
   for(int t=0;t<300&&state==EXPLORE;t++)update(visitInput(side));
   assert(state==PLAY&&ch==chapter);
   for(int t=0;t<3600&&state!=CLEAR&&state!=LOST;t++)update(control(1,0));
   assert(state==CLEAR&&!run.path&&run.chapter==chapter+1);
   if(chapter==6){
    loadGame();resumeGame();assert(state==TRAIL);
    for(int t=0;t<300&&state!=FREE;t++)update(trialInput());
    assert(state==FREE&&run.chapter==7);for(int t=0;t<580;t++)update(0);
    loadGame();assert(state==ENDING&&run.chapter==8);
   }
   printf("PASS %s path %d, save, reload, clear with no silver, spells or medicine\n",places[chapter],side);
  }
 }
 FILE*f=fopen("trial.sav","w");assert(f);fputs("ROSE1 5 21 1 2 4 4 1 0 3 2 6\n",f);fclose(f);
 loadGame();resumeGame();assert(state==CAMP&&ch==5&&run.silver==21&&run.blade==2&&run.mirror&&run.route==3);
 Journey snapshot=run;
 for(int j=0;j<7;j++){
  selection=j;old=0;titleScreen();update(Y);
  for(int t=0;t<6800&&state!=TITLE;t++)update(trialInput());
  assert(state==TITLE&&!preview&&memcmp(&snapshot,&run,sizeof run)==0);
  loadGame();assert(!memcmp(&snapshot,&run,sizeof run));
 }
 puts("PASS ROSE1 migration and 7 isolated title visits");selection=2;
}
static void replayTests(void){
 Journey before=run;old=0;titleScreen();update(X);update(0);update(START);
 if(state!=FINALE||!replay||!cycleCuts)exit(95);
 int mask=0,ticks=0;
 while(state==FINALE&&ticks++<1700){
  mask|=1<<cut;update(R);
 }
 if(mask!=127||cycleCuts||replay||state!=STUDY||memcmp(&before,&run,sizeof run))exit(96);
 update(0);update(START);update(0);update(B);
 if(replay||cycleCuts||state!=STUDY||memcmp(&before,&run,sizeof run))exit(97);
 printf("PASS seven sequential finishers, %d ticks, B exit, unchanged campaign\n",ticks);
 old=0;titleScreen();
}
static int checks(void){
 if(checkInputs())return 5;
 checkCrossings();districtTests();replayTests();
 int fail=0;
 for(int role=0;role<=1;role++){
  int total=0;
  for(int chapter=0;chapter<7;chapter++){
   int wins=0,n=role?12:30;
   for(int seed=0;seed<n;seed++){
    srand(role?seed+1:1);run=fresh;run.chapter=chapter;startFight();
    frame=old=parries=spellHits=jumps=0;
    for(int t=0;t<3600&&state!=CLEAR&&state!=LOST;t++)update(control(role,seed));
    wins+=state==CLEAR;
   }
   if(role?wins<n:((chapter==2||chapter==6)&&wins>3))fail++;
   printf("%s %s %d/%d\n",role?"adaptive":"fixed",names[chapter],wins,n);total+=wins;
  }
  printf("Total %s wins %d/%d\n",role?"adaptive (no purchases or medicine)":"fixed (A/9 X/30)",total,role?84:210);
 }
 return fail;
}
