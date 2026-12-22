static int stealAt(int ticks){
 if(state==PLAY&&ground[0].time)return control(2,0);
 if(state==EXPLORE)return visitInput(1);
 if(state!=PLAY||ch!=4||orders.secured)return control(2,0);
 Actor*b=mob+1;
 if(orders.remaining){
  V to=sub(orders.place,hero.p);
  if(len(to)<.59f)return 0;
  return aimTo(to);
 }
 if(!secondPhase&&b->hp>b->maxhp/2)return control(2,0);
 int t=threatId();
 if(t>1&&guardWindow()&&!guard&&!recover)return X|aimTo(sub(mob[t].p,hero.p));
 if(!leap&&curse&&magicType==2&&curse<25)return SEL;
 if(curse&&magicType==1&&curse<25&&len(sub(hero.p,rune))<1.66f)return aimTo(cross(dir(b->ang),up));
 if(b->wind){
  if(b->wind==ticks)return B|aimTo(mul(orders.side,dot(orders.side,hero.p)>0?-1:1));
  return 0;
 }
 if(b->atk||dash)return 0;
 V to=sub(b->p,hero.p);
 return len(to)>2.26f?aimTo(to):hero.hp<65&&potions?Y:0;
}
static int stealInput(void){return stealAt(19);}
static void dispatchCheck(void){
 preview=duel=ledger=assist=0;
 loop(t,6){
  freshBattle(4);secondPhase=1;
  mob[1].p=zero;mob[1].ang=PI;
  duel=t==0;markThrust(mob+1);duel=0;
  mob[1].p=v(0,0,t==3?.62f:1.5f);
  hero.p=v(t==1?.4f:1.76f,0,t==2?4.f:2.1f);
  spillOrders();
  if(t<4){assert(!orders.remaining);continue;}
  assert(orders.remaining==240&&!orders.secured);
  if(t==4){hero.p=v(5,0,0);loop(i,240)recoverOrders();assert(!orders.remaining&&!orders.secured);continue;}
  hero.p=orders.place;altitude=.75f;loop(i,27)recoverOrders();assert(!orders.secured);
  altitude=0;recoverOrders();assert(orders.secured&&!(run.knowledge&32));
  mode(LOST);old=0;update(A);assert(!orders.secured&&!orders.remaining&&!(run.knowledge&32));
 }
 int got=0;
 for(int seed=0;seed<12;seed++){
  freshBattle(4);srand(42+seed);int dropped=0,claimed=0;run.blade=seed%3;assist=seed/6;int ticks=seed%6*2+13;
  for(int i=0;i<4000&&state!=CLEAR&&state!=LOST;i++){
   update(stealAt(ticks));
   if(orders.remaining&&!dropped)dropped=i;
   if(orders.secured&&!claimed)claimed=i;
  }
  printf("Dispatch seed %d state %d hp %d drop %d secured %d\n",seed,state,hero.hp,dropped,claimed);
  if(claimed&&state==CLEAR){
   assert(claimed>dropped&&run.chapter==5&&(run.knowledge&32));
   run=fresh;loadGame();assert(run.chapter==5&&run.knowledge==32);
   startFight();if(!assist)assert(known&&parryTicks(1)==7&&steelWind(mob+1)==48);
   got++;
  }
 }
 assist=0;assert(got==12);
 puts("PASS Bashir sidestep, missed lane, short charge, timeout, aerial contact, retry and saved orders");
}
