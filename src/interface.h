#include "ui_rose.h"
#include "fajr_ink.h"
#include "ui_combat.h"
#include "vowui.h"
#include "noteui.h"
#include "watchui.h"

static void uiCamp(void){
 char str[128];
 int worked=!!(run.jobs&(1<<ch));
 uiScroll(25,12,910,516);
 uiRule(58,117,844,130);uiRule(58,419,844,130);
 uiBand(56,125+menu*36,848,36,9,0x8a2d2c,236);
 uiGem(75,143+menu*36,6,9,GOLD,255);uiGem(75,143+menu*36,3,5,0x852824,255);
 flush(5,0);
 snprintf(str,sizeof str,"%02d   /   %s",ch+1,places[ch]);text(57,24,2,WHITE,str,0);
 snprintf(str,sizeof str,"%d silver    %d seal%s    Dawn +%d    %d vial%s",run.silver,run.seals,run.seals==1?"":"s",run.blade,run.vials,run.vials==1?"":"s");
 text(902-uiWidth(0,str),35,0,GOLD,str,0);
 text(57,74,0,JADE,eastStair()?"Khalid holds the east stair. One fewer escort stands with Zahir.":ch==6&&council()?"Three seals. The watch will expose Zahir when his last guard falls.":ch==6&&ferrymen()?"The ferryman has your seal. His boats will draw a guard away.":ch==6&&smithsReady()?"The repaired winch brings Salma to the tower. Start with full focus.":lines[ch],0);
 loop(i,8){
  int y=123+i*36;
  text(95,y,1,i==menu?GOLD:WHITE,offers[i],0);
  int owned=(i==4&&run.blade==2)||(i==5&&known)||(i==6&&run.mirror)||(i==7&&run.rift);
  snprintf(str,sizeof str,"%d silver",prices[i]);
  const char*status=!i?names[ch]:i==1?(worked?"Practice":"Earn silver"):i==2?"+14 silver":
    owned?"Acquired":i==6&&ch<2?"Rain Court":i==7&&ch<4?"Drowned Bell":str;
   int blocked=(i==6&&ch<2)||(i==7&&ch<4);
  int full=i==3&&run.vials>=5,empty=i==2&&!run.seals;
  int shortfall=i>=3&&!owned&&!full&&!blocked&&prices[i]>run.silver;
  if(full)status="Pouch full";
  else if(empty)status="No seals";
  else if(i==menu&&shortfall){
   snprintf(str,sizeof str,"%d silver    /    Need %d more",prices[i],prices[i]-run.silver);
   status=str;
  }
  text(880-uiWidth(0,status),y+4,0,owned?JADE:shortfall?0xffaf80:full||blocked||empty?0xb4bfcd:GOLD,status,0);
 }
 const char*note=notice?msg:menu==2&&run.seals==3?"One sale leaves two seals. The city needs three to stand with you.":menu==5&&known?secrets[ch]:menu==1&&worked?"Salma has paid for this job. Practice earns no silver.":menu==1&&canQuench()?"Earn silver or trade your wages and 10 silver to temper Dawn.":info[menu];
 if(!notice&&!menu&&!preview){
  snprintf(str,sizeof str,"%s    /    %s",letters[ch].task,ch==6?"35 focus on success":"6 extra silver on victory");
  note=str;
 }
 text(57,430,0,notice?JADE:GOLD,note,0);
 mid(471,0,preview||commission==ch+1?JADE:GOLD,preview?"Visit   /   No saves":commission==ch+1?"X   Challenge ON":"X   Challenge OFF");
 text(57,471,0,WHITE,"Up / Down    Browse",0);
 text(649,471,0,WHITE,"A   Choose       B   Title",0);
}
static void uiForge(void){
 char str[96];int good=abs(hammer()-300)<64;
 uiScroll(72,91,816,358);
 box(180,266,600,10,0x50627a,255);box(416,256,128,30,GOLD,255);
 uiGem(180+hammer(),271,10,31,DARK,255);uiGem(180+hammer(),271,7,25,good?JADE:WHITE,255);
 loop(i,3)uiGem(453+i*27,330,7,9,i<workHits?GOLD:0x51627b,255);
 flush(5,0);
 mid(116,2,GOLD,winchJob?"The river winch":(run.jobs&(1<<ch))?"Forge practice":"Salma's forge");
 mid(183,1,WHITE,"Tap A inside the gold strip");
 snprintf(str,sizeof str,"Strikes   %d / 3      Perfect   %d      B   Leave",workHits,perfectHits);
 mid(369,1,JADE,str);
}
static void uiPause(void){
 uiScroll(64,27,832,486);
 uiRule(100,109,760,115);uiRule(100,353,760,115);
 uiSymbol(UI_BLADE,137,310,GOLD);uiSymbol(UI_WAVE,389,310,JADE);uiSymbol(UI_PILLAR,651,310,VIO);
 UiKey keys[]={{"A","Resume"},{"B",watching?"Routes":duel?"Vows":paused==PLAY&&!preview?"Camp":"Title"},{"Y",assist?"Assist ON":"Assist OFF"},{"SELECT","Hold to exit"}};
 uiKeys(455,22,keys,4);
 mid(42,2,GOLD,"Paused");
 text(119,125,1,WHITE,"A   Cut   /   Tap to chain",0);
 text(119,170,1,WHITE,"B   Dash       Y   Heal",0);
 text(119,215,1,WHITE,"Right stick   Orbit",0);
 mid(254,0,GOLD,"Second cut     /     Aim + A   Thrust       Neutral A   Rise and chain");
 text(501,125,1,run.mirror?WHITE:0xa6b1c7,run.mirror?"L   Mirror     /     30 focus":"L   Mirror     /     Unlearned",0);
 text(501,170,1,run.rift?WHITE:0xa6b1c7,run.rift?"R   Rift     /     45 focus":"R   Rift     /     Unlearned",0);
 text(501,215,1,WHITE,"R2 or L + R   Storm   /   50",0);
 text(162,294,0,GOLD,"Face foe + X",0);text(416,294,0,JADE,"L2   Jump",0);text(679,294,0,VIO,"Leave circle",0);
 mid(360,0,settingsError?RED:WHITE,settingsError?"Settings apply until you quit. Check the SD card.":paused==PLAY&&commission==ch+1?(met?"Challenge complete":letters[ch].task):"B   Rise after a fall     /     A   Strike a fallen foe");
 mid(393,0,JADE,calm?"X   Reduced effects ON":"X   Reduce shake and flashes");
}
static void uiClear(void){
 if(ch==5&&eastStair()){
  uiScroll(59,90,842,360);uiSeal(480,149,31);flush(5,0);
  mid(188,2,GOLD,"The east stair");
  mid(248,1,WHITE,"Khalid holds the stair. Layla refuses the all-clear.");
  mid(307,0,JADE,saveError?"Checkpoint could not be written":preview?"Visit continues to the tower. Campaign unchanged.":"No seal or silver. A tower escort follows Khalid instead.");
  mid(370,1,GOLD,"Y   Layla's letter      A   Climb the stair");return;
 }
 char str[120];uiScroll(59,90,842,360);uiSeal(480,149,31);flush(5,0);
 mid(188,2,GOLD,dispatchHeading());
 snprintf(str,sizeof str,paid?"One seal and %d silver, including 6 for skill.":"One seal and %d silver earned. Progress saved.",12+2*ch+paid);
 mid(249,1,WHITE,preview?"Victory. The campaign save is unchanged.":saveError?"Checkpoint could not be written":str);
 mid(307,0,JADE,dispatchLine());
 mid(343,0,WHITE,"Y   Read Layla's letter");
 mid(386,1,GOLD,ch==6?"A    Reach Layla":ch==2?"A    Enter the sluice":preview&&ch?"A    Return to title":"A    Follow the trail");
}
static void uiExitHold(void){
 if(exitHold>0){
  uiBand(311,210,338,84,12,DARK,246);
  box(341,270,278,5,0x485062,255);
  box(341,270,278*min(60,exitHold)/60,5,GOLD,255);flush(5,0);
  mid(220,1,WHITE,"Keep holding to exit");flush(4,font);
 }
}
void hud(void){
 char str[180];
 if(state==TITLE&&overture){patrolPage();return;}
 if(noteOpen)showNote(noteOpen-1);
 else if(state==TITLE&&ledger)bookPage();
 else if(state==CLEAR&&watching)watchPage();
 else if(state==CLEAR&&duel)vowPage();
 else if(state==TITLE)uiTitle();
 else if(state==PLAY)uiFight();
 else if(state==CAMP)uiCamp();
 else if(state==FORGE)uiForge();
 else if(state==PAUSE)uiPause();
 else if(state==CLEAR)uiClear();
 else if(state==STUDY){
  if(old&8192)return;
  uiFade(0,65,0x070a16,238,0);uiFade(420,472,0x070a16,0,201);uiFade(472,540,0x070a16,201,253);
  uiRule(225,463,510,136);flush(5,0);
  text(27,10,0,WHITE,"Hold L2   Hide UI",0);
  mid(5,1,GOLD,portrait>=3?names[ch]:portrait==2?"Princess Layla":portrait?"Prince Zayd":"Dawn");
  mid(467,0,GOLD,portrait>=3?"SELECT   Duel      START   All seven      X   Next rival":portrait==1?"SELECT   Guard     A   Expression     X   Rivals     Y   Royals":portrait?"A   Expression      X   Rivals      Y   Royals":"DOWN   Swords      START   Duels      A   Cut      X   Rivals      Y   Faces");
  mid(499,0,WHITE,portrait>=3?"A   Expression     Up / Down   Zoom     L / R   Orbit     B   Back":portrait?"Up / Down   Zoom      L / R   Orbit      B   Back":"L / R   Orbit      B   Back");
 }else if(state==FINALE||state==FREE){
  int h=state==FREE?51:38;
  box(0,0,960,h,0,255);box(0,540-h,960,h,0,255);
  if(state==FINALE){
   int w=302,x=329;
   box(x,540-h,w,1,GOLD,165);
   uiGem(480,540-h,5,2,GOLD,220);
   if(replay){int y=21;loop(i,7)uiGem(419+20*i,y,i==cut?6:3,i==cut?5:3,i==cut?GOLD:0x806346,255);}
  }
  flush(5,0);
  if(state==FINALE&&replay){
   text(19,4,0,JADE,halfSpeed?"Half speed":"Hold R   Slow motion",0);
   text(831,4,0,WHITE,"B   Gallery",0);
  }
  mid(state==FREE?493:504,state==FREE?1:0,GOLD,state==FREE?(age<80?"LAYLA   /   The braid! Now!":age<120?"":age<262?"ZAYD   /   Two turns. I knew you were alive.":age<392?"LAYLA   /   I knew you'd remember.":"LAYLA   /   Look. They're lighting the lamps."):cuts[cut].name);
 }else if(state==TRAIL){
  uiFade(0,75,DARK,242,0);uiFade(437,540,DARK,0,248);
  if(run.chapter==7&&!cutting&&len(sub(hero.p,princessPos))<2.15){
   loop(k,2){
    int x=460+40*k;uiGem(x,469,14,14,k<silkCount?JADE:GOLD,255);
    uiGem(x,469,10,10,DARK,255);if(k<silkCount)uiGem(x,469,7,7,JADE,255);
   }
  }
  flush(5,0);
  mid(8,1,GOLD,run.chapter==7?"Free Princess Layla":"Follow Layla's blue silk");
  if(run.chapter==7)mid(490,1,JADE,cutting?"LAYLA   /   The braid! Now!":len(sub(hero.p,princessPos))<2.15?(silkCount?"A   Second turn   /   Cut her bonds":"A   First turn   /   Signal Layla"):"Approach Layla     /     Hold B to run");
  else{snprintf(str,sizeof str,"%d / 3     Reach the blue thread     /     Hold B to run",trail);mid(490,1,WHITE,str);}
 }else if(state==ENDING){
  uiFade(235,414,0x040918,0,226);uiFade(414,540,0x040918,226,249);uiSeal(480,304,37);
  UiKey keys[]={{"Y","Replay rescue"},{"A","New journey"},{"B","Title"},{"SELECT","Exit"}};
  uiKeys(506,24,keys,4);
  homecoming();
  mid(347,2,GOLD,council()?"The watch answers Layla":"The ninth bell stays silent");
  mid(396,1,WHITE,savedHomes()==2?"A lamp at the gate. Another on the roof. Both are safe.":run.lights&ARCH?"At Ash Gate, the family lights the way home.":run.lights&COURT?"The child on the roof sends two taps back.":council()?(ferrymen()?"The watch opens the port. The boats come home.":smithsReady()?"Salma and the watch raise the city gates.":"Khalid returns the keys to the lower city."):ferrymen()?"Below the dam, the ferryman brings the last family home.":smithsReady()?"Salma lights the first lamp. The lower city answers.":"Below the dam, a lamp burns in every window.");
 }else if(state==RESTART){
  uiScroll(65,103,830,334);flush(5,0);
  mid(150,2,GOLD,"Begin again?");mid(228,1,WHITE,"Replace this journey? Your duel records will stay.");
  mid(336,1,JADE,"X   Confirm       B   Cancel");
 }else if(state==LOST){
  uiScroll(51,109,858,322);flush(5,0);
  mid(148,2,GOLD,"Rise again");
  mid(224,0,WHITE,secrets[ch]);mid(268,0,JADE,"Press START during battle for controls and assist.");
  mid(335,1,GOLD,watching?"A   Restart watch       B   Routes":duel?"A   Retry       B   Vows":preview?"A   Retry       B   Title":"A   Retry       B   Camp");
 }
 if(saveError)mid(8,0,RED,"Save failed");
 flush(4,font);
 uiExitHold();
}
