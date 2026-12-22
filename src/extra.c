#define main originalMain
#include "storm.c"
#undef main
int main(){
 testing=1;
 freshBattle(0);assist=calm=0;old=0;update(START);update(0);assert(state==PAUSE);
 update(X);update(0);update(Y);update(0);assert(assist&&calm&&!settingsError);
 assist=calm=0;readSettings();assert(assist&&calm);
 FILE *bad=fopen(settingsPath(),"wb");assert(bad);fputs("R112",bad);fclose(bad);
 readSettings();assert(!assist&&!calm);
 puts("PASS saved preferences and malformed file handling");
 run=fresh;run.chapter=8;run.lights=3;run.seals=4;Journey finalSave=run;checkpoint();assert(!saveError);
 mode(ENDING);old=0;update(Y);update(0);assert(state==TRAIL&&preview);
 hero.p=rise(princessPos,0);hero.p.z+=1.5f;update(A);update(0);update(A);assert(cutting);
 for(int i=0;i<1100&&state!=TITLE;i++)update(0);
 assert(state==TITLE&&!preview&&!memcmp(&finalSave,&run,sizeof run));
 loadGame();assert(!memcmp(&run,&finalSave,sizeof run));
 selection=0;update(Y);update(0);assert(preview&&state==PLAY);update(START);update(0);update(B);update(0);
 assert(state==TITLE&&!preview&&!memcmp(&finalSave,&run,sizeof run));
 puts("PASS complete rescue replay and return from visit preserve campaign");
 freshBattle(6);
 for(int x=-80;x<=80;x++)for(int z=-80;z<=-50;z++){
  hero.p=v(.01f*x,0,.1f*z);bound(&hero);
  assert(len(hero.p)<6.8501f&&len(sub(hero.p,princessPos))>=1.4999f);
  V prior=hero.p;bound(&hero);assert(len(sub(prior,hero.p))<.0002f);
 }
 puts("PASS Tower rail and Layla clearance, 4991 cases");
 for(int j=0;j<7;j++){
  run=fresh;run.chapter=j;old=0;camp();
  update(X);update(0);assert(commission==j+1);
  update(X);update(0);assert(!commission);
  update(X);update(0);startFight();assert(commission==j+1&&!met);
  int silver=run.silver;focus=37;
  meetTask((j+1)%7);assert(!met);
  meetTask(j);meetTask(j);assert(met&&focus==(j==6?72:37));
  reward();assert(run.silver==silver+12+j*2+(j<6?6:0));
  assert(!commission&&!saveError);
  update(Y);update(0);assert(noteOpen==j+1);update(A);update(0);assert(!noteOpen&&state==CLEAR);
  loadGame();assert(run.chapter==j+1&&run.silver==silver+12+j*2+(j<6?6:0));
  titleScreen();update(R);update(0);selection=j;update(RT);update(0);
  assert(noteOpen==j+1);update(B);update(0);assert(!noteOpen&&ledger);titleScreen();
  printf("Chapter %d: widths %d %d %d. PASS choice, reward, save, letter, archive\n",j+1,uiWidth(1,letters[j].a),uiWidth(1,letters[j].b),uiWidth(1,letters[j].c));
 }
 freshBattle(0);assist=1;mob[1].wind=parryTicks(1)+2;
 assert(!(readCommands(X,zero)&X));mob[1].wind--;assert(!(readCommands(0,zero)&X));mob[1].wind--;assert(readCommands(0,zero)&X);
 puts("PASS Assist early guard buffer");
 for(int j=0;j<7;j++){
  int ok=0;
  for(int seed=0;seed<40&&!ok;seed++){
   commission=j+1;freshBattle(j);srand(seed);assist=0;
   for(int t=0;t<6000&&!met&&state==PLAY;t++){
    int action=control(2,0);
    if(j==2&&curse&&magicType==2&&curse==24&&!leap)action=8192;
    if(j==4)action=stealInput();
    if(j==5&&echoWait)action=0;
    update(action);
   }
   if(met)ok=1;
  }
  printf("Simulation %d met %d\n",j+1,ok);assert(ok);
 }
}
