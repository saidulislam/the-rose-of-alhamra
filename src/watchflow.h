static void watchStart(void){
 if(!preview)original=run;
 ledger=0;watching=watchBook=duel=preview=1;
 watchTime=watchLeg=0;watchHp=125;watchFocus=50;
 run=fresh;run.chapter=watchOrder[selection][0];
 run.mirror=run.rift=1;run.vials=1;
 startFight();
}
static void watchNext(int rest){
 watchHp=rest?min(125,hero.hp+45):hero.hp;
 watchFocus=rest?focus:100;
 if(!rest)run.blade++;
 run.vials=potions;
 run.chapter=watchOrder[selection][++watchLeg];
 run.knowledge=rest?1<<run.chapter:0;
 startFight();hero.hp=watchHp;focus=watchFocus;
}
