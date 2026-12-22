// Secondary body keys in the fighter's frame. Rotations are in radians,
// displacements in metres. The handle and contact path have separate clocks.
typedef struct {
 float waist,shoulder,weight,sink,bank,reach;
} BodyKey;
typedef struct {float time;BodyKey pose;} BodyMark;
static BodyKey mixBody(BodyKey a,BodyKey b,float t){
 return (BodyKey){a.waist+t*(b.waist-a.waist),a.shoulder+t*(b.shoulder-a.shoulder),
  a.weight+t*(b.weight-a.weight),a.sink+t*(b.sink-a.sink),
  a.bank+t*(b.bank-a.bank),a.reach+t*(b.reach-a.reach)};
}
// A monotone Hermite spline carries momentum through a series of marks.
// At reversals the velocity vanishes. No joint overshoots a keyed extreme.
static float bodySlope(float m,float n){
 return m*n>0?2.f*m*n/(m+n):0;
}
static BodyKey phrase(const BodyMark *keys,float t){
 if(t<=keys[0].time)return keys[0].pose;
 const BodyMark *k=keys;
 while(k[1].time<1.f&&k[1].time<t)k++;
 if(t>=1)return k[1].pose;
 float span=k[1].time-k[0].time,u=(t-k[0].time)/span;
 BodyKey out=mixBody(k[0].pose,k[1].pose,smooth(u));
 float before=k>keys?span/(k[0].time-k[-1].time):0;
 float after=k[1].time<1?span/(k[2].time-k[1].time):0;
 #define CONTINUE_JOINT(field) do{ \
  float d=k[1].pose.field-k[0].pose.field; \
  if(before)out.field+=u*(1-u)*(1-u)*bodySlope(d,before*(k[0].pose.field-k[-1].pose.field)); \
  if(after)out.field-=u*u*(1-u)*bodySlope(d,after*(k[2].pose.field-k[1].pose.field)); \
 }while(0)
 CONTINUE_JOINT(waist);CONTINUE_JOINT(shoulder);CONTINUE_JOINT(weight);
 CONTINUE_JOINT(sink);CONTINUE_JOINT(bank);CONTINUE_JOINT(reach);
 #undef CONTINUE_JOINT
 return out;
}
// The first bind varies per rival, then 41 and 63 during the longer exchanges.
// Push from the ankle first. The shoulder yields as the weapon catches.
static BodyKey catchSteel(float frameOfClash,float direction,int rival){
 float t=age-frameOfClash;
 float push=pulse(t,-12,-3,4),give=pulse(t,-3,3,11),reset=pulse(t,4,10,18);
 float d=direction*(rival?-1.f:1.f);
 return (BodyKey){d*(.145f*push-.114f*give),d*(.093f*give-.061f*reset),
  d*(.031f*push-.017f*give),.029f*give-.012f*reset,
  d*(.041f*give-.023f*reset),.031f*push-.041f*give+.018f*reset};
}
static BodyKey layerBody(BodyKey a,BodyKey b){
 return (BodyKey){a.waist+b.waist,a.shoulder+b.shoulder,a.weight+b.weight,
  a.sink+b.sink,a.bank+b.bank,a.reach+b.reach};
}
#include "humanmotion.h"
// Only retarget body joints. The hilt remains fully constrained through
// binds, and both wrists are still derived from its final position.
static BodyKey humanStrike(BodyKey key,int rising,float t,float contact,float weight){
 if(t<=0.f||t>=1.f)return key;
 float u=t<contact?16*t/contact:16+32*(t-contact)/(1-contact);
 int sample=min((int)u,47);
 const short *a=cmuCuts[rising][sample],*b=cmuCuts[rising][sample+1];
 float motion[6];
 loop(i,6)motion[i]=.0001f*(a[i]+(u-sample)*(b[i]-a[i]));
 // Preserve the authored load on the front knee and forward extension.
 // Dissolve the captured held pose smoothly at the edges of the clip.
 float blend=weight*ease(t,0,.149f)*(1-ease(t,.666f,1));
 BodyKey live={motion[0],motion[1],motion[2],key.sink+.78f*motion[3],
   motion[4]+.48f*key.bank,key.reach+.64f*motion[5]};
 return mixBody(key,live,blend);
}
// Shoulder yaw is already animated by the blade path. Retarget the
// residual thoracic turn and weight transfer with the same phase as the
// hilt, preserving the ground load at the moment of contact.
static BodyKey stageBody(BodyKey k,StageStroke s){
 if(!s.amount)return k;
 BodyKey target={
   .26f*k.waist+.82f*s.pelvis,
   .31f*k.shoulder+.76f*s.thorax+.20f*s.chest,
   .30f*k.weight+s.weight,
   .68f*k.sink+.79f*s.sink+.029f,
   .32f*k.bank+.95f*s.bank,
   .44f*k.reach+.84f*s.reach+.014f
 };
 return mixBody(k,target,s.amount);
}
static BodyKey desiredMovement(int id,float fall){
 // Load the bent rear knee before the hand lifts. The waist opens early,
 // then arrests while the shoulder continues through the diagonal.
 static const BodyMark draw[]={
  {0,{0}},{.135f,{-.16,.124,-.051,.018,.053,-.014}},
  {.31f,{.32,-.174,-.018,-.018,.041,.048}},
  {.49f,{.26,-.126,.052,.025,-.063,.026}},
  {.645f,{.08,-.046,.041,.045,-.081,.031}},
  {.83f,{-.10,.086,.009,.006,-.015,-.026}},{1,{0}}};
 static const BodyMark riseCut[]={
  {0,{0}},{.12f,{.22,-.13,-.029,.043,-.06,.022}},
  {.29f,{-.26,.192,.016,.027,-.024,.05}},
  {.48f,{-.19,.108,.044,-.061,.064,.009}},
  {.68f,{.05,-.039,.012,-.043,.086,-.05}},
  {.83f,{.14,-.097,-.012,.021,.021,-.012}},{1,{0}}};
 static const BodyMark wheel[]={
  {0,{0}},{.132f,{.17,-.15,-.062,.053,-.05,0}},
  {.30f,{-.34,.18,.039,.006,-.071,.028}},
  {.54f,{-.19,.135,-.026,-.051,.024,.006}},
  {.72f,{.23,-.092,.047,.043,.081,.029}},
  {.84f,{.11,-.117,.018,.039,.037,.011}},{1,{0}}};
 // Point-first extension. Sink under the guard and drive off the
 // rear calf. Arrest the hips before the point withdraws.
 static const BodyMark thrust[]={
  {0,{0}},{.13f,{-.24,.08,-.043,.035,.011,-.033}},
  {.30f,{.12,-.06,.013,.009,-.022,.036}},
  {.45f,{.39,-.16,.061,.064,-.059,.079}},
  {.57f,{.32,-.13,.053,.076,-.034,.042}},
  {.80f,{-.08,.11,-.026,.021,.012,-.042}},{1,{0}}};
 // Lower than the long thrust. The grip lifts last on the way out.
 static const BodyMark hammer[]={
  {0,{0}},{.18f,{-.12,.08,-.045,-.036,.056,-.045}},
  {.36f,{.12,-.06,.034,.002,.012,.016}},
  {.56f,{.25,-.09,.058,.088,-.033,.074}},
  {.74f,{.09,-.04,.033,.051,-.012,.036}},{1,{0}}};
 // The captain has already raised the sword when the attack clock starts.
 static const BodyMark press[]={
  {0,{-.19,.076,-.062,.022,.051,-.02}},
  {.156f,{.29,-.176,-.012,.012,.023,.032}},
  {.33f,{.34,-.114,.046,.036,-.038,.041}},
  {.56f,{.11,-.063,.038,.052,-.079,.043}},
  {.77f,{-.127,.071,-.003,.026,-.012,-.03}},{1,{0}}};
 Actor *a=mob+id;
 BodyKey key={0};
 if(state==FINALE){
  float t=age-cuts[cut].hit;
  float s=(cut==1||cut==3||cut==5)?-1:1;
  if(id){
   float flinch=pulse(t,0,5,19),buckling=pulse(t,6,19,39);
   float side=((float[]){.7,-1,-.8,1,.4,1,-1,.6})[cut];
   key=(BodyKey){.22f*side*buckling,.17f*side*flinch,-.052f*buckling,
    .034f*buckling,side*(.082f*flinch-.048f*buckling),-.076f*flinch+.069f*buckling};
  }else{
   const BodyMark *score[]={hammer,draw,riseCut,wheel,thrust,wheel,hammer,draw};
   // Match the moment of maximum transfer to the cut. The passing
   // attacks glide through. Bronze Thunder sends the weight straight in.
   float apex=((float[]){.48,.40,.42,.46,.43,.52,.49,.44})[cut];
   key=phrase(score[cut],apex+t/((cut==1||cut==5)?43.f:36.f));
   // Three cuts have a descending or returning sweep. Do not inherit
   // this motion in a thrust, a spin, or an overhead blow.
   if(cut==1||cut==2||cut==7)
    key=humanStrike(key,cut==2,apex+t/(cut==1?43.f:36.f),apex,.77f);
   if(cut==1||cut==5){
    float arc=pulse(t,-24,-5,19),catch=pulse(t,10,25,46);
    key.bank+=.053f*arc-.073f*catch;key.sink+=.04f*catch;
    key.weight+=.025f*arc-.031f*catch;
   }
   if(cut==6){
    float salutation=pulse(t,26,52,92);
    key.waist-=.18f*salutation;key.reach-=.03f*salutation;
   }
   key.waist*=s;key.shoulder*=s;key.bank*=s;
   float recoil=pulse(t,6,19,45);
   key.bank-=.043f*s*recoil;key.reach-=.04f*recoil;
  }
  // Lead with the pelvis and allow the thorax to follow. At the end
  // the victor exhales and drops the shoulder while the rival settles.
  if(cut<7){
   float turn=((float[]){.82f,-1,.91f,-1.06f,.63f,-.88f,.97f})[cut];
   float draw=pulse(t,-23,-12,-3),pulseIn=pulse(t,-11,-2,9);
   float lag=pulse(t,-5,4,18),release=pulse(t,13,28,60);
   float breath=ease(t,18,41)*sinf((t-23)*.109f);
   if(!id){
    const ReturnMark *m=returns+cut;
    float check=pulse(t,m->start-3,m->catchAt-5,m->recover-6);
    float open=pulse(t,m->start,m->catchAt,m->recover);
    key.bank+=m->bank*open;
    key.weight-=m->bank*.37f*check;
    key.waist+=m->turn*.52f*check;
    key.waist+=turn*(.136f*pulseIn-.109f*draw-.081f*lag);
    key.shoulder+=turn*(.146f*lag-.112f*draw-.049f*release);
    key.weight+=turn*(.017f*pulseIn-.019f*release);
    key.bank+=turn*(.040f*lag-.028f*release+.013f*breath);
    key.sink+=.028f*draw+.021f*lag-.009f*breath;
    key.reach+=.033f*pulseIn-.017f*release+.007f*breath;
   }else{
    float check=pulse(t,-15,-6,1),reel=pulse(t,1,6,16);
    key.shoulder+=turn*(.113f*check-.147f*reel+.037f*breath);
    key.reach+=.025f*check-.044f*reel;
    key.sink+=.021f*check+.007f*breath;
   }
  }
  if(!id)key=stageBody(key,stageDuel(cut,t));
  // Counter-rotate the pelvis under the working shoulder and lean
  // over the loaded foot. The grip and pelvis share the duet clock.
  Cue action=exchangeAt(!!id,age);
  key.waist+=action.turn*.33f;
  key.shoulder+=action.turn*.42f;
  key.weight+=action.across*(id?-.35f:.35f);
  key.bank+=action.bank;
  key.reach+=action.extend*.31f;
  if(cut!=7)key=layerBody(key,catchSteel(firstBind(),s,id));
  if(cut==3||cut==6)key=layerBody(key,catchSteel(41,-s,id));
  if(cut==6)key=layerBody(key,catchSteel(63,s,id));
  V guardBody;
  float blend=partnerGuard(!!id,age,&guardBody);
  if(blend>0){
   // The foot planner stores the pelvis angle opposite shoulder yaw.
   key.waist+=blend*(-.34f*guardBody.x-.51f*key.waist);
   key.weight+=blend*(.74f*guardBody.y-.54f*key.weight);
   key.bank+=blend*(.78f*guardBody.z-.55f*key.bank);
  }
  StageStroke drive=partnerStroke(!!id,age);
  drive.pelvis=-drive.pelvis;
  return stageBody(key,drive);
 }
 if(state!=PLAY&&state!=LESSON&&state!=STUDY&&state!=TITLE)return key;
 if(!id&&a->atk){
  key=phrase(lunging()?thrust:combo==0?draw:combo==1?riseCut:wheel,1-a->atk/(float)duration(combo));
  if(combo<2&&!lunging())
   key=humanStrike(key,combo==1,1-a->atk/(float)duration(combo),combo==1?.356f:.391f,.86f);
  key=stageBody(key,stagePlay(id,1-a->atk/(float)duration(combo)));
 }else if(id&&(a->wind||a->atk)){
  key=phrase(press,a->wind?0:1-a->atk/22.f);
  if(a->wind)key=mixBody((BodyKey){0},key,ease(steelWind(a)-a->wind,0,17));
  int reverse=id==1&&ch==5?echoCut==1:a->type==1;
  float side=reverse?-1:1;
  if(id==1){
   // Harith strikes down, Zahra slips, Bashir drives straight through.
   side*=((float[]){.45,1.17,.84,1.05,.31,1,1.14})[ch];
   float t=a->wind?0:1-a->atk/22.f;
   float send=pulse(t,0,.29f,.66f),catch=pulse(t,.36f,.63f,1);
   // Counterweight to each captain's weapon, measured from release.
   float drift=((float[]){.009,-.046,.022,.048,0,-.043,-.019})[ch];
   key.weight+=drift*(send-.7f*catch);
   key.bank+=drift*(.55f*send-catch);
   if(ch==4){key.reach*=1.42f;key.sink+=.033f*catch;}
   if(ch==0||ch==6)key.sink+=.021f*(catch-send);
   if(ch==0||ch==6)key.sink*=1.27f;
  }
  if(a->atk&&!a->wind&&a->type!=1&&(id!=1||ch==1||ch==5||ch==6))
   key=humanStrike(key,0,1-a->atk/22.f,.28f,.64f);
  key.waist*=side;key.shoulder*=side;key.bank*=side;
  key=stageBody(key,stagePlay(id,a->wind?0:1-a->atk/22.f));
 }else if(!id&&dash&&state==PLAY){
  float t=16-dash,side=dot(roll,dir(a->ang+PI*.5f));
  float send=pulse(t,0,5,12),catch=pulse(t,8,12,16);
  key.waist=side*(.31f*send-.14f*catch);
  key.shoulder=side*(.14f*send-.13f*catch);
  key.weight=side*(-.042f*send+.047f*catch);
  key.bank=side*(.163f*send-.096f*catch);
  key.reach=.043f*dot(roll,dir(a->ang))*(send-catch);
 }else if(!id&&guard){
  float t=(assist?20:17)-guard;
  float catch=pulse(t,0,4,10),recover=pulse(t,5,10,17);
  key=(BodyKey){.25f*catch,-.15f*catch,.04f*(recover-catch),.035f*catch,
   -.068f*catch+.039f*recover,-.048f*catch+.057f*recover};
 }else if(!id&&(leap||landTime)){
  float rise=ease(39-leap,0,13)*ease(leap,0,14);
  float catch=.34f*pulse(39-leap,31,36,39)+pulse(12-landTime,-1,3,12);
  key=(BodyKey){-.19f*rise,.084f*rise,.022f*rise,.031f*catch,
   -.026f*rise,-.025f*rise+.041f*catch};
 }else if(!fall){
  float quiet=1-ease(a->speed,.12f,.73f);
  float breath=sinf(frame*.036f+id*1.85f);
  float side=id&&a->type==1?-1:1;
  key=(BodyKey){.21f*side,.112f*side+.032f*breath,.017f*breath,
   .014f+.01f*breath,-.041f*side+.018f*breath,.025f*side};
  key=mixBody((BodyKey){0},key,quiet);
  if(state==PLAY||state==LESSON){
   StageStroke c=stageCarry(id);
   key=layerBody(key,(BodyKey){c.pelvis*.80f,c.thorax*.48f,c.weight*.53f,
      c.sink*.47f,c.bank*.70f,c.reach*.54f});
  }
 }
 if(state==PLAY&&!fall&&!a->hurt&&!a->stagger){
  if(!a->atk&&!a->wind&&(id?!(id==1&&curse):!dash&&!leap&&!guard&&!landTime&&!riftFlash&&!mirrorFlash)){
   Watch w=watchLine(id);
   float press=w.probe+.75f*w.beat,back=w.draw,high=w.high;
   float turn=id&&a->type==1?-1:1;
   BodyKey guardShift={
    .23f*press-.244f*back+.055f*high,
    turn*(.10f-.20f*press+.092f*back-.27f*high),
    .044f*press-.084f*back-.033f*high,
    .018f+.019f*press-.028f*back-.032f*high,
    -.027f*press+.076f*back-.033f*high,
    .045f*press-.065f*back-.014f*high
   };
   key=layerBody(key,mixBody((BodyKey){0},guardShift,w.set));
  }else if(a->atk||a->wind){
   // Load before release and let the rib cage pass the arrested hips.
   float t=id?1-a->atk/22.f:1-a->atk/(float)duration(combo);
   float side=id?(a->type==1?-1:1):(combo==1?-1:1);
   float coil=id?(a->wind?ease(steelWind(a)-a->wind,0,12):1-ease(t,0,.22f)):pulse(t,0,.129f,.31f);
   float send=a->wind?0:id?pulse(t,0,.24f,.55f):pulse(t,.16f,.39f,.61f);
   float stop=a->wind?0:pulse(t,id?.24f:.41f,id?.52f:.64f,.93f);
   key.waist+=side*(.19f*send-.16f*coil-.12f*stop);
   key.weight+=.025f*send-.032f*coil;
   key.bank+=side*(.038f*coil-.044f*stop);
   key.reach+=.028f*send-.039f*coil-.021f*stop;
   key.sink+=.018f*coil-.055f*stop-.018f*send;
  }
 }
 // Exaggerate live play for the wider camera. The close shots above
 // retain their staged amplitude.
 return mixBody((BodyKey){0},key,state==PLAY?1.20f:1.f);
}
// Live poses are driven by abrupt input changes. Ease into a new
// body key without delaying the blade, including two-tick updates.
// Cache the result for the shared shoulder, pelvis and leg solve.
static BodyKey perform(int id,float fall){
 typedef struct {BodyKey key;int frame,age,active;V root;} Memory;
 static Memory memory[N+1];
 Memory *m=memory+id;
 if(state!=PLAY){m->active=0;return desiredMovement(id,fall);}
 if(m->active&&m->frame==frame&&m->age==age)return m->key;
 BodyKey q=desiredMovement(id,fall);
 int ticks=frame-m->frame;
 if(!m->active||ticks>3||ticks<1||age<m->age||len(sub(mob[id].p,m->root))>.72f)m->key=q;
 else if(!impact){
  float rate=mob[id].atk?.62f:fall?.56f:.38f;
  loop(i,ticks)m->key=mixBody(m->key,q,rate);
 }
 m->frame=frame;m->age=age;m->active=1;m->root=mob[id].p;
 return m->key;
}
static float shoulderLead(int id,float fall){
 return perform(id,fall).shoulder;
}
