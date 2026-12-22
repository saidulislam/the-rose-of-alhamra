static void testTruce(void){
 preview=duel=ledger=assist=0;
 for(int t=-2;t<6;t++){
  freshBattle(5);run.route=t>=3?t-2:1;run.path=t==-2?1:2;duel=t==-1;
  run.seals=2;run.silver=31;run.vials=2;potions=1;
  mob[1].p=v(0,0,1.03);mob[1].wind=1;mob[1].ang=PI;hero.ang=0;
  update(X|UP);loop(i,14)update(X);
  assert(parries==1&&state==PLAY);
  duel=0;
  if(t<0){assert(!accordWait);continue;}
  assert(accordWait&&alive==5);
  update(0);
  if(t==0){assist=1;int before=accordWait;loop(i,SIGNAL_LIMIT+1)update(0);assert(accordWait==before);assist=0;loop(i,SIGNAL_LIMIT)update(0);assert(!accordWait&&state==PLAY);continue;}
  if(t<3){update(t==1?A:B);assert(!accordWait&&state==PLAY);continue;}
  update(X);assert(state==TRUCE);
  for(int i=0;i<348&&state==TRUCE;i++)update(i==218&&t==4?A:0);
  assert(state==CLEAR&&eastStair());
  run=fresh;loadGame();assert(eastStair()&&run.seals==2&&run.silver==31&&run.vials==1);
  resumeGame();assert(state==CAMP);trade();
  assert(state==PLAY&&ch==6&&count==(t==4?2:3));
  mode(LOST);old=0;update(A);assert(state==PLAY&&count==(t==4?2:3));
  for(int i=0;i<3600&&state!=CLEAR&&state!=LOST;i++)update(control(1,0));
  assert(state==CLEAR&&!run.path&&run.chapter==7);
 }
 Journey snapshot=run;titleScreen();frame=old=0;selection=5;srand(42);
 update(Y);update(0);
 for(int i=0;i<1320&&state!=CLEAR;i++){
  int k=state==EXPLORE?visitInput(2):0;
  if(state==PLAY){
   if(accordWait)k=accordWait<40?X:0;
   else if(!guard&&!recover&&guardWindow())k=X|aimTo(sub(mob[threatId()].p,hero.p));
   else if(len(sub(mob[1].p,hero.p))>1.8f)k=aimTo(sub(mob[1].p,hero.p));
  }
  update(k);
 }
 assert(preview&&state==CLEAR&&eastStair());update(A);update(0);assert(state==CAMP);
 update(B);update(0);assert(!preview&&state==TITLE);loadGame();assert(!memcmp(&snapshot,&run,sizeof run));
 puts("PASS signal, guard hold, timeout, riposte/dash exits, tower routes, retry, checkpoint and preview isolation");
}
