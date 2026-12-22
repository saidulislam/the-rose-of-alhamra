static void rosettes(int x,int y,int marks){
 loop(i,3){
  int lit=marks&(1<<i);
  uiGem(x+28*i,y,10,12,lit?GOLD:0x706150,255);
  uiGem(x+28*i,y,8,10,lit?0xb53545:DARK,255);
  if(lit)uiGem(x+28*i,y,4,5,WHITE,255);
 }
}
static void bookPage(void){
 char s[90];
 uiScroll(50,11,860,518);
 uiRule(90,102,780,158);
 uiBand(87,113+selection*38,786,38,8,0x833035,243);
 loop(i,7)rosettes(715,132+38*i,laurels[i].marks);
 uiRule(90,391,780,150);
 flush(5,0);
 mid(17,2,GOLD,readingBook?"Counterplay":watchBook?"Night Watch":"The Seven Vows");
 mid(70,0,WHITE,readingBook?"Win    /    Break the pattern    /    Take no damage":watchBook?"Finish all three    /    Keep your vial    /    Last duel untouched":"Win the fight    /    Fulfil the vow    /    Take no damage");
 loop(i,7){
  int y=111+i*38,col=i==selection?GOLD:WHITE;
  text(102,y,1,col,names[i],0);
  if(watchBook){
   snprintf(s,sizeof s,"/   %s   /   %s",names[watchOrder[i][1]],names[watchOrder[i][2]]);
   text(255,y+5,0,col,s,0);
  }else text(255,y+5,0,col,places[i],0);
  if(laurels[i].ticks)snprintf(s,sizeof s,"%d.%02d s",laurels[i].ticks/60,(laurels[i].ticks%60)*100/60);
  else strcpy(s,"--");
  text(598,y+5,0,col,s,1);
 }
 mid(398,1,GOLD,readingBook?"Repeat a move to draw a response.":watchBook?"Three duels. One vial. Defeat ends the run.":vows[selection]);
 mid(441,0,JADE,readingBook?"Bait with two guards then hit. After two cuts, catch with X.":watchBook?"Scout or temper Dawn after each win. Your campaign stays safe.":noteAvailable(selection)?"R2   Read Layla's letter":"Win the vow mark to open Layla's letter");
 mid(481,0,WHITE,readingBook?"Up / Down   Rival     A   Fight     Y   Vows     B   Title":watchBook?"A   Start     X   Vows     Y   Counterplay     B   Title":"A   Fight     X   Night Watch     Y   Counterplay     B   Title");
}
static void vowPage(void){
 char s[90];
 uiScroll(65,48,830,444);
 rosettes(452,151,vowResult);
 uiRule(130,298,700,148);flush(5,0);
 mid(67,2,GOLD,vowResult&2?(readingBook?"Pattern broken":"Vow fulfilled"):"Fight won");
 mid(186,1,WHITE,readingBook?(rival.won?"You turned their read against them.":"Answer the captain to earn mark two."):vows[ch]);
 mid(237,0,JADE,vowResult&4?"Untouched": "Win without taking damage for the third mark");
 snprintf(s,sizeof s,"%d.%02d s     /     %s",duelTicks/60,(duelTicks%60)*100/60,vowError?"Record not saved":vowBest?"New personal best":"Time in combat");
 mid(316,1,GOLD,s);
 mid(403,1,WHITE,"A   Retry        X   Next        B   Records");
}
