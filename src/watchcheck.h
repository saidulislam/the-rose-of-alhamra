static void tapWatch(int key){update(0);update(key);}
static void testWatch(void){
 assert(testing);
 run=fresh;run.silver=44;run.chapter=5;run.knowledge=21;run.vials=3;
 Journey keep=run;titleScreen();checkpoint();
 watchBook=1;loop(i,3)remove(vowPath(i));watchBook=0;
 tapWatch(L);assert(ledger&&watchBook);tapWatch(B);assert(!ledger);
 tapWatch(R);assert(ledger&&!watchBook);
 tapWatch(X);assert(ledger&&watchBook);
 selection=0;tapWatch(A);assert(watching&&preview&&duel);
 hero.hp=61;potions=0;focus=13;vowFinish();tapWatch(A);
 assert(known&&hero.hp==106&&potions==0&&focus==13&&run.blade==0&&watchLeg==1);
 hero.hp=71;vowFinish();tapWatch(X);assert(!known&&hero.hp==71&&run.blade==1&&focus==100&&watchLeg==2);
 // A heal cannot conceal a later hit, even if HP is above entry life.
 potions=1;tapWatch(Y);assert(hero.hp==121&&undamaged);
 shield=0;curse=1;castLength=64;magicType=2;update(0);
 assert(hero.hp==100&&hero.hp>watchHp&&!undamaged);
 mode(LOST);tapWatch(A);
 assert(watchLeg==0&&potions==1&&!run.blade&&hero.hp==125&&!watchTime);
 tapWatch(START);tapWatch(B);assert(ledger&&watchBook&&!watching&&!preview);
 assert(!memcmp(&run,&keep,sizeof run)&&!laurels[0].ticks);
 int won=0;
 for(int i=0;i<7;i++){
  selection=i;tapWatch(A);
  for(int j=0;j<3;j++){
   assert(state==PLAY&&ch==watchOrder[i][j]&&watching&&watchLeg==j);
   for(int t=0;t<6000&&(state==PLAY||state==FINALE);t++)update(trialInput());
   printf("Watch %d leg %d state %d life %d vials %d ticks %d\n",i,j,state,hero.hp,potions,watchTime);
   if(state!=CLEAR)break;
   if(j<2)tapWatch(hero.hp<74?A:X);
   else{assert(!vowError&&laurels[i].ticks==watchTime);won++;}
  }
  tapWatch(B);assert(ledger&&watchBook&&!watching&&!preview&&!memcmp(&keep,&run,sizeof keep));
  loadGame();assert(!memcmp(&keep,&run,sizeof keep));
 }
 printf("Night Watch routes won %d of 7\n",won);
 assert(won==7);
 loop(i,7)assert(laurels[i].ticks&&laurels[i].marks);
 tapWatch(X);loop(i,7)assert(!laurels[i].ticks);
 tapWatch(X);loop(i,7)assert(laurels[i].ticks);
 loop(i,3)remove(vowPath(i));
 tapWatch(B);assert(!watchBook&&!ledger);
 puts("PASS Watch routes, carry, forge, recovery, loss, isolation and best times");
}
static void testCouncil(void){
 for(int route=1;route<=3;route++)for(int seals=2;seals<=3;seals++){
  run=fresh;run.chapter=6;run.route=route;run.seals=3;run.mirror=run.rift=1;run.blade=1;
  camp();if(seals==2){menu=2;trade();assert(run.seals==2&&run.silver==26);}
  checkpoint();loadGame();resumeGame();assert(run.seals==seals);
  startFight();int found=0;
  for(int t=0;t<6000&&(state==PLAY||state==FINALE);t++){
   update(trialInput());
   if(rallyTicks&&!found){assert(!warded()&&exposed>110);found=1;}
  }
  assert(state==CLEAR&&run.chapter==7&&found==(seals==3));
  loadGame();assert(council()==found);
  resumeGame();for(int t=0;t<1600&&state!=ENDING;t++)update(trialInput());
  assert(state==ENDING&&run.chapter==8);
  loadGame();assert(run.chapter==8&&council()==found);
 }
 puts("PASS two and three seals, six tower paths, ward break, rescue and ending after reload");
}
