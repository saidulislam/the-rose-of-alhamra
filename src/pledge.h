// Sunless Keep. An earned parry leaves a choice. Hold the decision on the
// actual bind, and require a new press so holding guard never agrees for you.

static int canSignal(void){
 return state==PLAY&&!duel&&ch==5&&run.path==2&&mob[1].hp;
}
static void grantPassage(void){
 // Chapter 6 normally uses only the first approach. The captain's key
 // opens the second. Reuse that checkpointed route until tower victory.
 run.lights|=PACT;run.chapter=6;run.phase=CAMPFIRE;run.path=2;run.vials=potions;
 checkpoint();mode(CLEAR);
}
static void standDown(void){
 int hp=hero.hp,medicine=potions;
 wave(maps[5],1);clean();mode(TRUCE);
 potions=medicine;hero.hp=hp;
 hero.p=v(0,0,1.10f);hero.ang=0;
 mob[1].p=v(0,0,-1.10f);mob[1].ang=PI;mob[1].type=0;
 // A change of shot. The reply uses her two-note signal.
}
static void answerSignal(int p){
 if(age==22||age==50)silkTap(age==50);
 if(age==204)fx(4);
 if(age>=334||(age>199&&(p&A)))grantPassage();
}
static int offerSignal(int p){
 if(!accordWait)return 0;
 if(!canSignal()||!hero.hp||answerId!=1||!answerTicks){accordWait=0;return 0;}
 if(p&X){standDown();return 1;}
 if(p&(A|B|Y|RT|L|R|SEL)){accordWait=0;return 0;}
 // Do not wind the hit-stop, cast deadlines or locomotion forward.
 if(!assist)accordWait--;
 age--;frame--;return 1;
}
