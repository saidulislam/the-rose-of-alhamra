// Night Watch is a three-captain run in preview memory. A record belongs to
// the opening captain. Neither partial wins nor losses write either ledger.
static int watchLeg,watchTime,watchHp,watchFocus;
static const int watchOrder[7][3]={
 {0,1,2},{1,3,5},{2,4,6},{3,2,1},{4,0,3},{5,6,4},{6,5,0}
};
static void watchWin(void){
 watchTime=min(8640000,watchTime+max(1,duelTicks));
 if(watchLeg==2){
  Laurel *row=&laurels[selection],prior=*row;
  vowResult=1+(run.vials==1&&potions==1?2:0)+(undamaged?4:0);
  row->marks|=vowResult;
  if(!row->ticks||watchTime<row->ticks){row->ticks=watchTime;vowBest=1;}
  if(memcmp(row,&prior,sizeof prior)&&!saveVows()){*row=prior;vowError=1;}
 }
 mode(CLEAR);
}
