#define main originalMain
#include "storm.c"
#undef main
static void pressOne(int k){update(k);update(0);}
int main(){
 testing=1;run=fresh;titleScreen();
 loop(i,7){
  run=fresh;run.chapter=i;camp();pressOne(X);startFight();meetTask(i);startFight();
  assert(!met&&commission==i+1);reward();assert(run.silver==fresh.silver+12+i*2&&paid==0);
  titleScreen();
 }
 puts("PASS retry clears earned bonus, no silver on failed objective in 7 districts");
 run=fresh;titleScreen();pressOne(R);
 loop(i,7){selection=i;laurels[i]=(Laurel){0};pressOne(RT);assert(!noteOpen);
  laurels[i].marks=1;pressOne(RT);assert(!noteOpen);
  laurels[i].marks=3;pressOne(RT);assert(noteOpen==i+1);pressOne(B);assert(ledger);}
 puts("PASS seven letters require the vow mark or the campaign clear");
 pressOne(Y);assert(readingBook);
 Journey stay=run;
 float profile[7][3];
 loop(i,7){
  selection=i;pressOne(A);assert(duel&&readingBook&&ch==i);
  for(int move=1;move<=3;move++){
   rival=(RivalRead){0};showHand(move,v(1,0,0));assert(!rival.remaining);
   showHand(move,v(1,0,0));assert(rival.remaining==134);
   float f=0,s=0;V fw=dir(0);
   rivalStep(fw,1.9f,&f,&s);assert(!f&&!s);
   rival.remaining=114;rivalStep(fw,1.9f,&f,&s);
   assert(rival.responded&&isfinite(f)&&isfinite(s));
   profile[i][move-1]=move==1?s:move==2?f:s;
   if(move==1)loop(j,i)assert(fabsf(profile[j][0]-s)>.0001f);
  }
  printf("Captain %d. Repeat responses %.4f %.4f %.4f\n",i+1,profile[i][0],profile[i][1],profile[i][2]);
  toVows();assert(!memcmp(&stay,&run,sizeof run));
 }
 puts("PASS distinct counterplay, 21 responses, campaign unchanged");
 return 0;
}
