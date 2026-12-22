static void uiSignal(void){
 if(state==TRUCE){
  uiFade(350,540,0x090e1b,0,246);
  box(0,0,960,32,0x050711,255);box(0,508,960,32,0x050711,255);
  flush(5,0);
  const char *s=age<97?"":age<200?(run.lights&PAPER?"KHALID    Your seal. Not your hand.":"KHALID    Only she knew that call."):"KHALID    Take the east stair. I'll hold them.";
  mid(451,1,age<104?WHITE:GOLD,s);flush(4,font);return;
 }
 uiFade(300,487,0x070c1a,0,244);box(0,487,960,53,0x070c1a,244);
 int end=480+230*accordWait/SIGNAL_LIMIT;
 if(!assist){box(250,488,460,3,0x5c5158,255);box(960-end,488,2*(end-480),3,JADE,255);}
 uiGem(480,388,5,6,GOLD,255);
 uiRule(274,387,181,168);uiRule(505,387,181,168);flush(5,0);
 mid(404,1,JADE,"X    Give Layla's signal");
 mid(452,0,WHITE,"One fewer tower guard. Forfeit 22 silver and a seal.");
 mid(496,0,GOLD,"A    Riposte                  B    Dash");flush(4,font);
}
