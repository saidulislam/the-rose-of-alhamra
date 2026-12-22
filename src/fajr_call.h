// Count presses on the fixed clock. No combat action can leak out of this memory.
static void patrol(void){
 titleScreen();overture=1;callAt=secondAt=replyAt=0;notice=0;
}
static void patrolTick(int p){
 if(p&(B|START)){resumeGame();return;}
 if(!callAt&&((p&A)||(assist&&age>=42))){callAt=age;silkTap(0);return;}
 if(!callAt)return;
 if(!secondAt&&((p&A)||(assist&&age-callAt>=28))){
  secondAt=max(age,callAt+10);replyAt=secondAt+39;
 }
 if(!secondAt)return;
 int t=age-replyAt,gap=min(secondAt-callAt,38);
 if(age==secondAt||t==gap||t==131+gap)silkTap(1);
 if(t==0||t==131)silkTap(0);
 if(t>=239)resumeGame();
}
// A seal is shown, never spent. A fresh press counts once even after a save.
static void shelterTick(int p){
 int bit=shelter();if(!bit)return;
 if(watchCall==2){
  if(watchAge<240)watchAge++;
  if(watchAge==19||watchAge==47)silkTap(watchAge==47);
  return;
 }
 if(ch==1&&!run.seals)return;
 if(watchCall)watchAge=min(watchAge+1,120);
 if(!(p&X)&&!(assist&&watchCall&&watchAge==28))return;
 if(!watchCall){watchCall=1;watchAge=0;silkTap(0);return;}
 watchCall=2;watchAge=1;silkTap(1);
 if(!(run.lights&bit)){run.lights|=bit;checkpoint();}
}
