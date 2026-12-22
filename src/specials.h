static void specials(void){
 testing=1;
 for(int j=0;j<4;j++){
  freshBattle(0);mob[1].p=v(0,0,1.03);mob[1].wind=j==3?7:5;known=j==3;
  mob[1].ang=PI;hero.ang=0;
  update(X|UP);
  for(int i=0;!answerTicks&&i<28;i++)update(0);
  assert(parries==1&&answerTicks&&mob[1].hp==power[0]);
  int f=focus;
  update(j==0?0:j==2?B:A);
  for(int i=0;i<36;i++)update(0);
  printf("choice %d %d hp left %d focus gained\n",j,mob[1].hp,focus-f);
  assert(!answerTicks&&mob[1].hp==power[0]-(j==1?41:j==3?49:0));
  if(j==2)assert(focus>=f+20);
 }
 freshBattle(6);magic(R,R);assert(phased&&warded()&&!exposed);
 freshBattle(1);curse=1;rune=hero.p;magicType=1;shield=70;magic(0,0);assert(hero.hp<125);
 for(int j=0;j<7;j++){
  freshBattle(j);Actor*b=mob+1;
  b->hp=b->maxhp/2;count=alive=1;
  b->p=v(0,0,j==4?-.33:1.00);hero.ang=0;b->ang=PI;
  const char *pattern=spellPattern[j];
  b->delay=100;if(j==5){echoWait=42;echoCount=2;echoAnswer=2;}
  if(!*pattern){
   for(int i=0;i<45&&!b->wind;i++)update(0);
   printf("%s wind %d, type %d, echo %d\n",phaseMove[j],b->wind,b->type,echoCut);
   assert(secondPhase&&b->wind&&(j!=0||b->type==1)&&(j!=5||echoCut==2));
   continue;
  }
  int casts=0;
  for(int i=0;i<480&&casts<strlen(pattern);i++){
   magic(0,0);
   if(curse==castLength-1){assert(magicType==pattern[casts]-'0');casts++;}
  }
  printf("%s %d casts\n",phaseMove[j],casts);
  assert(secondPhase&&casts==strlen(pattern));
  magic(L,L);assert(!spellStep&&!curse&&returned);
  for(int q=0;q<2;q++){
   freshBattle(j);count=alive=1;b=mob+1;b->hp=b->maxhp;
   secondPhase=1;focus=100;curse=35;spellStep=0;
   int key=q?R:L;magic(key,key);
   assert(spellStep==1&&!exposed&&!curse);
   for(int t=0;t<35&&!curse;t++)magic(0,0);
   assert(curse&&magicType==pattern[1]-'0');
  }
 }
}
