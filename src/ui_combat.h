// An attack has a shape as well as a color. The moving white marker always
// travels left to right. The notched interval is the time to press the button.
enum { UI_BLADE=1, UI_WAVE, UI_PILLAR, UI_LANE };
static void uiSymbol(int kind,int x,int y,int color){
 if(kind==UI_LANE){
  loop(i,2)box(x-11+i*18,y-13,4,26,color,255);
  uiGem(x,y,4,6,color,255);
 }else if(kind==UI_PILLAR){
  V c=v(x,y,0);
  loop(i,16)uiStroke(uiRay(c,TAU*i/16,12),uiRay(c,TAU*(i+1)/16,12),3,color,255);
  uiGem(x,y,4,5,color,255);
 }else if(kind==UI_WAVE){
  loop(i,2){
   int yy=y-10+10*i;
   uiStroke(v(x-12,yy+10,0),v(x+1,yy,0),4,color,255);
   uiStroke(v(x-1,yy,0),v(x+12,yy+10,0),4,color,255);
  }
 }else{
  loop(i,2){
   int d=i?1:-1;
   uiStroke(v(x-11*d,y+12,0),v(x+12*d,y-11,0),3,color,255);
   uiStroke(v(x-12*d,y+2,0),v(x-2*d,y+12,0),3,color,255);
  }
 }
}
// Keep the player's face and grip legible when a nearer fighter backs
// into the shot. Only idle health meters yield. Never hide a wind-up.
static float uiBarRoom(V mark,V subject,float radius){
 if(dot(sub(subject,eye),view)<.24f)return 1;
 V at=project(subject);
 float dx=max(0.f,fabsf(at.x-mark.x)-24),dy=max(0.f,fabsf(at.y-mark.y-2)-4);
 float r=270*lens*radius/at.z;
 return ease(dx*dx+dy*dy,r*r,(r+18)*(r+18));
}
static void uiEnemy(int id,int urgent){
 Actor*a=mob+id;
 if(!a->hp||heldBack(id))return;
 V mark=rise(a->p,2.27),d=sub(mark,eye);
 int visible=dot(d,view)>.24f;
 V q=visible?project(mark):v(dot(d,right)<0?0:960,285,0);
 int wind=a->wind?a->wind:urgent;
 if(!visible||q.x<36||q.x>924||q.y<(wind?102:75)||q.y>472){
  // Edge indicator remains visible even when the attacker is behind the camera.
  if(!wind)return;
  int x=clamp(q.x,30,930),y=clamp(q.y,94,447);
  // Offset the upper arrow away from a foreground fighter.
  if(visible&&alive==1&&q.y<94){
   float away=q.x-project(hero.p).x;
   x=clamp(q.x+74*clamp(away/90.f,-1.f,1.f)*(1-ease(q.y,35,94)),30,930);
  }
  // Keep an upward pointer as its anchor crosses the upper clamp.
  // A near-zero direction would collapse the triangle into the gem.
  V p=v(x,y,0),delta=sub(q,p);
  if(visible&&wind&&q.y<102)delta.y=min(delta.y,-7.f);
  V toward=unit(delta),side=v(-toward.y,toward.x,0);
  uiGem(x,y,23,23,DARK,233);
  uiTri(along(p,toward,20),along(p,side,11),along(p,side,-11),urgent?JADE:GOLD,255);
  return;
 }
 int x=q.x,y=q.y,col=urgent?JADE:wind?GOLD:id==1?0xffba76:RED;
 float alpha=1;
 if(!wind&&figure[0].active){
  float face=uiBarRoom(q,rise(figure[0].neck,.102f),.216f);
  float grip=uiBarRoom(q,figure[0].hand.hand,.246f);
  alpha=min(face,grip);
  if(alpha<.01f)return;
 }
 box(x-24,y-1,48,7,0x110914,239*alpha);
 box(x-23,y,46*a->hp/max(a->maxhp,1),4,col,255*alpha);
 if(wind){
  float reach=6+15*wind/(float)max(1,steelWind(a));
  int t=max(y-21,79);
  uiGem(x,t,reach+14,21,0x01030a,245);
  uiGem(x,t,reach+11,18,col,255);
  uiGem(x,t,reach+8,16,DARK,255);
  loop(i,2){
   int s=i?1:-1;
   uiTri(v(x+s*reach,t-7,0),v(x+s*reach,t+7,0),v(x+s*(reach-6),t,0),col,255);
  }
  if(!urgent){box(x-2,t-9,4,10,WHITE,255);box(x-2,t+4,4,4,WHITE,255);}
 }
}
static void uiMeter(int kind,int remaining,int total,int from,int to,int col){
 int lo=282,hi=678,y=520;
 total=max(1,total);remaining=clamp(remaining,0,total);
 box(lo,y,hi-lo,5,0x6e6383,255);
 if(from>0){
  int a=hi-(hi-lo)*min(from,total)/total,b=hi-(hi-lo)*to/total;
  box(a,y,b-a,5,col,255);box(a,y-3,2,11,col,255);box(b-2,y-3,2,11,col,255);
 }else box(lo,y,(hi-lo)*(total-remaining)/total,5,col,255);
 uiGem(hi-(hi-lo)*remaining/total,y+2,6,9,WHITE,255);
 uiSymbol(kind,245,503,col);
}
static void uiFight(void){
 char stats[72],foes[72],prompt[128]="",title[96];
 Actor*boss=mob+1;
 int id=threatId(),urgent=guardWindow(),window=parryTicks(id);
 int outside=id==1&&ch==4&&orders.armed&&fabsf(dot(sub(hero.p,orders.origin),orders.side))>=1.04f;
 if(outside)urgent=0;
 int wind=id?mob[id].wind:0,ward=warded();
 int chief=boss->hp>0,bars=chief?boss->maxhp:0;
 int answering=answerTicks&&mob[answerId].hp;
 int intro=!duel&&!ch&&age<160&&!id&&!exposed&&!answering;
 int shown=chief&&!ward&&exposed;
 int phase=chief&&(known||secondPhase);
 if(phase)snprintf(title,sizeof title,"%s   /   %s",secondPhase?"II":"Spy",phaseMove[ch]);
 else snprintf(title,sizeof title,"%s",places[ch]);
 if(commission==ch+1&&insight)snprintf(title,sizeof title,"%s",ch==6?"Skill   +35 focus":"Skill   +6 at victory");
 if(duel&&readingBook&&(!phase||rival.remaining))snprintf(title,sizeof title,"%s",readCaption());
 uiFade(0,44,0x040812,244,208);uiFade(44,84,0x040812,208,0);
 if(hero.hurt>0){
  uiFade(0,86,RED,hero.hurt*(calm?0:assist?2:6),0);uiFade(454,540,RED,0,hero.hurt*(calm?0:assist?2:6));
 }
 box(25,42,266,8,0x542235,240);box(25,42,266*hero.hp/max(hero.maxhp,1),8,hero.hp<38?0xff9463:JADE,255);
 box(25,54,266,4,0x343246,255);box(25,54,266*focus/100,4,GOLD,255);
 box(157,53,2,6,DARK,225);
 // Cooldown lengths under the life bar. One and two dots distinguish
 // guard and dash readiness independently of red/green perception.
 if(assist||recover||cool){
  loop(k,2){
   int x=25+k*136,wait=k?cool:recover;
   box(x,64,130,8,DARK,215);
   box(x+2,66,126*(1-clamp(wait/(k?32.f:26.f),0.f,1.f)),4,wait?0xb6a896:WHITE,252);
   loop(d,1+k)uiGem(x+119-12*d,68,4,6,wait?GOLD:JADE,255);
  }
 }
 if(!chief){
  // When the captain falls first, show the remaining guards' combined strength.
  for(int i=2;i<=count;i++)bars+=mob[i].maxhp;
 }
 int hp=chief?boss->hp:0;if(!chief)for(int i=2;i<=count;i++)hp+=mob[i].hp;
 int w=266*hp/max(1,bars);
 box(669,42,266,8,0x542235,246);box(935-w,42,w,8,ward?0xa3adcc:shown?JADE:RED,255);
 uiGem(661,46,4,6,ward?0xa3adcc:shown?JADE:GOLD,255);
 uiGem(299,46,4,6,GOLD,255);
 // Show the turning point on the captain's life bar, even before a spy visit.
 if(chief)box(801,41,2,10,WHITE,225);
 loop(i,count)uiEnemy(i+1,urgent&&id==i+1);
 int kind=0,rem=0,total=1,col=WHITE,start=0,end=0;
 int mirror=curse&&run.mirror&&focus>=30&&!spellLock;
 const char *pattern=secondPhase?spellPattern[ch]:"";
 int linked=*pattern!=0;
 char beat[16]="";
 if(linked)snprintf(beat,sizeof beat," %d/%d",spellStep+1,(int)strlen(pattern));
 if(curse&&(!wind||curse<=wind)){
  rem=curse;total=max(castLength,curse);
  if(magicType>=WALL){
   int safe=!inField(hero.p);
   kind=magicType==EYE?UI_PILLAR:UI_LANE;col=safe?JADE:VIO;
   const char *cue=magicType==WALL?(safe?"Clear of wall":"Dash sideways"):
    magicType==CURRENT?(safe?"Hold green lane":"Enter green lane"):(safe?"Stay in ring":"Close on Zahir");
   snprintf(prompt,sizeof prompt,"%s   %s",beat,cue);
  }else if(magicType==2){
   kind=UI_WAVE;start=34;end=7;
   // On the next input tick leap becomes 39, then loses curse-1 ticks
   // before impact. Leap 6..33 clears the crest at a height of 0.52.
   int clears=leap-curse>=6&&leap-curse<=33;
   int jump=!leap&&curse>=end&&curse<=start;
   col=(clears||jump)?JADE:VIO;
   const char*cue=clears?"Clear":jump?"L2   Jump":curse>start?"Wait":mirror?"L   Mirror":"Too late";
   snprintf(prompt,sizeof prompt,"%s%s   %s",undertow()?"Pull":"Wave",beat,cue);
  }else{
   kind=UI_PILLAR;
   int safe=len(sub(hero.p,rune))>=1.55f;
   col=safe?JADE:VIO;
   snprintf(prompt,sizeof prompt,"Pillar%s    %s",beat,safe?"Stay out":cool?"Move out":"B   Dash");
  }
 }else if(wind||urgent){
  kind=UI_BLADE;rem=wind?wind+2:mob[id].atk-20;total=max(rem,steelWind(mob+id)+2);start=window+2;
  col=urgent?JADE:GOLD;
  // Turning through the facing threshold must not rewrite the instruction.
  const char*cue=answering?"Incoming blade":guard?"Guard raised":dash?"Sidestep":recover?(cool?"Move clear":"B   Sidestep"):
   urgent?"Aim + X   Now":"Aim + X at notch";
  if(id==1&&canDropOrders()&&wind&&!guard&&!dash&&!urgent)cue=cool?"Step across the gold line":"Side + B   Shake orders loose";
  if(outside){cue="Stay clear of the line";col=JADE;}
  snprintf(prompt,sizeof prompt,"%s",cue);
 }else if(id){
  kind=UI_BLADE;rem=0;total=1;col=GOLD;
  snprintf(prompt,sizeof prompt,"%s",guard?"Guard raised":dash?"Sidestep":"Blade in motion");
 }else if(spellStep&&chief){
  const char *next[]={"","Pillar   /   Move clear","Wave   /   L2 or Select","Wall   /   Dodge sideways",
   "Current   /   Stay in the green lane","Ring   /   Close on Zahir"};
  snprintf(prompt,sizeof prompt,"Next    /    %s",next[pattern[spellStep]-'0']);col=VIO;
 }else if(ch==5&&echoWait&&chief){
  snprintf(prompt,sizeof prompt,"Echo   /   Pause your cuts or B   Dash");col=VIO;
 }else if(orders.remaining){
  snprintf(prompt,sizeof prompt,"Run through the gold ring");col=GOLD;
 }else if(notice){
  snprintf(prompt,sizeof prompt,"%s",msg);
  col=GOLD;
 }else if(lunging()){
  snprintf(prompt,sizeof prompt,"Thrust");col=GOLD;
 }else if(!combo&&chain&&(!hero.atk||hero.atk<19)){
  snprintf(prompt,sizeof prompt,"A   Rise       Direction + A   Thrust");col=JADE;
 }else if(shown){
  snprintf(prompt,sizeof prompt,"%s is open    /    A   Strike",names[ch]);col=JADE;
 }else if(ward){
  snprintf(prompt,sizeof prompt,"Defeat the guards to reach %s",names[ch]);
 }else if(hero.hp<70&&potions){
  snprintf(prompt,sizeof prompt,"Y   Heal    /    %d left",potions);col=JADE;
 }else if(!ch&&chief){
  snprintf(prompt,sizeof prompt,"Break his guard    /    B   Sidestep or X   Parry");
 }else if(ch==1&&chief){
  snprintf(prompt,sizeof prompt,"Leave the spell circle to expose Zahra.");
 }else if(ch==3&&chief){
  snprintf(prompt,sizeof prompt,"Watch the slow crest. Jump or reflect.");
 }else if(ch==4&&chief){
  snprintf(prompt,sizeof prompt,"%s",!duel&&!orders.secured&&!secondPhase?"Below half health, bait Bashir for his orders.":canDropOrders()?"Sidestep his long thrust to steal the orders.":"Sidestep the thrust. Strike on withdrawal.");
 }else if(ch==5&&chief){
  snprintf(prompt,sizeof prompt,"%s",canSignal()?"Parry Khalid, then X to call a truce.":"He copies two cuts. Break the rhythm.");
 }else if(age<260){
  snprintf(prompt,sizeof prompt,"A   Cut      B   Dash      X   Parry      START   Help");
 }else if(chief&&(ch==2||ch>=4)){
  snprintf(prompt,sizeof prompt,"%s",ch==2?"Jump the wave to expose Nadir":"Armor    /    Evade or counter");col=GOLD;
 }
 // Lock all three commands to one rail. A successful parry lights the
 // relevant choices in place. Keep the opposing blade clock independent.
 if(defeatHold||lastLow){kind=0;answering=0;*prompt=0;}
 else if(ground[0].time||lowTarget()){
  kind=0;answering=0;col=ground[0].time?GOLD:JADE;
  snprintf(prompt,sizeof prompt,"%s",ground[0].time?(ground[0].request||ground[0].rising?"Getting up":"B   Get up   /   Exposed"):"A   Finish grounded rival");
 }
 if(!ground[0].time&&!lowTarget()&&ground[1].time&&mob[1].hp&&!kind&&!answering){
  snprintf(prompt,sizeof prompt,"%s",ground[1].rising?"Rival getting up":ground[1].time<32?"Rival stumbling":"Move closer to strike");
 }
 int rain=ch==2&&!assist;
 int blocked=answerId==1&&!shown&&(ch==1||ch==2);
 int rail=rain&&(kind==UI_BLADE||(!kind&&(answering||(!notice&&shown))));
 int reward=rain&&answering;
 int feedback=rain&&kind==UI_BLADE&&!answering&&(guard||dash||recover);
 if(rain&&kind==UI_WAVE&&curse>start)
  snprintf(prompt,sizeof prompt,"%s%s    L2   Jump at notch",undertow()?"Pull":"Wave",beat);
 const char *choice=blocked?"Ward up    /    B   Dash  +20 focus":"A   Riposte     /     B   Dash  +20 focus";
 if(answering&&!rain){
  if(!kind)*prompt=0;
  int top=kind?392:469;
  uiBand(224,top,512,56,12,0x070d19,245);
  box(280,top+43,400,4,0x52405a,255);
  box(280,top+43,min(400,400*answerTicks/answerLength()),4,JADE,255);
 }
 if(reward||feedback){
  uiBand(12,475,190,54,10,0x070d19,226);
  if(reward)box(26,518,162*answerTicks/answerLength(),4,JADE,255);
 }
 int f=assist&&kind&&uiWidth(2,prompt)<=434?2:uiWidth(1,prompt)>(kind?440:872)?0:1;
 if(intro)uiBand(211,63,538,38,10,0x070d19,221);
 if(mirror&&kind)uiBand(769,475,168,44,10,0x070d19,221);
 if(rail){
  uiBand(212,476,536,58,11,0x070d19,227);
  box(412,486,1,23,0x6f737e,169);box(587,486,1,23,0x6f737e,169);
  if(kind)uiMeter(kind,rem,total,start,end,col);
  else if(shown)box(426,518,150*min(92,exposed)/92,4,JADE,255);
 }else if(kind){
  uiBand(212,f==2?455:476,536,f==2?79:58,11,0x070d19,219);
  uiMeter(kind,rem,total,start,end,col);
 }else if(*prompt){
  int half=min(470,uiWidth(f,prompt)/2+30);
  uiBand(480-half,489,half*2,45,11,0x070d19,202);
 }
 // The objective keeps its own position while a spell or a second
 // sword borrows the lower prompt. Never display zero before expiry.
 int clockTint=orders.remaining*4<orders.limit?0xffa678:GOLD;
 if(orders.remaining){
  int left=358,top=4;
  uiBand(left,top,244,51,11,0x060e18,228);
  box(left+12,top+41,220,3,0x52405a,245);
  box(left+12,top+41,max(1,220*orders.remaining/orders.limit),3,clockTint,255);
  // Match the world pickup's two brass caps, binding and wax seal.
  box(left+15,top+15,32,12,0xffde97,255);
  loop(k,2){
   box(left+13+k*32,top+12,5,18,clockTint,255);
   box(left+18+k*24,top+14,2,14,0x7d4924,255);
  }
  box(left+27,top+14,8,14,0x128182,255);
  uiGem(left+31,top+23,4,5,0xcc3940,255);
 }
 flush(5,0);
 snprintf(stats,sizeof stats,"%d vial%s     %d focus",potions,potions==1?"":"s",focus);
 text(24,0,1,WHITE,"Zayd",0);text(107,5,0,GOLD,stats,0);
 if(orders.remaining){
  int tenths=(orders.remaining+5)/6;
  text(419,7,1,clockTint,"Orders",0);
  snprintf(title,sizeof title,"%d.%d s",tenths/10,tenths%10);
  text(513,7,1,WHITE,title,0);
 }else mid(5,uiWidth(1,title)>318?0:1,secondPhase&&chief?JADE:GOLD,title);
 if(answering&&!rain)mid(kind?396:473,1,JADE,choice);
 snprintf(foes,sizeof foes,"%d left",alive);
 text(669,0,1,WHITE,chief?names[ch]:"Guards",0);text(935-uiWidth(0,foes),5,0,GOLD,foes,0);
 if(assist){
  text(25,74,0,WHITE,recover?"X   Wait":"X   Guard",0);
  text(161,74,0,WHITE,cool?"B   Wait":"B   Dash",0);
 }
 if(intro)mid(66,0,WHITE,"At the ninth bell, they'll flood the lower city.");
 if(mirror&&kind)text(853,477,1,VIO,"L   Mirror",1);
 if(reward)text(107,481,rail?1:0,JADE,rail?"B  +20 focus":blocked?"B  Dash +20":"A Riposte / B Dash",1);
 else if(feedback)text(107,482,1,WHITE,guard?"Guard up":dash?"Dodging":"Recovery",1);
 if(rail){
  int gold=0xe8ca93,quiet=0x9fadc1;
  text(336,479,1,kind&&!recover?col:quiet,uiWidth(1,"Aim + X Parry")>142?"X  Parry":"Aim + X Parry",1);
  text(500,479,1,reward&&!blocked?JADE:shown?JADE:quiet,
    reward?(blocked?"Ward up":"A  Riposte"):shown?"A  Strike":"A  Cut",1);
  text(662,479,1,reward?JADE:cool?quiet:gold,"B  Dash",1);
 }else if(kind)text(492,f==2?456:f?479:484,f,col,prompt,1);
 else if(*prompt)mid(f?492:497,f,col,prompt);
}
