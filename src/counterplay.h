// A captain reads completed commitments only. No sampling held inputs,
// repositioning during a wind-up, or speeding up a reserved strike.
enum { FLOURISH=1, SHELTER, ESCAPE };
typedef struct { int last,memory,tactic,remaining,won,responded; V exit; } RivalRead;
static RivalRead rival;
static void showHand(int action,V heading){
 if(!readingBook||!duel||!mob[1].hp||rival.remaining)return;
 if(rival.memory&&rival.last==action&&(action!=ESCAPE||dot(heading,rival.exit)>.5f)){
  rival.responded=0;rival.tactic=action;rival.remaining=134;rival.last=rival.memory=0;
 }else{rival.last=action;rival.memory=115;}
 rival.exit=heading;
}
// Six ticks of reaction, then a brief change of line. Defensive
// fakes wait outside a wind-up so all existing parry tells stay true.
static int replyStep(void){
 return rival.remaining<=128&&rival.remaining>101;
}
static void rivalStep(V forward,float gap,float *drive,float *side){
 if(!replyStep())return;
 if(rival.remaining==128)return;
 // Different preferred exits, depth of retreat and step across a guard.
 static const struct {float flank,retreat,press,track;} style[7]={
  { .017f,.025f,.013f,.048f},{-.033f,.016f,0,.052f},
  {-.009f,.039f,-.009f,.040f},{.032f,.017f,.009f,.055f},
  { .010f,.019f,.024f,.038f},{-.026f,.032f,.010f,.053f},
  { .022f,.027f,.017f,.046f}
 };
 float flank=style[ch].flank;
 if(ch==6&&mob[1].hp*2<=mob[1].maxhp)flank=-flank;

 float envelope=sinf(PI*(128-rival.remaining)/27.f);
 if(rival.tactic==ESCAPE){
  rival.responded=1;float lean=dot(cross(forward,up),rival.exit);
  *side+=envelope*(lean*style[ch].track-*side);
 }else if(rival.tactic==FLOURISH&&gap<2.6f){
  rival.responded=1;*drive+=envelope*(-style[ch].retreat-*drive);
  *side+=envelope*(flank-*side);
 }else if(rival.tactic==SHELTER&&gap<2.4f){
  rival.responded=1;float press=gap>1.3f?style[ch].press:min(0,style[ch].press);
  *drive+=envelope*(press-*drive);*side+=envelope*(-flank-*side);
 }
}
static void readReward(void){
 if(!readingBook||!duel||!rival.responded||rival.won||!rival.remaining||rival.remaining>128)return;
 rival.won=1;focus=min(100,focus+20);
}
static const char *readCaption(void){
 if(rival.won)return "Pattern broken";
 if(!rival.remaining||!rival.responded)return "Vary your guard";
 if(rival.remaining<=101)return rival.tactic==SHELTER?"Answer with steel":"Catch the blade   X";
 return rival.tactic==ESCAPE?"Cutting off your roll":rival.tactic==SHELTER?"Waiting out your guard":"Drawing your attack";
}
