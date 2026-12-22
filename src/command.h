// Sample edges on every PLAY tick, including impact freeze. The simulation can
// stop for a clash without turning two distant shoulder taps into one chord.
typedef struct {
 int tick,shoulder,pressed,spell,defense;
 V attackAim,defenseAim;
} CombatInput;
static CombatInput inputBuffer;
// A catch opens one decision. Only edges after the bind can spend it.
// Keep the target through hit stop and the actual sweep of the riposte.
static int answerTicks,answerId,riposteId;
static int secondPhase,spellStep;
static int catchId,guardId,flankTicks;
static V guardDir;
static int guardExit;
static int echoAnswer,echoCount,echoSequence[2],echoIndex;
static void resetGround(void);
void resetCombat(void){resetGround();
 rival=(RivalRead){0};guardExit=0; pierce=0;inputBuffer=(CombatInput){0};echoAnswer=echoCount=echoIndex=echoCut=echoWait=echoBeat=0;
 answerTicks=answerId=riposteId=secondPhase=spellStep=0;
 queuedEdges=catchId=guardId=flankTicks=0;
}
int warded(void){return ch==6&&alive>1;}
static int heldBack(int i){
 return (i==1&&warded())||
  (i==3&&ch==2&&(run.route==1||run.route==2)&&mob[1].hp&&(!magicIndex||(magicIndex==1&&curse)));
}
int threatId(void){
 int id=0,best=999;
 for(int i=1;i<=count;i++){
  Actor*a=mob+i;if(!a->hp||heldBack(i))continue;
  int t=a->wind?a->wind:a->atk>10?a->atk-22:999;
  if(t<best){id=i;best=t;}
 }
 return id;
}
static int parryTicks(int id){return (assist?8:5)+(known&&id==1?2:0);}
static int answerLength(void){return 24+(assist?10:0);}
int guardWindow(void){
 int id=threatId();
 // The enemy releases at 22. At 21 the edge has covered only 1/22
 // of its sweep. contact() cannot hurt the player before 20. Accept
 // a fresh guard through this last pre-contact sample, even if two
 // simulation steps were needed for the previous displayed frame.
 if(!id)return 0;
 Actor *a=mob+id;
 return a->wind?a->wind<=parryTicks(id):a->atk==22||a->atk==21;
}
static int readCommands(int p,V move){
 CombatInput *q=&inputBuffer;
 int t=++q->tick,lr=p&(L|R);
 // A second press after the draw can already choose its follow-up.
 // Preserve the attack stick sample even if released before the link.
 if(p&A){queue=!combo&&hero.atk&&swingTime()>=.18f?max(15,hero.atk+1):15;q->attackAim=move;}
 if(p&(X|B)){
  q->defense=p&B?B:X;
  q->defenseAim=len(move)>.1f?unit(move):
   (p&B)&&answerTicks?unit(sub(hero.p,mob[answerId].p)):dir(hero.ang);
 }
 queuedEdges|=p&(SEL|Y);
 if((p&RT)||lr==(L|R)||(q->shoulder&&lr&&lr!=q->shoulder&&t-q->pressed<=3)){
  q->spell=RT;q->shoulder=0;
 }else if(lr&&!q->shoulder){
  q->shoulder=lr;q->pressed=t;
 }
 if(q->shoulder&&t-q->pressed>=3){
  if(!q->spell)q->spell=q->shoulder;
  q->shoulder=0;
 }
 if(impact)return 0;
 int result=queuedEdges|q->spell;
 q->spell=queuedEdges=0;
 // The spin recovery and thrust extension are planted. Execute a buffered defense on the
 // first free tick. A perfect parry is judged then, never retroactively.
 if(!(combo==2&&hero.atk>1&&hero.atk<=6)&&!(lunging()&&hero.atk>=10&&hero.atk<=19)){
  if((q->defense==X&&recover>1&&recover<=6)||
     (q->defense==B&&cool>1&&cool<=6))return result;
  // With Assist, keep an early tap through the last two wind-up ticks.
  // An intervening dodge still replaces it and contact is never rewound.
  if(assist&&q->defense==X&&!recover){
   int id=threatId();
   if(id&&mob[id].wind>parryTicks(id)&&mob[id].wind<=parryTicks(id)+2)return result;
  }
  result|=q->defense;q->defense=0;
 }
 return result;
}
