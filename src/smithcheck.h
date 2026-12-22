static void strikeBench(int good){
 // Drive each stroke through the regular input edge, with no changes
 // to age or aim. A miss is made deliberately at the end of the bar.
 int i=0;
 while((good?abs(hammer()-markCenter())>11:hammer()<566)&&i++<160)update(0);
 assert(i<160);
 update(A);update(0);
}
static void smithCheck(void){
 preview=duel=ledger=assist=0;
 loop(caseNo,8){
  run=fresh;run.chapter=3;run.silver=caseNo==4?9:10;run.blade=caseNo==5?2:caseNo==7?1:0;
  old=0;camp();menu=1;trade();update(X);update(0);
  assert(state==FORGE&&smithChoice==(caseNo!=4&&caseNo!=5));
  if(caseNo==6){
   strikeBench(1);update(B);update(0);
   assert(state==CAMP&&!paidJob()&&run.silver==10&&!run.blade);
   continue;
  }
  int hits=min(3,caseNo);
  loop(j,3)strikeBench(j<hits);
  int upgraded=caseNo==2||caseNo==3||caseNo==7;
  assert(paidJob()&&perfectHits==hits&&run.silver==(upgraded?0:(caseNo==4?9:10)+4+hits*5));
  assert(run.blade==(caseNo==5||caseNo==7?2:upgraded));
  Journey snapshot=run;run=fresh;loadGame();
  assert(!memcmp(&snapshot,&run,sizeof run));resumeGame();
  menu=1;trade();update(X);update(0);assert(!smithChoice);
  loop(j,3)strikeBench(1);
  assert(state==CAMP&&!memcmp(&snapshot,&run,sizeof run));
 }
 // The river job has its own bit, payout, and result screen.
 run=fresh;run.chapter=2;run.phase=LANDING;resumeGame();winchJob=1;openSmith();
 update(X);update(0);assert(!smithChoice);loop(j,3)strikeBench(1);
 assert(state==RAIN&&run.route==1&&run.jobs==128&&run.silver==31&&!run.blade);
 puts("PASS forge contracts, miss fallback, precise cost, cancellation, both tiers, reload, practice and winch");
}
