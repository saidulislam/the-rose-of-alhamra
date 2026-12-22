#include "passageui.h"
static void titleNotice(void){
 if(overture||ledger||state!=TITLE||(!notice&&(!recovered||age>300)))return;
 box(0,0,960,45,DARK,224);flush(5,0);
 mid(8,0,GOLD,notice?msg:recovered==1?"Recovered the previous checkpoint.":recovered==3?"Earlier journey imported. Original save kept.":"No readable checkpoint. Starting a new journey.");
 flush(4,font);
}
static int roseHud(void){
 if(state<RAIN)return 0;
 const char*heading="Rain Court",*prompt="",*hint="";
 int color=JADE;
 switch(state){
 case EXPLORE:heading=places[ch];districtPrompt(&prompt,&hint,&color);break;
 case GATE:if(pathTicks){heading="Palace of Embers";prompt="The gate opens";hint="Layla marked a way through the fire.";break;}
 heading="The silk of Alhamra";prompt=closeTo(lever())?"A    Cut the blue knot":"Follow Layla's silk";
 hint="Two turns. She is alive. Three would warn of danger.";break;
 case RAIN:
 if(riverRide==100){prompt="Reach the blue silk";hint="Idris waits beyond the landing.";}
 else if(riverRide){prompt=run.route==3?"East bank":"The ferryman's passage";hint=run.route==3?"Three knots. Both guards stand ready.":run.route==1?"The winch turns. Salma can reach the tower.":"Flank start and 90 focus. His skiffs will return at the tower.";}
 else if(closeTo(dock(0))){prompt="A   Repair winch      X   Pay one seal";hint="Repair for silver and tower focus. Pay to draw a tower guard away.";}
 else if(closeTo(dock(1))){prompt="A   Cross the east bank";hint="Free passage. Both guards will attack.";}
 else{prompt="Left    Winch           Right    East bank";hint="Cross the water. Hold B to run.";}break;
 case LESSON:
 heading="Idris   /   The crest";
 if(lessonDone){prompt=lessonDone==1?"Wave cleared":"Mirror returned the wave";hint="A   Camp      X   Try again";}
 else{int good=curse>=7&&curse<=34;color=good?JADE:VIO;
 prompt=blast?"Watch the crest rise":good?"L2    Jump now":"Wait for the crest";
 hint="L   Try Mirror for free       B   Skip lesson";
 }break;
 case SLUICE:
 heading="The hidden stair";
 prompt=!sluiceOpen?(closeTo(lever())?"A   Cut the sluice rope":"Find the double knot"):sluiceOpen<90?"The water falls":"Climb the stair";
 hint=sluiceOpen?"The stair leads to Jade Cascade.":"At home, Layla always answered two taps.";
 if(!sluiceOpen&&closeTo(lever()))prompt="A   Cut the rope     Tap again to signal";
 if(canTap()){
  prompt="A   Tap again";
 }else if(heard.gap){
  int t=riverEcho()-heard.gap;
  prompt=sluiceOpen<90?"Watch the lamp":"Climb the stair";
  hint=t<0?"":t<55?"She heard you.":run.route==1?"Salma's crew answers.":
       run.route==2?"The ferryman answers.":"The east bank answers.";
 }
 break;
 }
 uiFade(0,91,DARK,233,0);uiFade(404,500,DARK,0,245);box(0,500,960,40,DARK,245);
 uiRule(358,58,244,191);
 if(state==SLUICE&&(canTap()||heard.gap)){
  if(canTap()){
   box(427,431,106,3,DARK,175);
   box(427,431,106*(TAP_LIMIT+1-heard.clock)/TAP_LIMIT,3,JADE,230);
  }
  int t=riverEcho();
  loop(i,2){
   int x=462+i*36,answered=t>=i*heard.gap;
   uiGem(x,413,11,14,DARK,232);
   uiGem(x,413,7,10,answered?GOLD:(!i||heard.gap)?JADE:0x627781,255);
  }
 }
 if(state==LESSON&&curse){
  int x=300,y=438,w=360;
  uiSymbol(UI_WAVE,268,440,color);box(x+w-w*34/castLength,y-3,2,11,JADE,255);box(x+w-w*7/castLength,y-3,2,11,JADE,255);
  box(x,y,w,5,0x9952b5,255);box(x+w-w*34/castLength,y,w*27/castLength,5,JADE,255);
  uiGem(x+w-w*curse/castLength,y+2,6,8,WHITE,255);
 }
 if(state==EXPLORE&&shelter()&&watchAge&&watchCall==2)homeVignette();
 flush(5,0);
 mid(8,1,GOLD,heading);mid(449,1,color,prompt);mid(499,0,WHITE,saveError?"Checkpoint write failed":notice?msg:hint);flush(4,font);uiExitHold();
 return 1;
}
