// Keep the story cues distinct from the four source recordings. Never
// interrupt a running phrase for a menu frame or a transient input.
static int battlePart(int chapter){
 static const int opening[]={PALACE,ASH,RAINFIGHT,JADE_CUE,DROWNED,KEEP,TOWER};
 return opening[chapter];
}
static int roadPart(int chapter){
 static const int path[]={THREAD,MARKET,RIVER,WATER,NIGHTROAD,BELLS,WINDOW};
 return path[chapter];
}
void score(void){
 int d=clamp(ch,0,6),next=roadPart(d),level=14600;
 int combat=state==PLAY||state==FINALE;
 if(state==PAUSE){next=song;level=8100;}
 else if(state==TITLE||state==STUDY){next=MEMORY;level=overture?12400:14500;}
 else if(state==ENDING||state==RESTART){next=HOME;level=15400;}
 else if(state==TRUCE){next=MERCY;level=10900;}
 else if(state==LOST){next=DEFEAT;level=11800;}
 else if(state==FREE){next=age<112?-1:HOME;level=14300;}
 else if(state==TRAIL){next=MEMORY;level=11400;}
 else if(state==CLEAR){
  // A quick continue goes directly to the road, with no flash of
  // victory music. Leave the tower unresolved until Layla is free.
  next=d==6&&!duel?MEMORY:song==MERCY?MERCY:age<150?song:REST;
  level=13200;
 }else if(combat){
  next=battlePart(d);
  if(state==PLAY){
   int intent=0;
   loop(i,count){Actor*a=&mob[i+1];if(a->hp&&(a->wind||a->atk>9))intent++;}
   if(intent>=2||(curse&&curse<=34)||hero.hp<43||storm)tension=220;
   else if(tension)tension--;
   // One escalation per fight. Let a short exchange finish its phrase.
   if(d<5&&age>410&&(tension||song==RUSH))next=RUSH;
   if(d==6&&((alive==1&&mob[1].hp)||song==WARD))next=WARD;
   level=accordWait?7600:guardExit?10800:tension?15500:14000;
  }else{
   if(!replay&&(song==RUSH||song==WARD))next=song;
   // Pull the score back for the impact, then let the tail recover.
   int dt=age-cuts[cut].hit;
   level=dt>=-8&&dt<14?9400:14400;
  }
 }else if(state==FORGE){level=9900;}
 else if(state==RAIN||state==LESSON){next=RIVER;level=13200;}
 else if(state==GATE||state==SLUICE){next=state==GATE?THREAD:WINDOW;level=quietRiver?6800:11500;}
 else if(state==EXPLORE&&watchCall==2){level=8800;}
 if((state==TRAIL&&cutting>=10)||(state==FREE&&age<112))next=-1;
 if(next>=0)scoreSeen|=1<<parts[next].track;
 soundScene(next,ch,combat,state==TRAIL?cutting:0,state==FREE?age:-1,state==CLEAR,state>=RAIN||state==TRAIL,level);
}
