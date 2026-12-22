// Salma's bench. Work lights and flying scale are tied to the actual
// position along the fuller. Do not advance the combat random stream.
static void firelight(V c,float w,float h,int tint,int alpha){
 loop(i,32){
  float a=TAU*i/32,b=TAU*(i+1)/32;
  put(c,zero,tint,alpha,0,0);
  put(v(c.x+w*cosf(a),c.y+h*sinf(a),0),zero,tint,0,0,0);
  put(v(c.x+w*cosf(b),c.y+h*sinf(b),0),zero,tint,0,0,0);
 }
}
static void showSmith(void){
 glDisable(GL_DEPTH_TEST);glEnable(GL_BLEND);
 int dt=age-smithTime,last=workHits-1,heat=workHits&&dt<32;
 float flash=heat?(1-ease(dt,1,30))*(smithGood?1.f:.26f):0;
 int practice=paidJob()&&!smithDone;
 int tint=smithChoice?JADE:GOLD;
 box(0,0,960,540,0x060c13,255);
 firelight(v(346,264,0),650,332,0x204452,192);
 firelight(v(785,305,0),478,320,0x8f3218,176+12*sinf(age*.21f));
 // Blurred vents and a geometric grille at the mouth of the furnace.
 loop(i,11){
  float x=571+i*48;
  firelight(v(x,294+32*sinf(i*7+age*.036f),0),56,148,0xf06315,78);
  firelight(v(x,272+19*sinf(i*6+age*.053f),0),31,94,0xffad41,57);
 }
 loop(i,12){
  float x=512+46*i;
  for(int j=-1;j<=1;j+=2)uiStroke(v(x-j*49,156,0),v(x+j*49,382,0),10,0x1b1011,81);
 }
 uiFade(0,238,0x040911,243,0);uiFade(303,435,0x040911,0,252);
 box(0,435,960,105,0x040911,252);
 if(!calm)loop(i,52){
  float t=fmodf(i*.318f+age*(.0017f+.00053f*(i%5)),1.f);
  float x=630+(i*163%375)-132*t+7*cosf(t*12+i),y=370-244*t;
  firelight(v(x,y,0),4+i%4,6+i%6,0xff7322,99*(1-t));
  uiGem(x,y,1,2,0xffce6b,182*(1-t));
 }
 uiRule(58,114,844,151);
 flush(5,0);
 float roll=.07f+.19f*sinf(age*.023f);
 if(!calm&&heat)roll+=.074f*sinf(dt*1.7f)*flash;
 V axis=unit(v(1,-.058f,0)),slope=v(-axis.y,axis.x,0);
 V face=along(v(0,0,cosf(roll)),slope,sinf(roll));
 V rim=cross(face,axis);
 Pose p={v(-.464f,.032f,0),axis,face,rim,0,0,0,0};
 eye=v(0,0,.88f);view=v(0,0,-1);right=v(1,0,0);top=up;
 float notch=last<0?.19f:(float[]){.19f,.48f,.76f}[last];
 V point=bladePoint(p,notch);
 glDisable(GL_BLEND);glEnable(GL_DEPTH_TEST);
 nearDetail=1;cheap=0;mountSaif(p,0,2);
 lightMetal(.12f+.89f*flash,point);
 glDisable(GL_DEPTH_TEST);glEnable(GL_BLEND);
 if(heat&&!calm){
  V hit=project(point);hit.z=0;
  firelight(hit,100,69,0xff6c1a,121*flash);
  firelight(hit,39,20,0xffffae,237*flash);
  loop(i,38){
   float a=i*2.39996f,spd=1.45f+8.4f*fabsf(sinf(133.13f*(i+1)));
   V vel=v(spd*cosf(a),spd*sinf(a)-3,0);
   float t=max(.1f,dt+.35f-i%5);
   V hot=add(along(hit,vel,t),v(0,.173f*t*t,0));
   if(t<.25f||hot.y<120||hot.y>354)continue;
   uiStroke(hot,along(hot,add(vel,v(0,.346f*t,0)),-.83f),1+i%2,i%3?0xffb033:0xfff6cd,240*flash);
  }
 }
 loop(i,3){
  int x=807+i*31,c=i<workHits?((smithMarks>>i)&1?JADE:0xbe5739):0x435061;
  uiGem(x,51,11,14,c,255);uiGem(x,51,8,10,DARK,255);
  if(i<workHits)uiGem(x,51,5,6,c,255);
 }
 int goal=180+markCenter(),width=markWidth(),now=180+hammer();
 if(!smithDone){
  uiBand(172,386,616,14,7,0x364355,250);
  box(180,392,600,2,0xa5b5bc,180);
  loop(i,25)box(180+i*25,387,1,i%4?5:11,WHITE,116);
  uiBand(goal-width,378,2*width,30,8,0xffb344,220);
  uiBand(goal-width+3,381,2*width-6,24,6,0x6d3612,255);
  uiGem(goal,393,6,8,0xffdf7e,255);
  uiGem(now,393,12,29,0x04070b,255);
  uiGem(now,393,8,24,hotStrike()?JADE:WHITE,255);
 }else uiRule(213,365,534,116);
 uiRule(58,466,844,111);
 flush(5,0);
 char line[128];
 text(58,26,2,WHITE,"Salma's forge",0);
 snprintf(line,sizeof line,"%d silver     /     Dawn +%d",run.silver,run.blade);
 text(59,78,0,GOLD,line,0);
 snprintf(line,sizeof line,"%d perfect",perfectHits);
 text(862-uiWidth(0,line),76,0,JADE,line,0);
 if(smithDone){
  mid(390,2,smithDone==1?JADE:GOLD,smithDone==1?"Dawn tempered":"Salma pays for the repairs");
  if(smithDone==1)snprintf(line,sizeof line,"10 silver spent     /     +4 damage per cut");
  else snprintf(line,sizeof line,"+%d silver     /     No fee taken",earned);
  mid(485,1,WHITE,saveError?"Save failed. Check the card.":line);
 }else{
  const char *choice=practice?"Practice":smithChoice?"Temper Dawn":"Earn silver";
  text(58,137,1,tint,choice,0);
  const char*rule=practice?"This job has already been paid.":smithChoice?
   "Two perfect hits and 10 silver instead of wages":"4 silver plus 5 per perfect hit";
  text(901-uiWidth(0,rule),141,0,WHITE,rule,0);
  mid(422,1,GOLD,"A    Strike inside the gold mark");
  const char*hint=workHits?"B    Cancel":canQuench()?(smithChoice?"X    Choose wages           B    Leave":"X    Temper instead           B    Leave"):practice||run.blade>=2?"B    Leave":"Tempering requires 10 silver          B    Leave";
  mid(486,0,WHITE,hint);
 }
 flush(4,font);
}
