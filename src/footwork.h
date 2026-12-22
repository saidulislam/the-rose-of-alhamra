#include "phrasing.h"
// Ground contacts belong to world space. Choose the next support from
// measured motion, including knockback and circling, not input direction.
typedef struct {
 V caught[2],settled[2];float initialYaw[2];int folding,firstFree;
 V shuffleFrom,shuffleGoal;int shuffle,shuffleSide;
 V firstMark[2];int driving;
 V driveSeat,seatSpeed;
 V catchShift,carried[2],carrySpeed[2],kneePoint[2],kneeRate[2];float takeoffHip;
 V pivotPad[2],pivotTrail[2];float pivotLift[2];int plantedPad[2];
 float kneeYaw[2],toeYaw[2];V support[2],from[2],swingSpeed[2];int gather[2];
 V soles[2],stride;float phase,pace,cadence,pendulum,ankleTilt[2];
 V foot[2],before,velocity,start,goal;
 float heading[2],tilt,landing,load,brace,lastYaw,turn;
 V follow,transfer,ribs,waist;
 V lagged[2],previousGoal[2],displayed[2],counter;
 float oblique,loadSide,heel[2],stanceLoad;
 float pelvis,roll[2],facing,brake,bank,drop;
 int mode,beatStep,onFoot;
 int previous,step,span,elapsed,last,active;
} FootPlan;
static float supportRoll[N+1],supportRise[N+1];
// Each landing is fixed in world space before a shot begins. A scheduled
// swing crosses between two landings. The other ankle stays planted, even
// when the duellist turns quickly and the hips travel over the support foot.
typedef struct {int start,end;V pt;float yaw;} Landing;
typedef struct {Landing move[2][12];int n[2],cut;} StepTrack;
static void placeMark(StepTrack *p,int rival,int j,int start,int end,int sample,float width,float lead){
 Acting a=scenePose(rival,sample);
 float sign=j?1.f:-1.f;
 // Fit each landing once. Never drag a planted boot to chase a target.
 Shift3 q=takeAt(rival,sample);
 width+=.72f*q.width;lead+=sign*.67f*q.stride;
 V pt=along(along(rise(a.pos,.095f),dir(a.yaw+PI/2),width*sign),dir(a.yaw),lead);
 p->move[j][p->n[j]++]=(Landing){start,end,pt,a.yaw};
}
static void stageSteps(StepTrack *p,int rival){
 *p=(StepTrack){.cut=cut};
 int h=cuts[cut].hit;
 #define LAND(j,start,end,pose,width,lead) placeMark(p,rival,j,start,end,pose,width,lead)
 // On the oblique pass, start in a longer guard and keep the
 // rear boot behind the hip until the front foot has landed.
 int slip=!rival&&cut==1;
 LAND(0,-1,0,0,.158f,slip?-.247f:-.118f);
 // Match the pre-roll start of the opening advance.
 LAND(1,-5,-4,0,.164f,slip?.221f:.125f);
 float spread=((float[]){.17,.14,.206,.16,.192,.137,.18,.16})[cut];
 // The forward actor drives off the rear boot. The receiver widens
 // the base and draws up the back foot later. Avoid mirrored strides.
 int advancing=(cut==1||cut==4||cut==6)?!rival:rival;
 float sidestep=((float[]){.026,-.042,.047,-.02,.019,.035,-.028,0})[cut];
 float base=spread+(advancing?-.009f:.019f);
 if(cut<7){
  // Enter the shot during the advance. Close the back foot before
  // contact so both legs can absorb the bind without a running step.
  int take=firstBind()/2-(advancing?2:1);
  if(cut==5||(!rival&&cut==2))take--;
  float backWidth=base+.013f-sidestep-(slip?.061f:0);
  LAND(1,-4,take,firstBind()-3,base+sidestep,slip?.30f:advancing?.229f:.128f);
  LAND(0,take,firstBind()-2,firstBind()+1,backWidth,slip?-.393f:advancing?-.239f:-.278f);
  // Start a long crossing step with the supporting boot tucked
  // closer beneath the hip, without changing its landing mark.
  Landing *back=p->move[0];
  V stride=sub(back[1].pt,back[0].pt);
  float span=len(stride);
  back[0].pt=along(back[0].pt,stride,clamp((span-.29f)*.45f,0,.126f)/max(.001f,span));
 }else{
  int take=advancing?8:11;
  LAND(1,0,take,firstBind()-3,base+sidestep,advancing?.229f:.128f);
  LAND(0,take,min(19,firstBind()+(advancing?1:3)),firstBind()+1,
       base+.013f-sidestep,advancing?-.157f:-.249f);
 }
 if(rival){
  // The opponent gets a real second attack, supported by the
  // pursuing foot. Reset behind each bind before moving forward.
  switch(cut){
   case 0: LAND(1,19,30,27,.195f,.217f);LAND(0,31,43,41,.218f,-.237f);break;
   case 1: LAND(0,20,30,26,.16f,-.211f);LAND(1,31,43,40,.205f,.284f);break;
   case 2: LAND(0,19,30,28,.227f,-.232f);LAND(1,31,44,40,.202f,.269f);break;
   case 3: LAND(1,19,30,26,.18f,.213f);LAND(0,30,42,40,.185f,-.222f);
           LAND(1,44,55,53,.205f,.251f);break;
   case 4: LAND(1,20,32,29,.221f,.223f);LAND(0,34,47,45,.22f,-.252f);break;
   case 5: LAND(0,19,32,29,.168f,-.197f);LAND(1,34,47,45,.195f,.242f);break;
   case 6: LAND(1,19,30,26,.192f,.216f);LAND(0,31,42,41,.182f,-.212f);
           LAND(1,44,56,56,.16f,.148f);LAND(0,57,69,67,.176f,-.194f);
           LAND(1,70,81,78,.185f,.243f);break;
   default:LAND(1,19,26,25,.176f,.172f);
  }
  // Release one heel at a time. With the wolf both feet stay ahead
  // of his retreating hips. The Regent pulls each foot under in turn.
  if(cut==0){
   LAND(0,h,h+12,h+12,.186f,-.232f);
   LAND(1,h+12,h+26,h+24,.220f,.244f);
   LAND(0,h+26,h+42,h+47,.153f,-.316f);
  }else if(cut==5){
   // One running catch, then spread into the last failed step.
   LAND(0,h,h+10,h+13,.152f,-.176f);
   LAND(1,h+10,h+22,h+24,.202f,.144f);
   LAND(0,h+22,h+35,h+40,.190f,-.319f);
   LAND(1,h+36,h+48,h+50,.216f,.349f);
  }else if(cut==2){
   LAND(0,h,h+12,h+14,.208f,-.052f);
   LAND(1,h+12,h+24,h+24,.232f,.486f);
  }else if(cut==6){
   LAND(0,h,h+11,h+13,.166f,-.16f);
   LAND(1,h+11,h+21,h+27,.154f,.194f);
   LAND(0,h+21,h+33,h+38,.171f,-.34f);
   LAND(1,h+39,h+54,h+56,.184f,-.33f);
  }else if(cut==3){
   LAND(0,h,h+10,h+9,.16f,-.173f);
   LAND(1,h+10,h+23,h+32,.436f,.241f);
   LAND(0,h+23,h+35,h+36,.367f,-.312f);
  }else{
   LAND(0,h,h+10,h+13,.176f,-.17f);
   LAND(1,h+10,h+21,h+25,.165f,cut==4?.09f:.226f);
   LAND(0,h+21,h+32,h+36,.175f,cut==0||cut==7?-.322f:-.18f);
   if(cut==1||cut==4)
    LAND(1,h+32,h+44,h+45,.177f,cut==4?.341f:.164f);
  }
 }else if(cut==0){
  // The rear leg gathers under the centre of mass before the
  // forefoot pulls free. Reopen into guard behind the leading knee.
  LAND(1,h-17,h-3,h,.191f,.276f);
  LAND(0,h+3,h+17,h+16,.30f,-.49f);
  LAND(1,h+21,h+34,h+34,.24f,.21f);
  LAND(0,h+38,h+51,h+48,.18f,-.192f);
 }else if(cut==1){
  // Slip past Zahra, brake on the outside foot and pivot to face her.
  LAND(1,18,25,29,.288f,.355f);
  LAND(0,25,32,33,.165f,-.083f);
  LAND(1,32,40,42,.12f,.037f);
  LAND(0,40,51,53,.129f,.023f);
  LAND(1,51,63,63,.274f,.127f);
  LAND(0,63,73,74,.254f,.027f);
  LAND(1,73,84,83,.138f,.116f);
  LAND(0,84,93,92,.164f,-.162f);
  LAND(1,93,109,112,.149f,.158f);
 }else if(cut==5){
  // The outside foot catches Zayd before the point comes round.
  // The inside heel brakes his travel. Keep both soles planted as
  // he brings the blade back up, with no shuffling steps underneath the guard.
  LAND(0,19,26,31,115*.001f,-180*.001f);
  LAND(1,26,33,33,151*.001f,180*.001f);
  LAND(0,33,43,49,110*.001f,32*.001f);
  LAND(1,43,54,60,0.228f,0.042f);
  LAND(0,54,71,71,0.197f,0.026f);
  LAND(1,71,84,79,.219f,-.180f);
  // Catch the turn on the left instep, facing the new line. Land
  // the right boot behind the moving hips, its toe turned out to brake.
  LAND(0,84,95,101,.223f,.204f);
  LAND(1,95,111,122,.320f,-.186f);
  p->move[0][p->n[0]-1].yaw-=.138f;
  p->move[1][p->n[1]-1].yaw+=.590f;
 }else{
  if(cut==2){
   LAND(0,20,34,38,.176f,-.177f);
   LAND(1,34,46,47,.16f,.228f);
   LAND(0,49,64,67,.166f,-.18f);
   LAND(1,64,79,80,.169f,.189f);
  }else{
   if(cut==3||cut==6){
    LAND(1,22,35,39,.179f,.198f);
    LAND(0,35,46,49,.162f,-.181f);
    LAND(1,46,57,58,.173f,.16f);
    if(cut==6)LAND(0,57,69,69,.163f,-.161f);
   }
   if(cut==4)LAND(0,23,39,42,.213f,-.231f);
   if(cut!=3)LAND(1,cut==7?18:h-17,h-3,h,.191f,.276f);
   LAND(0,h-3,h+10,h+11,.168f,-.26f);
   if(cut==3)LAND(1,h+10,h+23,h+24,.164f,.205f);
   else LAND(1,h+20,h+36,h+42,.153f,.167f);
  }
  LAND(0,h+36,h+51,h+58,.157f,-.147f);
 }
 #undef LAND
}
static void markedFeet(FootPlan *p,int id){
 static StepTrack tracks[2];
 StepTrack *track=&tracks[!!id];
 if(!age||!track->n[0]||track->cut!=cut)stageSteps(track,!!id);
 p->step=-1;float high=0;
 loop(j,2){
  Landing *land=track->move[j];
  int idx=0;
  while(idx+1<track->n[j]&&age>land[idx+1].start)idx++;
  Landing a=land[idx?idx-1:0],b=land[idx];
  float t=clamp((age-b.start)/(float)(b.end-b.start),0.f,1.f);
  // The heel and instep follow different arcs.
  float blend=smooth(t),lift=sinf(PI*t);
  // Long passing steps need an even mid-stride speed.
  int opening=cut<7&&idx==1;
  if(opening)blend+=.036f*sinf(TAU*t)*lift*lift;
  else if(!id&&(cut==1||cut==5))blend+=.049f*sinf(TAU*t)*lift*lift;
  V foot=between(a.pt,b.pt,blend);
  float span=len(sub(b.pt,a.pt));
  float stepH=min(.168f,.049f+.103f*span);
  // Keep a drawn-up heel clear of the low hip through each passing cut.
  if(!id&&(cut==1||cut==5))stepH=min(stepH,cut==1?.09f:.112f);
  p->ankleTilt[j]=(-.51f+.78f*ease(t,.18f,.82f))*lift;
  float heading=a.yaw+wrap(b.yaw-a.yaw)*blend;
  // A short adjustment slides just above the floor, in contrast
  // to a passing stride. Landing softens the toe before the heel.
  float scale=.45f+.55f*ease(span,.045f,.40f);
  stepH=max(.041f,stepH*scale);p->ankleTilt[j]*=scale;
  // Skim the instep through the low turning recovery. A high marching
  // step would drive the thigh into the sash before the hips have risen.
  int skim=!id&&cut==5&&!j&&b.start==84;
  if(skim){
   stepH=.028f;p->ankleTilt[j]*=.26f;
  }
  if(opening){
   stepH=.031f+.033f*min(span,.65f);
   p->ankleTilt[j]*=.42f;
  }
  // Zayd clears the leading instep before withdrawing after Harith's cut.
  if(!cut&&!id&&j&&b.start==cuts[cut].hit+21){
   stepH+=.035f;
   p->ankleTilt[j]*=.5f+.5f*ease(t,.33f,.79f);
  }
  float swing=lift*lift;
  foot=along(foot,dir(heading+PI/2),(j?1:-1)*(opening?.014f:.032f)*swing);
  if(skim)foot=along(foot,dir(heading+PI/2),.061f*swing);
  p->foot[j]=rise(foot,stepH*swing*(1.14f-.28f*t));
  // Separate the ball cleanly from its mark at toe-off and on
  // approach, even in a low step with a long flight time.
  int passing=!id&&cut==1&&j&&b.start==cuts[cut].hit;
  if((opening||passing)&&t>0&&t<1)p->foot[j].y=max(.104f,p->foot[j].y);
  p->heading[j]=heading;
  if(t<1&&lift>high){
   high=lift;p->step=j;p->elapsed=age-b.start;p->span=b.end-b.start;
  }
 }
}
// Read only the required motion channels, phase-warping the free
// limb separately from the torso to honour world-space contacts.
static void gaitCapture(float phase,float run,int start,int count,float *out){
 float cursor=64.f*clamp(phase,0.f,1.f);
 int sample=min((int)cursor,63);
 float t=cursor-sample;
 const short *a=cmuGait[0][sample]+start,*b=cmuGait[1][sample]+start;
 const short *c=cmuGait[0][sample+1]+start,*d=cmuGait[1][sample+1]+start;
 loop(i,count){
  float walk=a[i]+(c[i]-a[i])*t,jog=b[i]+(d[i]-b[i])*t;
  out[i]=.0001f*(walk+run*(jog-walk));
 }
}
static float footwork(int id,V *hip,V *neck,V pos,V fw,V rt,float fall){
 static FootPlan plans[N+1];
 FootPlan *p=&plans[id];
 Actor *a=&mob[id];
 BodyKey action=perform(id,fall);
 Stumble stagger=loseBalance(id);
 action.waist+=stagger.waist;action.sink+=stagger.dip;
 action.weight+=stagger.shift;action.bank+=stagger.bank;action.reach+=stagger.lean;
 int metal=id?((int[]){0x60262c,0x412856,0x293149})[a->type]:0x263d52;
 int gold=id?0xbd8350:0xf4b554;
 if(id==1){
  metal=((int[]){0x813522,0x572478,0x146156,0x275089,0x664730,0x25334b,0x721634})[clamp(ch,0,6)];
  if(ch==2||ch==3)gold=0xb9e7ee;
 }
 V dx=sub(pos,p->before);dx.y=0;
 float heading=yaw(fw);
 // Let the hips begin turning during the load and absorb the last
 // quarter-turn into the recovery. The sword keeps its impact timing.
 int wheel=!id&&state==PLAY&&combo==2&&a->atk&&!fall&&!dash&&!leap;
 float uTurn=wheel?1.f-a->atk/(float)duration(combo):0.f,windYaw=0.f;
 if(wheel){
  float f=uTurn;
  float old=ease(f,.081f,.689f);
  float turn=ease(f,.023f,0.80f);
  float follow=(turn-old)*TAU+0.19f*pulse(f,0,.165f,.325f);
  heading+=follow;
  windYaw=.49f*follow;
 }
 int film=state==FINALE;
 int ticks=frame-p->previous;
 int reset=!p->active||(!age&&state!=PAUSE)||ticks>3||ticks<0||len(dx)>.78f||
  (state!=PAUSE&&p->mode!=state);
 // All seven models share slot one. Replant on a gallery change,
 // otherwise the new captain inherits both marks from the last one.
 static int galleryOwner=-1;
 if(id==1&&state==STUDY&&portrait>=3){
  if(galleryOwner!=portrait)reset=1;
  galleryOwner=portrait;
 }else if(id==1)galleryOwner=-1;
 if(state!=PAUSE)p->mode=state;
 // A root change may cover two fixed updates on a late presentation.
 // Integrate its average velocity instead of treating this as a shove.
 if(ticks>1)dx=mul(dx,1.f/ticks);
 int advance=frame!=p->previous&&state!=PAUSE&&!(impact&&state==PLAY);
 if(reset){*p=(FootPlan){.active=1,.last=id&1,.step=-1,.before=pos,.lastYaw=heading,.facing=heading,.mode=state};dx=zero;}
 p->previous=frame;
 if(advance){
  p->before=pos;
  // Keep the lower body under the shoulders through target switches
  // and high-speed turns. The hips catch up over several supporting steps.
  float delta=wrap(heading-p->facing);
  float turnLimit=wheel?.27f:.323f;
  float rate=clamp(delta*.49f,-turnLimit,turnLimit);
  p->facing=wrap(p->facing+rate);
  float yawRate=wrap(p->facing-p->lastYaw);
  p->turn+=(clamp(yawRate,-.43f,.43f)-p->turn)*.46f;p->lastYaw=p->facing;
  float impulse=len(sub(dx,p->velocity));
  float slowing=max(0.f,len(p->velocity)-dot(unit(p->velocity),dx));
  p->brake=max(.78f*p->brake,ease(slowing,.018f,.10f));
  p->velocity=between(p->velocity,dx,.42f);
  // A fast reversal shifts weight over the planted ankle. Widen the
  // recovery step after impact without adding another torso recoil.
  float brace=state==PLAY&&a->hp&&(a->hurt||a->stagger)?ease(impulse,.004f,.052f):0;
  p->brace=max(brace,p->brace*.855f);
  p->follow=between(p->follow,p->velocity,.235f);
 }
 heading=p->facing;fw=dir(heading);rt=cross(fw,up);
 float speed=len(p->velocity),runWeight=ease(speed,.009f,.078f);
 int dodge=!id&&dash&&state==PLAY,jumping=!id&&leap&&(state==PLAY||state==LESSON);
 float beat=film?age-cuts[cut].hit:0;
 int spin=!id&&(film?(cut==5&&beat>-31&&beat<36):combo==2&&a->atk);
 float settle=state==FINALE?ease(age,36,85):0;
 float strikePhase=a->atk?clamp(1-a->atk/(float)(id?22:duration(combo)),0.f,1.f):0;
 float followThrough=a->atk?ease(strikePhase,.10f,.47f)*(1-ease(strikePhase,.53f,1)):0;
 float pressure=a->wind?.9f:a->atk?.8f:(!id&&guard)?1:0;
 // Shift onto the rear heel before a cut. The lead knee then takes
 // the load on contact, followed by the hips and a delayed recovery.
 float windBack=a->atk?pulse(strikePhase,0,.14f,.35f):0;
 if(film){
  followThrough=id?pulse(beat,-2,10,34):pulse(beat,-13,1,23);
  windBack=id?0:pulse(beat,-29,-16,0);
  pressure=max(pulse(age,0,firstBind(),32),pulse(beat,-28,-6,36));
  if(cut==3||cut==6)pressure=max(pressure,pulse(age,30,41,53));
  if(cut==6)pressure=max(pressure,pulse(age,53,63,74));
 }
 if(advance)p->load+=(pressure-p->load)*.28f;
 float lunge=id==1&&ch==4&&state==PLAY&&a->atk?
  ease(strikePhase,0,.31f)*(1-ease(strikePhase,.48f,.925f)):0;
 if(!id&&film&&(cut==0||cut==4||cut==6))lunge=.84f*followThrough;
 if(!id&&state==PLAY&&lunging())lunge=pulse(strikePhase,.14f,.48f,.84f);
 float width=.161f+.041f*p->load-.031f*runWeight+.04f*p->brace;
 float offset=.167f+.077f*p->load-.145f*runWeight;
 // A fencer leads with the right hip. The captain squares his
 // shoulders and loads the back heel. A caster stands taller.
 int planted=state==PLAY||state==STUDY||state==TITLE||state==LESSON;
 float guardWeight=planted&&!dodge&&!jumping&&!fall?1-runWeight:0;
 float heavy=id==1&&(ch==4||ch==6),caster=id&&a->type==1&&!heavy;
 float depth=guardWeight*(1-p->load*.54f);
 width+=depth*(.018f+.034f*heavy-.025f*caster);
 offset+=depth*(.080f-.033f*heavy-.046f*caster);
 // Each captain sets a different distance with the lead foot. Fade the
 // stance out as locomotion takes over. Strike and landing marks stay fixed.
 int line=id?(id==1?clamp(ch,0,6)+1:1+id%6):0;
 float readyMix=(state==STUDY&&portrait?1.f:state==PLAY?.62f:0.f)*depth;
 width+=readyMix*((float[]){-.039f,.048f,-.038f,.022f,-.048f,.052f,-.013f,-.019f})[line];
 offset+=readyMix*((float[]){.052f,-.054f,-.099f,.057f,-.067f,-.021f,.075f,-.088f})[line];
 float pivot=ease(fabsf(p->turn),.046f,.32f);
 offset*=1-.55f*pivot;
 // Short steps under a turn, rather than wide circles with the boots.
 width*=1-.22f*pivot;
 if(spin){offset*=.42f;width*=wheel?1.18f:.92f;}
 float lateral=dot(p->velocity,rt);
 float sidestep=ease(fabsf(lateral),.018f,.071f);
 offset+=.094f*sidestep;
 if(!id&&state==FREE){
  float gather=ease(age,13,79);
  width-=.024f*gather;offset-=.129f*gather;
 }
 Watch watch=watchLine(id);
 float poised=watch.set*guardWeight;
 if(a->atk||a->wind||a->hurt||a->stagger||(!id&&(guard||landTime||mirrorFlash||riftFlash))||(id==1&&curse))
  poised=0;
 int cutting=state==PLAY&&a->atk&&!spin&&!dodge&&!jumping&&!fall;
 float commit=cutting?1-ease(strikePhase,.57f,.94f):0;
 // Keep a split stance through the hit. A sharp root acceleration here
 // comes from a lunge, so it must not narrow the stance as a run would.
 offset+=commit*(.087f*runWeight+.038f);
 width+=commit*.024f;
 // Below running pace the support and the swing must share a clock.
 // Independent gathering steps can lift both boots at once. Keep the
 // captured torso motion and alternate the two world-space footholds.
 if(advance){
  float pace=len(dx);
  int walk=!id&&state==PLAY&&!jumping&&!dodge&&!fall&&!a->atk&&!a->hurt&&!a->stagger&&
    pace<(p->onFoot?.048f:.043f)&&(pace>.002f||p->onFoot);
  // A quick about-face needs the dedicated pivot release. Retaining
  // the former support across half a turn would pull the knee inwards.
  if(fabsf(p->turn)>(p->onFoot?.105f:.072f))walk=0;
  if(guard&&fabsf(dot(dx,rt))>.018f&&fabsf(dot(dx,fw))<.021f&&fabsf(p->turn)<.09f)
   walk=0; // The dedicated guard shuffle already owns the supporting boot.
  // At the edge of reach restore the independent gathering steps
  // until both legs are back under the body.
  if(walk&&p->onFoot&&pace<.002f&&speed<.002f&&p->step<0)walk=0;
  if(walk)loop(j,2){
   V leg=sub(add(p->support[j],p->pivotTrail[j]),along(pos,rt,j?.092f:-.092f));
   leg.y=0;
   float reach=p->onFoot?.490f:.411f;
   if(len(leg)>reach)walk=0;
  }
  if(walk&&!p->onFoot){
   p->step=-1;
   loop(j,2)p->foot[j]=p->support[j];
  }
  p->onFoot=walk;
 }
 int onFoot=p->onFoot;
 if(onFoot){
  float walk=ease(speed,.002f,.017f);
  float across=ease(fabsf(dot(unit(p->velocity),rt)),.24f,.85f);
  offset+=walk*(.046f+.052f*p->load+.083f*across-offset);
  width+=walk*(.131f+.024f*p->load+.022f*across-width);
 }
 V anchor[2];
 loop(j,2){
  float sign=j?1.f:-1.f;
  anchor[j]=along(along(rise(pos,.095f),rt,width*sign),fw,offset*sign);
  if(j&&lunge>0)anchor[j]=along(anchor[j],fw,lunge*.136f);
  if(poised>0){
   anchor[j]=along(anchor[j],fw,watch.forward[j]*poised);
   anchor[j]=along(anchor[j],rt,sign*(.028f+watch.wide[j])*poised);
  }
  if(reset){p->foot[j]=anchor[j];p->heading[j]=heading;}
 }
 float lift=0,sway=0,compress=0;
 if(film)markedFeet(p,id);
 else if(advance&&!reset){
  if(dodge||jumping){
   // A long evasive step takes both feet off the floor between toe-off
   // and the lead foot's arrival. A vertical leap tucks the rear shin.
   p->step=-1;
   float phase=clamp((16-dash)/15.f,0.f,1.f);
   float air=sinf(PI*phase);
   float lead=dot(roll,rt)+dot(roll,fw)*.55f>=0?1.f:-1.f;
   loop(j,2){
    float side=j?1.f:-1.f;
    V target=anchor[j];
    if(dodge){
     // The planner may still be halfway through a walking stride.
     // Launch from the displayed boot rather than its future mark.
     if(dash>=15&&!reset)p->foot[j]=p->carried[j];
     int front=side==lead;
     float flight=front?ease(phase,.0f,.76f):ease(phase,.14f,1.f);
     float arc=sinf(PI*flight);
     float stride=front?.234f*arc-.058f*air:-.31f*arc-.071f*air;
     // The toes of the pushing foot trail. Lead foot rolls to its
     // heel as the shin comes through, before the other boot lands.
     p->ankleTilt[j]=arc*(front?-.21f+.53f*ease(flight,.18f,.84f):
                                      -.48f+.59f*ease(flight,.51f,1.f));
     target=along(target,roll,stride);
     target.y+=arc*(front?.110f:.162f);
    }
    if(jumping){
     float release=ease(39-leap,15,36);
     target=along(target,fw,(j?.133f-.12f*release:-.215f+.25f*release)*altitude);
     target.y+=altitude*(j?.25f-.19f*release:.136f+.051f*release);
    }
    // Blend relative to the moving root to avoid a hard first frame.
    V carried=add(p->foot[j],mul(dx,max(1,ticks)));
    if(jumping)carried.y=target.y;
    if(dodge){
     // Land on the leading sole, transferring the trailing limb later.
     target=along(target,rt,.039f*side*air*air);
     // Push off the trailing boot. Catch the lead heel before the
     // other leg comes through, even though the root is still braking.
     if(side!=lead)target=between(p->foot[j],target,ease(phase,.08f,.30f));
     if(side==lead&&phase>.73f){
      target.y=pos.y+.095f;
      target=between(target,p->foot[j],ease(phase,.73f,.87f));
     }
    }
    float flight=dodge?ease(phase,.115f,.26f)*(1-ease(phase,.73f,.87f)):1;
    if(dodge&&dash<=3){
     // If separation cuts the stride short, do not whip an airborne
     // ankle backwards through the other boot on the last dash tick.
     V shift=sub(target,p->foot[j]);shift.y=0;
     float cap=.083f+.050f*(dash-1);
     target=add(sub(target,shift),capped(shift,cap));
    }
    if(dodge&&phase<.29f){
     // Release the lead toe first, then allow the moving hip to carry
     // the trailing shin. Respect the first few frames of a late dash.
     float drive=ease(phase,0,.285f);
     V push=along(p->foot[j],dx,side==lead?.62f:.23f);
     target=between(push,target,.12f+.88f*drive);
    }
    p->foot[j]=between(carried,target,1-.42f*flight);
    p->heading[j]+=wrap(heading-p->heading[j])*.5f;
   }
   p->landing=1;
  }else if(fall>0){
   p->step=-1;
   loop(j,2){
    V rest=along(along(rise(pos,.095f),rt,j?.16f:-.152f),fw,j?.31f:-.307f);
    p->foot[j]=between(p->foot[j],rest,.08f+.33f*fall);
    p->heading[j]+=wrap(heading-p->heading[j])*.22f;
   }
  }else{
   if(p->landing>0){
    if(p->landing>=.99f)loop(j,2)p->foot[j].y=pos.y+.095f;
    p->landing=max(0.f,p->landing-.12f);
   }
   // An attack can arrive halfway through a guard adjustment. Transfer
   // the swing to the lead leg without teleporting the trailing heel.
   int attackTick=(id?22:duration(combo))-a->atk;
   if(cutting&&attackTick<=1&&!p->beatStep&&fabsf(p->turn)<.13f){
    loop(j,2){
     p->foot[j]=p->support[j];p->gather[j]=0;
    }
    p->step=-1;
   }
   p->beatStep=cutting;
   if(cutting&&p->step!=0&&p->foot[0].y>pos.y+.095f)
    p->foot[0].y=max(pos.y+.095f,p->foot[0].y-.033f*max(1,ticks));
   // Let the trailing boot catch a backward blow. Sending the lead
   // foot back first would scissor the legs during the recoil.
   int retreat=id&&state==PLAY&&!a->atk&&p->brace>.25f&&dot(p->velocity,fw)<-.012f;
   if(retreat&&p->step==1&&p->elapsed<=3&&p->foot[1].y<pos.y+.133f){
    p->foot[1].y=pos.y+.095f;
    p->step=-1;
   }
   if(onFoot)loop(j,2)if(j!=p->step)p->foot[j]=p->support[j];
   if(p->step<0){
    float worst=.106f+.011f*(1-runWeight)-.035f*runWeight;int next=-1;
    worst-=.062f*poised;
    loop(j,2){
     V error=sub(anchor[j],p->foot[j]);
     V ahead=along(error,p->velocity,2.7f);
     float score=.59f*len(error)+.41f*len(ahead)+.088f*fabsf(wrap(heading-p->heading[j]));
     float side=j?1.f:-1.f;
     score+=.072f*p->brace*side*dot(unit(p->velocity),rt);
     if(dot(sub(p->foot[j],pos),rt)*side<.084f)score+=.10f;
     if(onFoot){
      // Take the outside boot first when opening the stance laterally.
      score+=.066f*side*clamp(dot(dx,rt)/.032f,-1.f,1.f);
      V support=add(p->support[j],p->pivotTrail[j]);
      float stretch=len(sub(support,along(pos,rt,.092f*side)));
      score+=1.25f*ease(stretch,.315f,.480f);
      if(p->foot[j].y>.103f)score+=.5f;
     }
     if(j==p->last)score*=onFoot?.34f:.65f;
     if(score>worst){worst=score;next=j;}
    }
    // Start the leading foot as the rear hip loads, so it is down
    // before the sword sweeps through. Keep the rear foot for push-off.
    if(a->atk&&!spin&&strikePhase<.24f&&fabsf(p->turn)<.13f){
     if((!id||cutting)&&strikePhase<.075f)next=1;
     if(cutting&&p->foot[0].y>pos.y+.116f&&p->foot[1].y<pos.y+.10f)next=-1;
     else if(next==0)next=-1;
    }
    if(retreat&&dot(sub(anchor[0],p->foot[0]),fw)<-.046f)next=0;
    if(onFoot&&p->support[0].y<=.096f&&p->support[1].y>.104f)next=1;
    if(onFoot&&p->support[1].y<=.096f&&p->support[0].y>.104f)next=0;
    if(next>=0){
     p->step=next;p->elapsed=0;
     p->span=(int)clamp(10.5f-speed*67.f-pivot*3.2f-p->brace*1.8f-sidestep*1.4f,4.f,10.f);
     if(onFoot)p->span=(int)clamp(11.5f-speed*112.f-5*pivot,5,11);
     if(a->atk&&next==1&&strikePhase<.24f)p->span=min(p->span,id?5:8);
     if(cutting&&!id&&next==1&&strikePhase<.1f)p->span=lunging()?12:10;
     if(poised>.8f)p->span=12;
     if(cutting&&!next)p->span=min(p->span,7);
     if(retreat&&!next)p->span=6;
     if(spin)p->span=wheel?(uTurn<.24f?8.0f:6.0f):4;
     p->start=p->foot[next];
     p->goal=along(anchor[next],p->velocity,p->span*1.67f*(1-(id?.48f*p->brace:0.f)));
     if(cutting&&!next)p->goal=anchor[next];
    }
   }
   if(p->step>=0){
    int j=p->step;
    if(onFoot){
     // Shorten the free arc when the standing leg reaches its limit.
     V support=add(p->support[1-j],p->pivotTrail[1-j]);
     float beyond=len(sub(support,along(pos,rt,j?-.092f:.092f)));
     if(beyond>.315f&&p->span-p->elapsed>2)p->elapsed++;
    }
    p->elapsed=min(p->span,p->elapsed+max(1,ticks));
    float t=p->elapsed/(float)p->span;
    // Correct an unfinished stride when its destination moves, then
    // commit the foot before landing to prevent skating on contact.
    V goal=along(anchor[j],p->velocity,p->span*(1.67f-t)*(1-(id?.48f*p->brace:0.f)));
    // In a backward gather the lead heel follows the retreating hip.
    // Its next mark should retain a split stance after deceleration.
    if(id&&state==PLAY&&j&&!a->atk&&!a->wind){
     float back=ease(-dot(p->velocity,fw),.004f,.029f);
     goal=between(goal,anchor[j],.88f*back);
    }
    if(cutting&&j&&strikePhase<(id?.29f:.51f)){
     // Place the lead heel at the end of the authored advance. Do
     // not extrapolate a peak root velocity beyond deceleration.
     float remaining;
     if(!id){
      remaining=lunging()?1.11f*(1-ease(strikePhase,.145f,.51f)):
        .34f*(1-ease(strikePhase,.09f,.395f));
     }else{
      float stride=id==1&&ch==4?.079f:id==1&&!ch?.071f:.044f;
      remaining=id==1&&ch==4&&secondPhase?1.32f-keeperDrive(22-a->atk):max(0,a->atk-18)*stride;
     }
     V target=along(along(rise(pos,.095f),rt,.207f),fw,
        (lunge>0||(!id&&lunging())?.394f:.327f)+remaining);
     goal=between(goal,target,.97f*(1-pivot));
    }
    // Predict the yaw of the free foot without disturbing the support.
    V arc=sub(anchor[j],pos);
    goal=along(goal,cross(arc,up),clamp(p->turn*(1-t)*p->span,-.48f,.48f));
    if(cutting&&!j&&strikePhase>.25f&&strikePhase<.74f)
     goal=between(goal,anchor[j],.92f*(1-pivot));
    p->goal=between(p->goal,goal,spin?.65f:(.34f+.31f*pivot)*(1-ease(t,.7f,1)));
    float h=clamp(.03f+len(sub(p->start,p->goal))*.122f,.042f,.137f);
    if(onFoot)h=min(.074f,h);
    if(state==PLAY){
     h+=.048f*poised+.034f*commit+.019f*sidestep;
     if(spin)h+=wheel?.09f:.045f;
    }
    // Strike the heel gently, carry the free toe over the stance ankle.
    float liftCurve=sinf(PI*t);
    // On a retreat, gather beneath the hips early and shorten the
    // downstroke. Preserve the start and landing positions.
    float gather=id&&j&&state==PLAY&&!a->atk&&!a->wind&&p->span>5?
     ease(dot(sub(p->start,p->goal),fw),.09f,.28f):0.f;
    if(gather>0){
     liftCurve=sinf(PI*(t+.09f*gather*liftCurve));
     h*=1-.23f*gather;
    }
    V path=between(p->start,p->goal,smooth(t+.081f*gather*liftCurve));
    V around=along(path,rt,(j?1.f:-1.f)*(.012f+.023f*pivot+.041f*poised+.028f*commit)*liftCurve);
    float height=h*liftCurve*(.36f+.64f*liftCurve)*(1.14f-.28f*t);
    if(cutting)height=max(0.f,height-(p->start.y-.095f)*(1-smooth(t)));
    p->foot[j]=rise(around,height);
    if(p->elapsed>=p->span){
     p->last=j;p->step=-1;
     if(!id&&speed>.044f&&state!=FINALE&&state!=STUDY&&p->cadence<.1f&&a->atk)fx(11);
    }
   }
   loop(j,2){
    // Keep the stance foot anchored. Pivot on its heel when the torso
    // turns past a comfortable ankle angle. Only slide at full reach.
    float angle=wrap(heading-p->heading[j]);
    float turn=j==p->step?.53f:spin?.65f:.38f*ease(fabsf(angle),.10f,.47f);
    V beforeTurn=dir(p->heading[j]);p->heading[j]+=angle*turn;
    V foot=p->foot[j],socket=along(pos,rt,j?.092f:-.092f);
    if(j!=p->step)foot=along(foot,sub(beforeTurn,dir(p->heading[j])),.058f);
    V delta=sub(foot,socket);delta.y=0;
    float distance=len(delta);
    float limit=.384f+.031f*runWeight;
    if(cutting&&j==p->step)limit+=.086f;
    if(distance>limit)foot=along(foot,delta,-(distance-limit)/distance);
    float side=j?1.f:-1.f;
    float spread=dot(sub(foot,pos),rt)*side;
    float toeRoom=.095f;
    if(j!=p->step){
     // A planted foot may cross the hip centreline briefly when
     // turning, as long as the free shin is safely in front or behind.
     float alongStride=fabsf(dot(sub(foot,p->foot[1-j]),fw));
     toeRoom-=.118f*ease(alongStride,.06f,.37f);
    }
    if(spread<toeRoom)foot=along(foot,rt,side*(toeRoom-spread));
    // Limit under-load correction. When the fighter must gather
    // quickly, release the heel and let the free leg carry the step.
    if(j!=p->step){
     V correction=sub(foot,p->foot[j]);float amount=len(correction);
     if(amount>.009f){
      foot=add(p->foot[j],capped(correction,.009f));
      float gap=len(sub(foot,p->foot[1-j]));
      if(gap<.185f)foot=along(foot,rt,side*(.185f-gap));
      V stretch=sub(foot,socket);stretch.y=0;
      float limit=.432f;
      if(len(stretch)>limit)foot=along(socket,unit(stretch),limit);
      foot.y=pos.y+.095f;
     }
    }
    // Keep the hip socket over the same-side ankle at the end of
    // a turn to avoid an inverted shin as the next stride begins.
    float outside=dot(sub(foot,pos),rt)*side;
    if(outside<-.015f)foot=along(foot,rt,side*(-.015f-outside));
    p->foot[j]=foot;
   }
  }
 }
 // Project only the free leg away from the supporting boot. Preserve
 // ankle spacing under abrupt reversals without sliding both soles.
 if(advance&&!film&&!fall&&!jumping&&!dodge){
  int freeLeg=p->step>=0?p->step:p->last;
  float side=freeLeg?1:-1;
  V a=p->foot[1-freeLeg],b=p->foot[freeLeg];
  float reach=dot(sub(b,a),rt)*side;
  float front=fabsf(dot(sub(b,a),fw));
  float width=.188f-.067f*ease(front,.14f,.32f);
  if(reach<width)p->foot[freeLeg]=along(b,rt,(width-reach)*side);
 }
 // Base the cadence on stride length. At full sprint the two airborne
 // intervals separate heel contacts. In a measured advance they overlap,
 // leaving both soles down while the weight changes sides.
 float gaitRise=0,drive=0,gaitShift=0;
 float trunkTrack[6]={0};
 if(!film){
  float speedIn=len(dx);
  int walking=!jumping&&!dodge&&!fall&&!reset&&speedIn>.022f&&speedIn<.137f&&
    !a->atk&&!a->hurt&&!a->wind&&!a->stagger&&fabsf(p->turn)<.162f&&dot(p->velocity,dx)>0;
  if(advance){
   if(walking){
    if(p->pace<.005f){
     int rear=dot(sub(p->foot[1],p->foot[0]),dx)>0?0:1;
     p->phase=rear?.914f:.414f;
    }
    p->pace=min(1.f,p->pace+.18f*ticks);
    p->stride=between(p->stride,dx,.5f);
   }else{
    p->pace=max(0.f,p->pace-(dodge||jumping||fall?1.f:.1667f*ticks));
   }
  }
  drive=smooth(p->pace);
  if(drive>.00001f) {
   float strideSpeed=max(.022f,len(p->stride));
   float sprint=ease(strideSpeed,.032f,.085f);
   float rate=.0195f+.013f*sprint+.006f*ease(strideSpeed,.021f,.047f);
   float planted=min(.548f,.661f*rate/strideSpeed);
   if(advance){
    float was=p->phase;
    p->phase+=rate*ticks;
    if(!id&&drive>.61f&&((was<.5f&&p->phase>=.5f)||p->phase>=1))fx(11);
    p->phase-=floorf(p->phase);
   }
   // The capture coordinate frame is +Z forward, -X right. The
   // extracted channels already include the mirrored right axis.
   gaitCapture(p->phase,sprint,0,6,trunkTrack);
   float straight=ease(dot(unit(p->stride),fw),.17f,.94f);
   float amount=drive*(.41f+.59f*straight);
   gaitRise=amount*trunkTrack[0]*.94f;
   gaitShift=drive*trunkTrack[1];
   p->pendulum=trunkTrack[2]*straight;
   trunkTrack[3]*=amount;trunkTrack[4]*=amount;trunkTrack[5]*=amount;
   loop(j,2){
    float sign=j?1:-1;
    float phase=p->phase+(j?.5f:0);phase-=floorf(phase);
    float airborne=clamp((phase-planted)/(1-planted),0.f,1.f);
    float wave=sinf(PI*airborne),knee=wave*wave;
    float trace[4];
    gaitCapture(airborne,sprint,6,4,trace);
    // Preserve a compact sidestep. The forward stride begins with
    // the heel rising while the forefoot remains behind the hips.
    float travel=smooth(airborne);
    travel+=straight*.83f*(trace[0]-travel);
    float gait=(.5f*planted-phase+travel)/rate;
    V move=mul(p->stride,gait);
    float arm=len(move);
    if(arm>.354f)move=mul(move,(.354f+.125f*(1.f-.125f/(.125f+arm-.354f)))/arm);
    V landing=along(rise(add(pos,move),.095f),rt,sign*(.117f-.016f*sprint+.014f*knee+.58f*straight*trace[3]));
    // On a lateral pass keep the lead and trailing ankles on separate
    // tracks. The inside leg closes to the guard without crossing over.
    float inner=sign*dot(sub(landing,pos),rt);
    if(inner<.066f)landing=along(landing,rt,sign*(.066f-inner));
    landing=along(landing,fw,sign*.108f*sidestep);
    float carry=.087f*knee;
    landing=rise(landing,carry+straight*(trace[1]-carry));
    V next=between(p->foot[j],landing,drive);
    if(advance&&p->cadence>0){
     V offset=sub(next,p->soles[j]);
     float diff=len(offset),cap=(.126f+.168f*sprint)*max(1,ticks);
     if(diff>cap)next=along(p->soles[j],offset,cap/diff);
    }
    if(advance){
     p->soles[j]=next;
     p->ankleTilt[j]=straight*trace[2]-.28f*(1-straight)*wave;
    }
   }
  }
  p->cadence=drive;
 }
 // The nominal tracks can disagree during the transition from a running
 // cycle to a fighting step. Keep the actual weight-bearing heel fixed in
 // world space across that transition. If the stance becomes untenable,
 // take a short gathering step instead of dragging the boot after the hip.
 V ankle[2];
 loop(j,2)ankle[j]=drive?p->soles[j]:p->foot[j];
 int lockable=!film&&!fall&&!jumping&&!dodge;
 loop(j,2){
  if(!lockable||reset){
   p->support[j]=ankle[j];p->gather[j]=0;p->swingSpeed[j]=zero;
   continue;
  }
  if(onFoot){
   p->gather[j]=0;
   ankle[j]=p->foot[j];
   // Lower a carried boot on entry, then keep that stance mark.
   int swinging=j==p->step||(p->step<0&&j==p->last&&p->support[j].y>.096f);
   if(!swinging){
    ankle[j]=p->support[j];
    ankle[j].y=max(.095f,ankle[j].y-.027f*max(1,ticks));
   }else{
    // Allow for the supporting ankle pivoting around the ball.
    V mark=add(p->support[1-j],p->pivotTrail[1-j]);
    V gap=sub(ankle[j],mark);gap.y=0;
    float sep=len(gap);
    if(sep<.242f)ankle[j]=along(ankle[j],unit(gap),.242f-sep);
   }
   p->ankleTilt[j]=0;
   continue;
  }
  float sign=j?1:-1;
  V home=p->support[j],goal=ankle[j];
  V reach=sub(home,along(pos,rt,.092f*sign));reach.y=0;
  float room=dot(sub(home,pos),rt)*sign;
  float strain=len(sub(home,goal));
  float spacing=len(sub(home,ankle[1-j]));
  // A fast turn uses the free boot to find its next mark. Avoid
  // starting a second gather while the support should be pivoting.
  if(wheel&&advance&&p->step==1-j&&room>-.14f){
   p->gather[j]=0;
   ankle[j].y=.095f;
   continue;
  }
  if(!advance)ankle[j]=home;
  else if(!p->gather[j]&&home.y<=.096f&&goal.y<.102f){
   int support=a->atk&&!spin&&((!j&&strikePhase<.33f)||(j&&strikePhase>.25f&&strikePhase<.68f));
   // Keep the lead sole down until the hips have left the lunge.
   // Short follow-through steps here lifted the entire boot under load.
   int catchFoot=cutting&&j&&strikePhase>.29f&&strikePhase<.89f&&p->brace<.1f;
   support|=catchFoot;
   float limit=catchFoot?.566f:support?.494f:.438f;
   if((support||strain<.109f)&&room>-.026f&&dot(reach,reach)<limit*limit&&spacing>.204f)
    ankle[j]=home;
   else if(strain>.013f) {
    p->gather[j]=5;p->from[j]=home;
   }
  }
  if(advance&&p->gather[j]){
   int left=max(0,p->gather[j]-max(ticks,1));
   float t=1-left*.2f;
   // Release the rear foot promptly when changing direction. Keeping it
   // behind the turning hips would draw the knee across the standing leg.
   float pivotStep=ease(fabsf(p->turn),.08f,.22f);
   V next=between(p->from[j],goal,smooth(t)+.27f*pivotStep*sinf(PI*t));
   float height=clamp(.029f+len(sub(goal,p->from[j]))*.129f,.042f,.082f);
   next.y=max(goal.y,next.y+height*sinf(t*PI));
   float sideRoom=sign*dot(sub(next,pos),rt);
   if(sideRoom<.055f)next=along(next,rt,sign*(.055f-sideRoom));
   ankle[j]=next;p->gather[j]=left;
  }
 }
 // Shuffle sideways under guard. An ordinary running stride here
 // swings the rear foot through the planted boot. Advance the outside
 // leg first and draw up the inside leg only once the weight is over
 // the first landing. Both marks are in world space.
 if(!id&&state==PLAY&&advance&&!reset&&lockable&&guard&&!a->hurt&&
     fabsf(dot(dx,rt))>.018f&&fabsf(dot(dx,fw))<.021f&&len(dx)<.041f&&fabsf(p->turn)<.09f){
  int side=dot(dx,rt)>0?1:-1;
  if(p->shuffle<=0){
   p->shuffle=1;p->shuffleSide=side;
  }
  // Two eight-tick steps fit one guard. If the root changes
  // direction, retarget the free leg and keep the stance foot.
  int span=8;
  if(side!=p->shuffleSide){
   p->shuffle=p->shuffle>span?1:span+1;p->shuffleSide=side;
  }
  int lead=p->shuffle<=span;
  int j=lead?(side>0):(side<0);
  int t=p->shuffle-(lead?0:span);
  if(t==1){
   p->shuffleFrom=p->support[j];
   V mark=along(rise(pos,.095f),dx,span-1);
   mark=along(mark,rt,side*(lead?.36f:-.155f));
   p->shuffleGoal=along(mark,fw,j?.182f:-.182f);
  }
  float u=min(1.f,(t+max(1,ticks)-1)/(float)span);
  ankle[j]=rise(between(p->shuffleFrom,p->shuffleGoal,smooth(u)),.073f*sinf(PI*u));
  ankle[1-j]=p->support[1-j];
  ankle[1-j].y=max(.095f,ankle[1-j].y-.039f*ticks);
  p->gather[j]=p->gather[1-j]=0;
  p->ankleTilt[j]=-.13f*sinf(TAU*u);p->ankleTilt[1-j]=0;
  p->shuffle=u>=1?(lead?span+1:1):p->shuffle+max(1,ticks);
 }else if(advance&&p->shuffle){
  // Hand the last stance back to the ordinary step planner. On
  // stopping, set down the moving boot before resuming guard.
  int stop=lockable&&state==PLAY&&!a->atk&&len(dx)<.006f&&!a->hurt;
  if(stop){
   p->step=-1;
   loop(j,2){
    V mark=p->support[j];
    mark.y=max(.095f,mark.y-.035f*ticks);
    ankle[j]=p->foot[j]=mark;p->gather[j]=0;
   }
  }
  // Withdraw the captured stride first, then let idle steps resume.
  p->shuffle=stop&&p->pace>0?-1:0;
 }
 // Bashir commits to a long, straight advance. Place two successive
 // supports on that line before the final point extension, allowing
 // the lead boot to arrive ahead of the hip instead of chasing it.
 float driveRoll[2]={0};
 if(id==1&&ch==4&&secondPhase&&state==PLAY&&lockable&&(a->wind||a->atk)){
  int beat=a->wind?-a->wind:22-a->atk;
  if(beat>=-17&&beat<=17){
   V line=dir(a->ang),across=cross(line,up);
   V mark=along(rise(pos,.095f),line,-keeperDrive(beat));
   if(beat==-17||reset||!p->driving){
    loop(j,2)p->firstMark[j]=p->support[j];
   }
   p->driving=1;
   loop(j,2){
    float start=j?-17:-10,end=j?-10:-2;
    float release=j?-3:7,land=j?6:14;
    float t=clamp((beat-start)/(end-start),0.f,1.f);
    float u=clamp((beat-release)/(land-release),0.f,1.f);
    V post=along(along(mark,line,j?.631f:.710f),across,j?.243f:-.208f);
    V brace=along(along(mark,line,j?1.705f:.967f),across,j?.263f:-.212f);
    V point=between(between(p->firstMark[j],post,smooth(t)),brace,smooth(u));
    float loft=(j?.069f:.077f)*sinf(PI*t)+(j?.081f:.062f)*sinf(PI*u);
    V arc=along(rise(point,loft),across,(j?.24f:-.25f)*loft);
    float mix=ease(beat,-17,-15)*(1-ease(beat,12,17));
    driveRoll[j]=mix*(-.27f*sinf(TAU*t)-.28f*sinf(TAU*u));
    ankle[j]=between(ankle[j],arc,mix);
   }
  }else p->driving=0;
 }else p->driving=0;
 if(lockable&&advance){
  // Keep a mid-air target change from snapping the ankle across the
  // stance leg in one frame. Delay heel contact until the stride arrives.
  loop(j,2){
   V from=p->support[j],delta=sub(ankle[j],from);
   float maxStep=(.127f+.048f*pivot+.026f*runWeight)*max(1,ticks);
   if(p->driving)maxStep=max(maxStep,.207f);
   // Carry momentum across a change in swing target. Keep the stance
   // locked, and shed any remaining travel before heel contact.
   if(!onFoot&&!p->driving&&!reset&&ticks==1&&(from.y>.096f||ankle[j].y>.096f)){
    V change=sub(delta,mul(p->swingSpeed[j],.50f));
    float blend=.52f*ease(len(change),.014f,.098f)*ease(len(delta),.022f,.065f);
    V adjusted=along(ankle[j],change,-blend);
    float miss=len(sub(adjusted,ankle[j]));
    if(ankle[j].y>=.0965f||miss>=.025f){
     // Preserve the authored toe height until the remaining horizontal
     // travel fits in the landing. Leave small last corrections alone.
     adjusted.y=max(ankle[j].y,.095f+.019f*ease(miss,.022f,.057f));
     ankle[j]=adjusted;
     delta=sub(ankle[j],from);
    }
   }
   if(cutting&&!id&&lunging())maxStep*=1.28f;
   if(cutting&&!j&&strikePhase<.67f){
    // In the long thrust the lead leg is still airborne when the
    // trailing knee straightens. Release that ankle on its own arc
    // instead of waiting for the front heel to touch down.
    float behind=dot(sub(pos,ankle[j]),fw);
    float slip=ease(behind,.43f,.61f);
    if(slip>0){
     float carry=max(0.f,behind-.475f)*slip;
     ankle[j]=along(ankle[j],fw,carry);
     ankle[j].y=max(ankle[j].y,.095f+.061f*slip);
     delta=sub(ankle[j],from);
    }
   }
   float distance=len(delta);
   if(!reset&&distance>maxStep){
    ankle[j]=along(from,delta,maxStep/distance);
    float left=distance-maxStep;
    ankle[j].y=max(ankle[j].y,.095f+min(.046f,.35f*left));
   }
  }
  V gap=sub(ankle[1],ankle[0]);
  float sep=len(gap);
  if(sep<.202f){
   int freeFoot=ankle[1].y>ankle[0].y;
   V shift=mul(unit(along(gap,rt,.006f)),(.204f-sep)*(freeFoot?1:-1));
   ankle[freeFoot]=add(ankle[freeFoot],shift);
  }
  loop(j,2){
   p->swingSpeed[j]=mul(sub(ankle[j],p->support[j]),1.f/max(1,ticks));
   p->support[j]=ankle[j];
  }
 }
 // Filter only the free portion of each trajectory. Delay rapid changes
 // in target by a fraction of a frame. Keep the planner's actual contact
 // on the floor, separate from the visual arc, to avoid feedback.
 loop(j,2){
  V target=ankle[j];
  if(reset||!lockable||(advance&&ticks>1)){
   p->lagged[j]=p->previousGoal[j]=target;
  }else if(advance){
   V last=p->previousGoal[j],older=p->lagged[j];
   V mean=between(between(older,target,.5f),last,.5f);
   float blend=p->driving?.51f:.77f;
   if(onFoot)blend=.52f;
   // Catch small landings directly. Dragging the last few millimetres
   // out over a further frame sacrifices a full tick of double support.
   if(target.y<=.096f)blend*=ease(len(sub(last,target)),.002f,.012f);
   if(last.y<=.096f&&target.y<=.096f)blend=0;
   V filtered=between(target,mean,blend);
   if(blend>0&&target.y<=.096f&&last.y>.096f){
    // Preserve clearance until the remaining travel is resolved.
    float left=len(sub(filtered,target));
    filtered.y=max(filtered.y,.095f+.013f*ease(left,.002f,.044f));
   }
   p->lagged[j]=last;p->previousGoal[j]=target;
   // Settle a nearly stationary boot squarely onto the contact.
   if(target.y<=.096f&&len(sub(filtered,target))<.003f)filtered=target;
   ankle[j]=filtered;
  }
  // Repeated presentation of a hit-stop frame must retain the solved
  // arc, including its sub-frame lag, until the simulation advances.
  if(reset||advance||(!lockable&&p->mode!=PLAY))p->displayed[j]=ankle[j];
  else ankle[j]=p->displayed[j];
 }
 // On a retreat the forward boot rolls off its heel, then lands
 // ball first. Finish the transfer before the hips settle. Keep
 // the pad locked while the ankle rotates down to absorb weight.
 float retract=0,phaseBack=0;
 int touchDown=p->step<0&&p->last==1&&p->elapsed==p->span&&p->heel[1]>.10f;
 if(id&&state==PLAY&&lockable&&!a->atk&&!a->wind&&!p->driving&&
    p->span>=9&&(p->step==1||touchDown)){
  float travel=dot(sub(p->start,p->goal),fw);
  retract=ease(travel,.10f,.25f)*(1-ease(travel,.42f,.58f))*(1-ease(fabsf(p->turn),.065f,.15f));
  phaseBack=clamp(p->elapsed/(float)(p->span-2),0.f,1.f);
  if(p->step<0)retract*=1-ease(len(sub(ankle[1],p->goal)),.012f,.036f);
  if(retract>0){
   float t=phaseBack;
   float height=(.042f+.091f*travel)*sinf(PI*t);
   height*=.38f+.62f*ease(t,.11f,.36f);
   V arc=rise(between(p->start,p->goal,smooth(t)),height);
   arc=along(arc,rt,.245f*height);
   ankle[1]=between(ankle[1],arc,retract);
  }
 }
 if(wheel&&advance&&p->step>=0){
  int stance=1-p->step;
  float phase=p->elapsed/(float)p->span;
  if(phase>=.13f&&ankle[stance].y<.13f&&len(sub(p->carried[stance],ankle[stance]))<.196f){
   ankle[stance].y=.095f;
   p->displayed[stance]=ankle[stance];
  }
 }
 if(p->step>=0){
  lift=sinf(PI*p->elapsed/(float)p->span);
  sway=(p->step?-.018f:.018f)*lift;
 }
 if(advance){
  // Weight passes onto the supporting hip while the opposite socket
  // drops. Derive support from the solved feet, including gathering
  // steps, so a planted knee never follows a phantom running phase.
  float supported=ease(ankle[0].y-pos.y,.096f,.173f)-ease(ankle[1].y-pos.y,.096f,.173f);
  if(dodge||jumping||fall)supported=0;
  p->loadSide+=.40f*(supported-p->loadSide);
  p->oblique+=.33f*(p->loadSide-p->oblique);
  p->tilt+=(sway*(1-drive)+gaitShift-p->tilt)*.47f;
  // Let the pelvis follow the lead thigh. Shift toward the planted
  // side during the free leg's swing, then load the new support.
  V bias=zero;float turn=0;
  if(!dodge&&!jumping&&!fall){
   float spread=dot(sub(p->foot[1],p->foot[0]),fw);
   turn=clamp((spread-2*offset)*.35f-.37f*p->turn,-.215f,.215f);
   if(p->step>=0){
    bias=sub(p->foot[1-p->step],pos);bias.y=0;
    bias=mul(bias,.127f*lift);
   }
   if(wheel)bias=along(bias,rt,.04f*p->loadSide);
   float drive=film&&id?-.034f:.052f;
   bias=along(bias,fw,.074f*lunge+followThrough*drive-.023f*p->load*(1-followThrough)-.042f*windBack);
   bias=along(bias,rt,-p->turn*.036f);
  }
  turn=turn*(1-drive)+drive*p->pendulum;
  turn+=action.waist;
  p->pelvis+=(turn-p->pelvis)*.53f;
  if(onFoot){
   int stance=ankle[1].y<ankle[0].y;
   V balance=sub(ankle[stance],pos);balance.y=0;
   bias=mul(capped(balance,.28f),.145f*fabsf(supported));
  }
  p->transfer=between(p->transfer,mul(bias,onFoot?1:1-.82f*drive),.39f);
 }
 compress=.027f*runWeight+.026f*p->load+.054f*p->landing*(1-p->landing)*4;
 if(dodge||jumping||fall)compress=0;
 V shift=along(mul(rt,p->tilt+.014f*p->loadSide),fw,.014f*p->load-.019f*settle);
 if(!dodge&&!jumping&&!fall){
  V drift=sub(p->velocity,p->follow);
  shift=along(shift,drift,min(.46f,.029f/(.001f+len(drift))));
  compress+=.028f*p->brace+.022f*pivot+.038f*p->brake+.024f*windBack;
 }
 // Shoulder and hips counterbalance over the lead knee. Relax
 // slightly on the exhale without disturbing either planted ankle.
 float settleGuard=depth*(.049f+.014f*heavy-.030f*caster);
 float focus=sinf(frame*.044f+id*1.84f);
 shift=along(shift,fw,depth*(.063f-.093f*heavy-.047f*caster+.010f*focus));
 shift=along(shift,rt,depth*(.033f-.061f*heavy));
 compress+=settleGuard+action.sink;
 float rock=.5f+.5f*sinf(.031f*frame+2.61f*line);
 float loadFront=((float[]){.021f,-.032f,-.048f,.023f,-.063f,.029f,.042f,-.011f})[line];
 shift=along(shift,fw,readyMix*(loadFront+.018f*(rock-.5f)));
 compress+=readyMix*(((float[]){-.026f,-.017f,-.039f,.023f,-.034f,.023f,.028f,-.054f})[line]+.009f*rock);
 shift=along(shift,rt,action.weight);
 if(poised>0){
  // Let the knees accept the step before the hilt reaches long point.
  shift=along(shift,fw,poised*(.075f*watch.probe-.128f*watch.draw-.058f*watch.high+.053f*watch.beat));
  shift=along(shift,rt,poised*.022f*p->loadSide);
 }
 float crest=crestLoad(id);
 shift=along(along(add(shift,p->transfer),rt,-.063f*crest),fw,-.04f*crest);
 shift.y=.014f*lift*(1-drive)+gaitRise-compress-.014f*followThrough;
 if(film&&!id&&cut==5){
  // Load the leading leg while the rear heel comes around.
  // Finish through both knees, letting the ribs follow the pelvis.
  float post=pulse(age,85,98,111),brake=pulse(age,105,114,132);
  shift=along(shift,rt,-.052f*post+.029f*brake);
  shift=along(shift,fw,.051f*post-.029f*brake+.021f*ease(age,121,145));
  shift.y-=.011f*brake;
 }
 if(!id&&state==FREE){
  // Gather out of guard and shift onto the front leg to speak. The
  // ankle lock absorbs the stance change with a small closing step.
  float speak=pulse(age,89,143,235);
  float listen=pulse(age,231,304,387);
  shift=along(shift,rt,.036f*speak-.024f*listen);
  shift=along(shift,fw,.029f*speak-.014f*listen);
  shift.y+=.037f*ease(age,5,67)-.012f*speak;
 }
 // Lower a stretched stance to keep the support knee flexed through
 // braking. The small motion is shared with the rib cage, not the hilt.
 if(!dodge&&!jumping&&!fall){
  loop(j,2){
   V socket=along(add(*hip,shift),rt,j?.092f:-.092f);
   float over=len(sub(socket,ankle[j]))-.883f;
   if(over>0)shift.y-=min(.025f,over);
  }
 }
 // Replace the input-loop bob with the actual support rhythm. Keep
 // the chest quieter than the pelvis and bank into a change of line.
 // Counterbalance is driven by the loaded leg, even in a sidestep.
 supportRoll[id]=.62f*p->loadSide+.38f*p->oblique;
 supportRise[id]=.014f*fabsf(p->loadSide)-.01f*fabsf(p->loadSide-p->oblique);
 float desiredBank=clamp(-p->turn*speed*2.25f,-.052f,.052f);
 if(advance)p->bank+=(desiredBank-p->bank)*.33f;
 V torso=along(mul(rt,p->bank+action.bank),fw,action.reach);
 if(!fall&&!dodge&&!jumping){
  torso=along(torso,p->follow,.32f+.254f*drive);
  torso=along(torso,rt,-.5f*gaitShift-.021f*p->oblique);
  torso=along(torso,fw,.023f*followThrough-.012f*windBack+trunkTrack[5]);
  torso=along(torso,rt,trunkTrack[4]);
  if(!id&&state==FREE)torso=along(torso,fw,.041f*pulse(age,113,161,251)+.022f*pulse(age,271,336,390));
 }
 if(advance)p->drop+=(shift.y-p->drop)*(dodge||jumping?.85f:.64f);
 shift.y=p->drop;
 *hip=add(*hip,shift);*neck=add(along(*neck,shift,.79f),torso);
 // Let the rib cage settle a fraction later than the hips. Work in the
 // translating root frame so that a quick dash keeps the grip reachable.
 float quiet=1.f-max(runWeight,p->load);
 float breath=state==FREE?.36f*sinf(age*.030f):quiet*sinf((film?age:frame)*.039f+id*2.17f);
 *neck=rise(along(*neck,fw,.007f*breath),.009f*breath);
 *hip=along(*hip,rt,.010f*quiet*sinf((film?age:frame)*.021f+id*2.f));
 if(film){
  // Follow through past the front knee, then catch the weight in the
  // lower back. The losing fighter folds as the rear knee lands.
  float slump=id?fall:0;
  float settle=id?pulse(beat,4,14,30):pulse(beat,1,14,37);
  *neck=along(along(*neck,fw,.036f*slump+.028f*settle),rt,((cut&1)?-1:1)*(.056f*slump+.024f*settle));
  *neck=rise(*neck,-.039f*slump-.025f*settle);
 }
 // Flex the spine in an arc when the upper body reaches across the
 // planted knee. A constant vertical offset would lengthen the trunk.
 if(film&&id&&cut<7&&beat>0){
  YieldPose q=yieldAt(beat);
  V target=add(*hip,yieldSpine(q,fw,rt));
  *neck=between(*neck,target,ease(beat,0,cut==0?7:answers[cut].catchAt));
 }
 // At the landing the pelvis stops first. Carry the rib cage past it,
 // preserving spine length as the weight rolls onto the outside thigh.
 if(film&&id&&cut==2&&beat>34){
  float fold=ease(beat,34,60)+.12f*pulse(beat,46,56,70);
  V axis=sub(*neck,*hip);
  V tired=add(mul(fw,.294f),add(mul(rt,.234f),mul(up,.474f)));
  *neck=along(*hip,unit(between(axis,tired,fold)),sqrtf(dot(axis,axis)));
 }
 // Keep the spine over the hips in the Rain Court fighting stance.
 // Preserve the first recoil, but yield over the bent leg instead of
 // leaving the shoulders suspended behind a kneeling fighter.
 if(state==PLAY&&ch==2&&id){
  float back=-dot(sub(*neck,*hip),fw);
  float catch=ease(back,.025f,.186f);
  float tuck=pulse(fall,.06f,.49f,1.f);
  *neck=along(*neck,fw,.62f*catch*max(0,back-.045f)+.099f*tuck);
  neck->y-=.026f*tuck;
 }
 // In Rain Court the escort's rear knee reaches stone before the hips
 // finish falling. Let his chest give over that low thigh, away from
 // the planted forward knee, then settle without standing back up.
 if(state==PLAY&&ch==2&&id==2&&fall>.18f){
  float fold=ease(fall,.18f,.91f);
  float give=pulse(fall,.46f,.84f,1.f);
  V spine=sub(*neck,*hip);
  V spent=add(mul(fw,.427f),add(mul(rt,-.208f),mul(up,.246f-.063f*give)));
  *neck=along(*hip,unit(between(spine,spent,fold)),len(spine));
 }
 V trunk=sub(*neck,*hip);
 if(!fall&&len(trunk)>.625f)*neck=add(*hip,capped(trunk,.625f));
 V chest=sub(*neck,pos),hips=sub(*hip,pos);
 if(reset||p->ribs.y<.05f){p->ribs=chest;p->waist=hips;}
 else if(advance){
  float softness=film?.39f:.455f;
  if(dodge||jumping)softness=.81f;
  p->waist=between(p->waist,hips,softness+.115f);
  p->ribs=between(p->ribs,chest,softness);
 }
 // Absorb abrupt starts and stops first in the hips and then higher
 // in the spine. A sustained run has no residual offset.
 if(advance){
  V counter=(!film&&!jumping&&!dodge&&!fall)?capped(sub(p->follow,dx),.071f):zero;
  p->counter=between(p->counter,counter,.64f);
 }
 *hip=along(add(pos,p->waist),p->counter,.56f);
 *neck=along(add(pos,p->ribs),p->counter,.72f);
 if(wheel){
  float lift=ease(uTurn,0,.209f)*(1-ease(uTurn,.225f,.456f));
  hip->y+=.104f*lift;
  neck->y+=.064f*lift;
 }
 // Catch the lunge on a planted lead heel. Transfer the pelvis
 // through the line of the feet instead of folding the loaded thigh
 // above the hip. Leave the sword timing untouched.
 float takeWeight=cutting?ease(strikePhase,.43f,.62f)*(1-ease(strikePhase,.71f,.98f)):0.f;
 float gatherWeight=0;
 if(lockable&&state==PLAY&&id&&a->wind){
  float t=1.f-a->wind/(float)steelWind(a);
  gatherWeight=pulse(t,.50f,.81f,1.f);
 }
 V loadShift=zero;
 if(takeWeight>0||gatherWeight>0){
  V axis=sub(ankle[1],ankle[0]);axis.y=0;
  float span=len(axis);
  if(span>.32f){
   axis=mul(axis,1.f/span);
   float load=dot(sub(*hip,ankle[0]),axis);
   float land=1-ease(ankle[1].y,.11f,.18f);
   float w=(takeWeight+.79f*gatherWeight)*ease(span,.32f,.58f)*land;
   float through=clamp(.69f*span-load,0,.088f);
   float soft=max(0.f,.705f+pos.y-hip->y);
   float lift=.132f*soft/(soft+.043f);
   loadShift=rise(mul(axis,through*w),lift*w);
  }
 }
 // Carry the load through interruptions. Hit-stop retains the
 // previous stance instead of immediately releasing the front knee.
 if(!lockable||p->mode!=PLAY)p->catchShift=zero;
 else if(advance)p->catchShift=between(p->catchShift,loadShift,.53f);
 *hip=add(*hip,p->catchShift);
 *neck=rise(*neck,.48f*p->catchShift.y);
 // Keep the rear shin from collapsing onto the instep when the
 // trailing knee is low. Share the extension with the lower spine.
 float still=lockable&&state==PLAY&&!wheel?(1-drive)*(1-pivot)*(1-ease(fabsf(p->turn),.01f,.16f)):0;
 if(reset||state!=PLAY||!lockable)p->stanceLoad=still;
 else if(advance)p->stanceLoad+=(still-p->stanceLoad)*(still>p->stanceLoad?.39f:.69f);
 float seated=p->stanceLoad*(id?.66f:1.f);
 float seat=seated*(1-ease(hip->y-pos.y,.64f,.88f))*ease(hip->y-pos.y,.37f,.56f);
 hip->y+=.078f*seat;
 neck->y+=.027f*seat;
 // The hips load the trailing leg while the weapon is gathering.
 // On commitment the load rolls across the stance and sinks as the
 // front knee receives it. A checked fighter takes the same pressure
 // backwards. Carry the momentum into recovery, even on interruption.
 // Foot targets and authored sword curves remain independent.
 if(reset||p->mode!=PLAY)p->driveSeat=p->seatSpeed=zero;
 else if(advance){
  V target=zero;
  if(lockable&&!wheel&&state==PLAY){
   V rail=sub(ankle[1],ankle[0]);rail.y=0;
   float width=len(rail);
   if(width>.26f){
    rail=mul(rail,1.f/width);
    float coil=cutting?windBack:0;
    if(id&&a->wind){
     float t=1.f-a->wind/(float)steelWind(a);
     coil=pulse(t,.04f,.47f,.87f);
    }
    float receive=cutting?pulse(strikePhase,.24f,.52f,.86f):0;
    float shock=p->brace*ease(dot(rail,fw),.10f,.65f);
    float travel=.062f*receive-.067f*coil-.066f*shock;
    float margin=dot(sub(*hip,ankle[0]),rail);
    float room=travel<0?margin:width-margin;
    float contact=1-ease(ankle[travel>0].y,.112f,.19f);
    float squat=ease(hip->y-pos.y,.52f,.77f)*(.030f*coil+.038f*receive+.043f*shock);
    target=mul(rise(mul(rail,travel*ease(room,.065f,.19f)),-squat),
               contact*ease(width,.26f,.48f)*(1-.68f*drive));
   }
  }
  V rate=along(mul(p->seatSpeed,.39f),sub(target,p->driveSeat),.177f);
  p->seatSpeed=capped(rate,.018f);
  p->driveSeat=capped(add(p->driveSeat,p->seatSpeed),.074f);
 }
 // Preserve clearance during chambering. Deliver the pressure into the catch.
 if(lockable){
  float chamber=cutting?ease(a->atk,10.f,15.f):0.f;
  *hip=along(*hip,p->driveSeat,.94f*(1.f-.92f*chamber));
 }
 // After the spine settles, give the pelvis a final reach constraint.
 // Move both sockets together so a long stride cannot pull one leg
 // away from the belt. Share the correction with the lower spine.
 if(lockable){
  V axis=dir(heading+PI*.5f-p->pelvis);
  V correction=zero;
  loop(j,2){
   float side=j?1:-1;
   V socket=rise(along(add(*hip,correction),axis,side*.092f),.014f*side*p->oblique);
   V line=sub(ankle[j],socket);
   float d=len(line),extension=d-.893f;
   if(extension>0)correction=along(correction,line,extension*ease(d,.893f,.926f)/d);
  }
  correction=capped(correction,.066f);
  *hip=add(*hip,correction);
  *neck=along(*neck,correction,.52f);
 }
 int livePad=p->mode==PLAY&&!fall;
 // Keep the supporting socket at its last height when a hit stop
 // overlaps takeoff. Soften the extension into the first airborne steps.
 if(livePad&&!id&&!reset&&jumping&&leap>=34&&ticks<=1){
  float y=advance?p->takeoffHip+(.62f+.38f*ease(39-leap,0,5))*(hip->y-p->takeoffHip):p->takeoffHip;
  hip->y=y;
 }
 p->takeoffHip=hip->y;
 // On defeat the step planner may already be aiming at a landing half
 // a stride away. Catch the actual visible ankle on hit stop. Complete
 // the interrupted step, then move the other foot as the knee goes down.
 // Never interpolate both loaded soles along the floor to a preset pose.
 int collapse=id&&state==PLAY&&fall>0&&!reset;
 if(collapse&&!p->folding){
  p->folding=1;
  p->firstFree=p->carried[1].y>p->carried[0].y+.006f;
  loop(j,2){
   p->settled[j]=zero;p->caught[j]=p->carried[j];
   p->initialYaw[j]=p->toeYaw[j];
  }
 }
 if(!collapse)p->folding=0;
 V after[2];
 loop(j,2){
  float sign=j?1.f:-1.f;
  V foot=ankle[j];
  if(j&&crest>0)foot=along(rise(foot,.235f*crest),fw,.075f*crest);
  foot.y=max(.095f,foot.y);
  // Unwind the rear boot in the air so the whole sole can take weight.
  float turnout=(film&&!id&&cut==5&&j)?.20f*ease(age,96,106):0;
  float headingFoot=heading+clamp(wrap(p->heading[j]-heading),-.41f,.41f+turnout);
  headingFoot+=depth*(j?-.087f:-.415f+.22f*heavy);
  // Open the back instep to let the knee flex over the lowered heel.
  if(film&&cut<7&&!j)
   headingFoot-=.36f*(1-ease(age,firstBind()+2,firstBind()+15));
  // Align the back boot with the stance, accounting for the splay
  // already built into the last. Start the pivot on
  // the unloaded step, then open the knee over that foot. The foot
  // planner below keeps the loaded ball fixed during the transfer.
  if(!j&&livePad&&!dodge&&!jumping){
   float plant=seated;
   float target=heading+(id?-.14f:.136f)-.095f*heavy;
   headingFoot+=wrap(target-headingFoot)*plant;
  }
  if(collapse){
   float beat=max(0,46-a->fall);
   int first=j==p->firstFree;
   float t=first?ease(beat,0,11):ease(beat,10,24);
   V start=p->caught[j];
   // A foot that was also off the floor touches down first.
   if(!first)start.y+=(.095f-start.y)*ease(beat,0,6);
   V rest=along(along(rise(pos,.095f),rt,j?.16f:-.152f),fw,j?.31f:-.27f);
   if(t<1||p->settled[j].y==0)p->settled[j]=rest;
   V dest=p->settled[j];
   float lift=ease(len(sub(dest,start)),.018f,.24f)*(first?.073f:.057f);
   foot=rise(between(start,dest,t),4.f*t*(1.f-t)*lift);
   headingFoot=p->initialYaw[j]+t*wrap(heading+(j?-.06f:-.33f)-p->initialYaw[j]);
  }
  // A planted sole resists the pelvis yaw until it has to pivot.
  // Roll the ankle freely through the arc of the swing.
  if(reset||(!lockable&&(!livePad||advance)))p->toeYaw[j]=headingFoot;
  else if(advance){
   float delta=wrap(headingFoot-p->toeYaw[j]);
   float release=max(ease(foot.y,.096f,.146f),ease(fabsf(delta),.17f,.51f));
   // In a spinning cut, ease the pivot at each weight transfer.
   // Carry a fast landing through the turn only if the incoming
   // ankle already travels along that arc around the loaded ball.
   float turnLimit=.35f;
   if(wheel&&foot.y<=.102f){
    int edge=p->step<0||p->elapsed+1>=p->span;
    if(p->elapsed<=2){
     V tangent=cross(up,dir(p->toeYaw[j]+sign*atanf(.14f)));
     edge|=dot(tangent,p->carrySpeed[j])*(delta>0?1:-1)<.05f;
    }
    if(edge)turnLimit=.073f;
   }
   p->toeYaw[j]+=clamp(delta*release*.65f,-turnLimit,turnLimit);
  }
  headingFoot=p->toeYaw[j];
  // The shin unwinds between the planted boot and turning thigh.
  // Leave the knee pointing into the next step ahead of the heel.
  float aim=lockable?headingFoot+.40f*wrap(heading-headingFoot):headingFoot;
  if(reset||(!lockable&&(!livePad||advance)))p->kneeYaw[j]=aim;
  else if(advance)p->kneeYaw[j]+=wrap(aim-p->kneeYaw[j])*.57f;
  V toe=dir(headingFoot),across=cross(toe,up);
  // The toes hold their mark while the turning hip releases the heel.
  // Transfer the pivot correction smoothly into the free-foot arc.
  if(film&&!id&&cut==5){
   V facing=dir(p->heading[j]+sign*atanf(.14f)),now=dir(headingFoot+sign*atanf(.14f));
   foot=along(foot,sub(facing,now),.139f*(1-ease(foot.y,.095f,.177f)));
  }
  // A live change of facing must not drag a planted toe through an
  // arc around the heel. Remember the world-space ball of the foot.
  // Move the ankle about it BEFORE the leg IK. The gait planner still
  // measures its nominal support so this correction cannot feed back.
  if((!film&&!livePad)||reset){
   p->plantedPad[j]=0;p->pivotTrail[j]=zero;p->pivotLift[j]=0;
  }
  if((film||livePad)&&(advance||reset)){
   V forward=unit(along(toe,across,.14f*sign));
   V pad=along(foot,forward,.139f);
   // A leap can interrupt a swing. Carry the airborne foot into the
   // tuck instead of forcing an extra landing on the takeoff frame.
   if(jumping&&leap>=38&&!p->plantedPad[j]&&!reset)
    foot.y=max(foot.y,p->carried[j].y);
   // The opening retreat of Harith lifts the trailing ankle only 5 mm.
   // Let that pivot leave the plant as soon as the heel lifts.
   int grounded=foot.y<=(film&&cut==0&&id?.099f:.102f);
   if(grounded){
    if(!p->plantedPad[j])p->pivotPad[j]=pad;
    V correction=sub(p->pivotPad[j],pad);correction.y=0;
    float motion=len(sub(correction,p->pivotTrail[j]));
    float release=ease(motion,.001f,.038f);
    // In a slow pivot the sole must release before the ankle can
    // travel around its ball. Ease the heel back once rotation stops.
    if(film&&!(id&&cut==6))release=max(release,.46f*ease(motion,.0002f,.0013f));
    p->pivotLift[j]=max(.68f*p->pivotLift[j],.25f*release);
    p->pivotTrail[j]=correction;
    // A long spin needs a fresh support before the opposite leg
    // crosses the turned heel. The planner handles the remaining swing.
    if(lockable&&dot(correction,correction)>.122f*.122f&&!p->gather[j]&&p->support[j].y<=.096f){
     p->gather[j]=5;p->from[j]=p->support[j];
    }
   }else{
    // Carry the displacement into the first free frame. Release the
    // rest of the arc as the ankle rises instead of snapping it back.
    p->pivotTrail[j]=mul(p->pivotTrail[j],.78f*(1-ease(foot.y,.11f,.203f)));
    p->pivotLift[j]*=.48f;
   }
   p->plantedPad[j]=grounded;
  }
  after[j]=add(foot,p->pivotTrail[j]);
  // Ease out the final millimetres of residual lift inside the pivot lock.
  if(livePad&&lockable)
   after[j].y=.095f+(foot.y-.095f)*ease(foot.y,.098f,.102f);
  if(!livePad||reset||ticks>1||id){
   p->carried[j]=after[j];p->carrySpeed[j]=zero;
  }else if(advance){
   V start=p->carried[j];
   if(foot.y>.102f&&(dodge||jumping||!spin)){
    // Preserve momentum during the free arc. The pad stays untouched
    // in stance, and the authored touchdown height wins on descent.
    V delta=sub(after[j],start);
    V change=along(delta,p->carrySpeed[j],-.18f);
    float amount=(dodge||jumping?.52f:.14f)*ease(len(change),.025f,.111f);
    V lag=mul(change,amount);
    if(!jumping||leap<=9)lag.y=0.f;
    after[j]=sub(after[j],capped(lag,.126f));
   }
   p->carrySpeed[j]=sub(after[j],start);p->carried[j]=after[j];
  }else after[j]=p->carried[j];
 }
 if(livePad){
  // A turn can sweep the raised heel into a returning ankle. Carry
  // the free leg around the obstacle, leaving the pivot on the floor.
  V gap=sub(after[1],after[0]);
  float d=len(gap);
  if(d<.214f&&(!onFoot||max(after[0].y,after[1].y)>.102f)){
   int swing=after[1].y>after[0].y;
   float sign=swing?1:-1;
   V lateral=sub(ankle[1],ankle[0]);lateral.y=0;
   V axis=onFoot?unit(gap):unit(lateral);
   float w=dot(gap,axis);
   float away=sqrtf(max(0.f,.205f*.205f-dot(gap,gap)+w*w))-w;
   after[swing]=along(after[swing],axis,sign*max(0.f,away));
  }
 }
 loop(j,2){
  float sign=j?1.f:-1.f;
  V root=along(*hip,dir(heading+PI*.5f-p->pelvis),sign*.092f),foot=after[j];
  root=rise(root,.014f*sign*p->oblique);
  V toe=dir(p->toeYaw[j]),across=cross(toe,up);
  // As weight goes forward, extend through the ball of the rear foot.
  // Follow through the entire transfer, including the first airborne
  // frames, to avoid dropping the heel abruptly when support changes.
  float extension=ease(dot(sub(pos,foot),fw),.09f,.36f);
  float heel=0;
  if(!j&&!fall&&!jumping&&!dodge)
   heel=(.24f*lunge+.14f*followThrough*extension)*(1-drive);
  if(!film&&!fall&&!jumping&&!dodge)
   heel+=.12f*drive*extension*ease(dot(p->velocity,fw),.018f,.065f);
  if(state==PLAY&&!dodge&&!jumping&&!fall){
   if(!j)heel+=.29f*poised*(watch.probe+.8f*watch.beat)+.27f*commit*followThrough*extension;
   else heel+=.13f*poised*watch.draw;
   heel+=.16f*drive*extension*ease(dot(p->velocity,fw),.018f,.065f);
  }
  // Lift the trailing heel as the hips advance over the toes.
  if(!j)heel=max(heel,max(extension,.48f)*(.58f*takeWeight+.44f*gatherWeight));
  // Ease down onto the heel as the hip returns between the ankles.
  // Leave the forefoot flex available for running and the turning step.
  if(!j&&livePad&&!jumping&&!dodge){
   float fore=ease(dot(sub(*hip,foot),fw),.19f,.54f);
   float lift=.024f+.205f*fore;
   heel-=seated*max(0.f,heel-lift);
  }
  // Take a backward step onto the ball, then let the planted heel
  // settle as body weight arrives. pushOff keeps that contact fixed.
  if(livePad&&id&&j&&p->step==j&&!a->atk&&!a->wind&&p->span>5){
   float back=ease(dot(sub(p->start,p->goal),fw),.09f,.28f);
   heel=max(heel,.218f*back*ease(p->elapsed/(float)p->span,.56f,.95f));
  }
  if(livePad||film)heel=max(heel,p->pivotLift[j]);
  if(wheel&&j!=p->step)heel=max(heel,.34f*ease(fabsf(p->turn),.072f,.225f));
  heel*=1-ease(foot.y,.097f,.161f);
  // Estimate the tibial inclination before IK, then turn the whole
  // boot around the loaded ball. Follow the shin through toe-off,
  // letting the foot clear under the hip before dorsiflexing to land.
  if(film&&cut<7){
   V line=sub(root,foot);
   float len2=dot(line,line);
   float kneeArc=acosf(clamp(sqrtf(len2)/.902f,0,1));
   float tibia=atan2f(-dot(line,toe),max(.061f,line.y))-kneeArc;
   float transfer=ease(-tibia,.36f,.95f);
   float flex=clamp(-tibia-.38f,0,.92f)*transfer;
   float lift=foot.y-.095f;
   float inFlight=ease(lift,.006f,.147f);
   float beyond=ease(dot(line,toe),-.12f,.17f);
   float onBall=flex*beyond*(1.f-.54f*inFlight);
   heel=max(heel,onBall);
  }
  if(film&&!id&&cut==5){
   float pivot=ease(fabsf(wrap(p->heading[j]-p->toeYaw[j])),.00f,.102f);
   heel=max(heel,.16f*pivot*(1-ease(foot.y,.096f,.16f)));
  }
  if(j&&retract>0){
   float angle=.40f*ease(phaseBack,.58f,.94f)*(1-ease(p->elapsed/(float)p->span,.79f,1));
   heel+=retract*(angle-heel);
  }
  if(film&&cut<7){
   // Let the rear heel settle as the lead leg takes the pressure.
   float press=1-ease(age,firstBind()+3,firstBind()+13);
   float amount=(j?.054f:.138f)+.20f*(1-ease(age,firstBind()-10,firstBind()-3));
   if(!id&&cut==1)amount=j?.035f:.09f;
   heel-=press*max(0.f,heel-amount);
  }
  // Load the rear arch during the four-tick double support. Relax
  // the heel as the body passes over the ball, before changing feet.
  if(film&&!id&&!cut&&!j){
   float absorb=ease(beat,8,18)*(1.f-ease(beat,28,37));
   heel-=absorb*max(0.f,heel-(.56f-.23f*ease(beat,16,26)));
  }
  if(collapse&&!j)heel=.56f*ease(46-a->fall,19,34);
  if(advance)p->heel[j]+=(heel-p->heel[j])*.46f;
  // Let the soft sole absorb the last fraction of a degree at rest.
  float rock=p->heel[j]>.012f?p->heel[j]:0;
  if(rock>.0001f)foot=pushOff(foot,toe,across,sign,rock);
  // Keep a small residual flex near full extension. An abrupt straight
  // knee is particularly visible when a hit pushes the fighter back.
  V axis=unit(sub(foot,root));
  V pole=along(dir(p->kneeYaw[j]),across,sign*(.252f-.14f*drive+.09f*windBack));
  // Let the knee track its own toe rather than rotating a second
  // time away from the instep. Keep the guard on the bend circle.
  if(state==PLAY&&ch==2){
   float stance=(1-drive)*(1-fall);
   pole=along(pole,across,-sign*stance*(j?.195f:.226f));
  }
  if(!j&&seat>0)pole=along(pole,across,-.65f*seat);
  // Keep the passing knee on the line of the new step as the boot pivots.
  if(film&&!id&&cut==5&&!j)pole=along(pole,across,.39f*pulse(age,81,90,99));
  // In the low pass, open the right thigh before the heel crosses
  // beneath the hip. A straight-ahead bend would scrape the floor.
  if(film&&!id&&cut==1&&j)
   pole=along(pole,rt,1.35f*pulse(age,45,59,67)-.07f*pulse(age,70,74,79));
  // Turn the leading knee out as the retreating captain catches his weight.
  if(film&&id&&cut==4&&j)pole=along(pole,rt,.53f*pulse(age,71,79,88));
  V bendDir=unit(along(pole,axis,-dot(pole,axis)));
  V delta=sub(foot,root);
  float k2=.451f*.451f-.25f*dot(delta,delta);
  // Let the knee start folding before a fully extended retreat
  // comes back into reach. Retain the usual radius at either extreme.
  float softness=.000012f;
  if(film&&id&&((cut==4&&j)||(cut==6&&!j)))
   softness+=.0013f*pulse(k2,-.08f,0,.12f);
  float flex=sqrtf(.5f*(k2+.0025f+sqrtf((k2-.0025f)*(k2-.0025f)+softness)));
  V knee=along(between(root,foot,.5f),bendDir,flex);
  // The raised heel shortens the horizontal run of the rear shin.
  // Keep the kneecap forward as the pelvis settles onto the heel.
  if(fall&&j==0){
   V target=along(along(rise(pos,.101f),rt,-.14f),fw,.12f);
   if(collapse){
    // A shove can still move the pelvis after the ball touches down.
    // Measure the kneeling point from the planted ankle, and delay
    // contact until the hip is low enough to reach the paving.
    target=along(along(pos,fw,.288f),rt,-.16f);
    target.y=max(.119f,root.y-.355f);
    target=along(foot,unit(sub(target,foot)),.451f);
   }
   knee=between(knee,target,collapse?ease(fall,.31f,.91f):fall);
  }
  if(film&&id&&cut==6&&j==1)
   knee=between(knee,along(along(rise(pos,.119f),rt,.17f),fw,.116f),ease(beat,39,60));
  // The folded kneecap extends past its centre by .112 m. Preserve
  // clearance on a kneel and keep the two shin guards on separate sides.
  knee.y=max(.119f,knee.y);
  float lateral=sign*dot(sub(knee,*hip),rt);
  if((wheel||onFoot)&&lateral<.103f){
   // Steer the knee pole toward the outside along the bend circle.
   // A straight lateral push stretches the shin as the heel pivots.
   V pole=unit(along(mul(rt,sign),axis,-sign*dot(axis,rt)));
   float side=dot(bendDir,pole);
   float room=flex*fabsf(dot(pole,rt));
   float target=min(.88f,side+.70f*(.103f-lateral)/max(room,.001f));
   if(target>side){
    V tangent=unit(along(bendDir,pole,-side));
    V bent=along(mul(pole,target),tangent,sqrtf(1-target*target));
    knee=along(between(root,foot,.5f),bent,flex);
    lateral=sign*dot(sub(knee,*hip),rt);
   }
  }
  if(lateral<.103f)knee=along(knee,rt,sign*(.103f-lateral));
  // At a quick transfer, blend one pair of solves without accumulating
  // lag. Bound the correction to 13 mm and leave both endpoints fixed.
  if(film&&((!id&&(cut==1||(cut==3&&!j)))||(id&&cut==6&&!j))){
   if(reset||ticks>1)p->kneePoint[j]=knee;
   else if(advance){
    V lag=sub(p->kneePoint[j],knee);
    p->kneePoint[j]=knee;
    float weight=cut==1?ease(age,40,49)*(1-ease(age,87,96)):
                 cut==3?pulse(age,24,32,40):pulse(age,5,13,22);
    knee=along(knee,lag,.45f*weight/sqrtf(1+dot(lag,lag)*1250.f));
    float side=sign*dot(sub(knee,*hip),rt);
    if(side<.103f)knee=along(knee,rt,sign*(.103f-side));
   }else knee=knees[id][j];
  }else if(!livePad||reset||ticks>1||id){
   p->kneePoint[j]=knee;p->kneeRate[j]=zero;
  }else if(advance){
   // In play, damp the pole along the bend circle to retain the two-bone radius.
   V dif=sub(knee,p->kneePoint[j]);
   V acceleration=along(dif,p->kneeRate[j],-.31f);
   float weight=.44f*ease(len(acceleration),.018f,.09f);
   if(weight>0){
    V tangent=unit(cross(axis,bendDir));
    float turn=clamp(-weight*dot(tangent,acceleration),-.26f*flex,.26f*flex);
    V adjusted=unit(along(mul(bendDir,flex),tangent,turn));
    V next=along(between(root,foot,.5f),adjusted,flex);
    if(next.y>=.119f&&sign*dot(sub(next,*hip),rt)>=.103f)knee=next;
   }
   p->kneeRate[j]=sub(knee,p->kneePoint[j]);p->kneePoint[j]=knee;
  }else knee=p->kneePoint[j];
  sockets[id][j]=root;knees[id][j]=knee;
  // Lift the heel at toe-off, then dorsiflex just before contact.
  float tilt=0;
  if(j==p->step&&p->span){
   float t=p->elapsed/(float)p->span;
   tilt=(-.26f+.48f*ease(t,.12f,.83f))*sinf(PI*t);
   if(state==PLAY){
    float travel=dot(sub(p->goal,p->start),fw);
    float forward=ease(travel,-.19f,.14f);
    float flexion=ease(t,.25f,.78f);
    // Let the retreating ball cross under the shin with less toe flick.
    float retreat=id&&j&&!a->atk&&!a->wind?1-forward:0;
    if(retreat>0)flexion+=(ease(t,.18f,.88f)-flexion)*retreat;
    tilt=(-.52f+.90f*flexion)*sinf(PI*t)*(1.57f*forward-.57f)*(1-.36f*retreat);
   }
  }
  tilt+=(p->ankleTilt[j]-tilt)*(film?1.f:drive);
  if(cutting&&!j&&strikePhase<.68f){
   float release=ease(dot(sub(pos,foot),fw),.31f,.52f)*ease(foot.y,.095f,.174f);
   tilt+=release*(-.55f-tilt);
  }
  if(j)tilt-=.48f*crest;
  if(jumping)tilt=-.32f*ease(foot.y,.095f,.29f);
  if(dodge)tilt=p->ankleTilt[j];
  if(j&&retract>0)tilt+=retract*(.33f*pulse(phaseBack,0,.30f,.70f)-tilt);
  if(p->driving)tilt=driveRoll[j];
  if(collapse)tilt=0;
  if(advance)p->roll[j]+=(tilt-p->roll[j])*.73f;
  float room=max(0.f,foot.y-.094f);
  float pitch=clamp(p->roll[j],-room/.203f,room/.083f);
  // While the ball bears weight the heel provides the entire pitch.
  // Release residual swing flex only after the pad has cleared.
  if(livePad||film)pitch*=ease(after[j].y,.095f,.103f);
  // The shoe mesh normalizes the forward vector after toe-out.
  // Match its exact pitch so a planted ball remains fixed in world space.
  float plant=rock>.0001f?-1.00975f*tanf(rock):0;
  if(rock>.0001f)pitch=min(pitch,plant);
  if(livePad||(film&&cut<7)){
   // Keep the free toe from brushing the floor before the ankle
   // reaches its mark. Plant around the same ball as pushOff.
   pitch=plant+(pitch-plant)*ease(after[j].y,.100f,livePad?.111f:.123f);
  }
  legs(id,root,knee,foot,rise(toe,pitch),across,sign,metal,gold);
 }
 return trunkTrack[3]+windYaw;
}
