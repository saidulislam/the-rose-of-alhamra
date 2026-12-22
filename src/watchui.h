static void watchPage(void){
 char s[96];
 uiScroll(52,48,856,444);uiRule(105,174,750,160);flush(5,0);
 snprintf(s,sizeof s,"Night Watch     /     %d of 3",watchLeg+1);
 mid(68,2,GOLD,s);
 snprintf(s,sizeof s,"%d life    /    %d vial%s    /    Dawn +%d    /    %d focus",hero.hp,potions,potions==1?"":"s",run.blade,focus);
 mid(134,0,JADE,s);
 if(watchLeg<2){
  snprintf(s,sizeof s,"Next     /     %s",names[watchOrder[selection][watchLeg+1]]);
  mid(198,1,WHITE,s);
  snprintf(s,sizeof s,"A    Scout     /     %d life and easier parries",min(125,hero.hp+45));
  mid(256,1,JADE,s);
  snprintf(s,sizeof s,"X    Temper     /     Dawn +%d and full focus",run.blade+1);
  mid(308,1,GOLD,s);
  mid(384,0,WHITE,"Carry your remaining life, vials and focus into the next fight.");
  mid(430,0,WHITE,"B    Leave the watch");
 }else{
  mid(203,1,JADE,"Three captains fell before dawn");
  snprintf(s,sizeof s,"%d.%02d s    /    %s",watchTime/60,watchTime%60*100/60,vowError?"Record not saved":vowBest?"New record":"Time in combat");
  mid(260,1,GOLD,s);
  mid(320,0,WHITE,vowResult&2?"Vial intact":"Vial spent");
  mid(360,0,WHITE,vowResult&4?"Final duel untouched":"Win the last duel untouched for the third mark");
  mid(420,1,WHITE,"A    Run again        B    Routes");
 }
}
