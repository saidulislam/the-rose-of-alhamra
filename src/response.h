// Secondary performance for live combat. No dependency on camera angle,
// render order, random numbers or the simulation's edge sweep. Each actor
// carries one gesture and one outgoing blend, never an additive pile of hits.
enum ExchangeRole { EX_NONE, EX_DRIVE, EX_RECEIVE, EX_COVER, EX_FOILED, EX_MISS, EX_SLIP };
typedef struct { int role,begin; float side,weight,high; } Exchange;
typedef struct { Exchange now,prior; } ResponseBlend;
static ResponseBlend exchangePart[N+1];
static void resetResponse(void){memset(exchangePart,0,sizeof exchangePart);}
static void assignPart(int id,int role,float side,float weight,float high){
 ResponseBlend *d=exchangePart+id;
 if(d->now.role&&d->now.begin==frame){
  // The first contact owns a sweep through two opponents. A blow
  // received on that same tick takes priority over following through.
  if(role!=EX_RECEIVE&&role!=EX_FOILED&&role!=EX_COVER)return;
 }else d->prior=d->now;
 d->now=(Exchange){role,frame,side,weight,high};
}
// Retire the old motion permanently on a new command. A short-lived
// guard ending must not suddenly restore a half-finished reaction.
static void releasePart(void){
 ResponseBlend *d=exchangePart;
 if(d->now.role){
  d->prior=d->now;
  d->now=(Exchange){.role=EX_NONE,.begin=frame};
 }
}
static void contactDuet(int source,int target,int block,V at){
 float side=source?(mob[source].type==1?-1.f:1.f):(combo==1?-1.f:1.f);
 float height=at.y-mob[target].p.y-(target?0:altitude);
 float high=ease(height,.88f,1.52f);
 float weight=source?(source==1?1.f:.79f):combo==2?1.21f:lunging()?1.03f:.85f;
 assignPart(source,block?EX_FOILED:EX_DRIVE,side,weight,high);
 assignPart(target,block?EX_COVER:EX_RECEIVE,-side,weight,high);
}
// A missed swing spends its momentum. Do this only once, close enough
// to cross the evading player's lane, and never on remote immunity.
static void evadeDuet(int id,V toHero,float rangeTo){
 if(!dash||mob[id].atk!=16||rangeTo>2.75f||hero.hurt||dot(toHero,dir(mob[id].ang))<.31f)return;
 float side=mob[id].type==1?-1.f:1.f;
 float slip=dot(roll,dir(hero.ang+PI/2));
 float power=1.f-.43f*ease(rangeTo,1.8f,2.75f);
 assignPart(id,EX_MISS,side,power,mob[id].type==2);
 assignPart(0,EX_SLIP,fabsf(slip)<.21f?-side:slip<0?-1.f:1.f,power,0);
}
typedef struct {
 float twist,lean,dip,reach,across,lift,cut,pitch;
} Performance;
static Performance responseAt(Exchange e){
 float t=frame-e.begin;
 if(!e.role||t<0||t>=21)return (Performance){0};
 // The shoulder leads. A change in the edge angle follows the wrist.
 // The hips and weapon both settle before the next committed stroke.
 float press=pulse(t,0,3,9),spill=pulse(t,2,7,15),collect=pulse(t,8,14,21);
 float h=e.high,s=e.side;
 switch(e.role){
 case EX_DRIVE:{
  // A clean cut checks for an instant, draws through, then recocks.
  float draw=spill-.48f*collect;
  return (Performance){
   s*(.138f*draw-.051f*press),.053f*press-.023f*collect,.028f*press,
   .034f*press-.048f*spill,s*.052f*draw,.029f*collect-.025f*spill,
   s*(.205f*draw-.12f*press),-.094f*draw};
 }
 case EX_RECEIVE:{
  // The struck fighter protects the injured side after the recoil spring
  // has started. A shoulder hit opens the guard, a low cut folds it.
  float fold=spill-.36f*collect;
  return (Performance){
   s*.084f*fold,(.072f-.13f*h)*spill,.022f*(1-h)*fold,
   -.032f*fold,s*(.084f*h-.041f)*fold,(.094f*h-.056f)*spill+.032f*collect,
   s*(.16f*spill-.073f*collect),(.28f*h-.13f)*fold};
 }
 case EX_COVER:{
  // Brace into the incoming line, absorb at the knees and press out.
  float set=press+.66f*spill;
  return (Performance){
   s*(.165f*set-.080f*collect),-.082f*spill+.028f*collect,.065f*spill,
   -.059f*spill+.054f*collect,s*.076f*set,(.062f+.034f*h)*press-.044f*spill,
   s*(.34f*set-.122f*collect),(.34f+.105f*h)*set-.124f*collect};
 }
 case EX_FOILED:{
  // Release the elbow before the checked point recoils and falls.
  float kick=spill+.32f*press;
  return (Performance){
   -s*(.218f*spill-.094f*collect),-.11f*spill+.046f*collect,.04f*press,
   -.096f*kick+.037f*collect,-s*.071f*kick,.081f*kick-.051f*collect,
   -s*(.48f*kick-.14f*collect),.244f*kick-.165f*collect};
 }
 case EX_MISS:{
  float over=pulse(t,0,6,14),gather=pulse(t,6,13,21);
  return (Performance){
   s*(.255f*over-.084f*gather),.126f*over-.033f*gather,.062f*over,
   .061f*over-.07f*gather,s*.076f*over,-.069f*over+.053f*gather,
   s*(.31f*over-.146f*gather),-(.182f+.101f*h)*over+.11f*gather};
 }
 case EX_SLIP:{
  float evade=pulse(t,0,4,11);
  return (Performance){
   -s*.159f*evade,.054f*evade,.064f*evade,-.037f*evade,
   s*.053f*evade,-.042f*evade,s*.175f*evade,-.073f*evade};
 }
 default:return (Performance){0};
 }
}
// Visual follow-through only. The existing recoil impulses still own
// travel and the combat clock remains authoritative for contact.
typedef struct {Performance upper;Stumble support;} RivalArc;
// Zahra yields a heavy blow with her point outside the lead thigh.
// Carry that low guard into the next windup even after recoil settles.
static float zahraRelease(int id,float *draw){
 if(id!=1||ch!=1||mob[id].atk)return 0;
 ResponseBlend d=exchangePart[id];
 Exchange e=d.now;
 float fade=1.f;
 if(e.role!=EX_RECEIVE||e.weight<1.15f){
  fade=1-ease(frame-e.begin,0,5);
  e=d.prior;
  if(!fade||e.role!=EX_RECEIVE||e.weight<1.15f)return 0;
 }
 float t=frame-e.begin;
 if(draw)*draw=ease(t,15,28);
 return fade*ease(t,4,15)*(1-ease(t,27,39));
}
static int rivalMoving(int id){
 return id && state==PLAY && (zahraRelease(id,NULL)>0 || balance[id].ticks || mob[id].wind ||
  (lockedSteel.id==id && mob[id].stagger && frame-lockedSteel.begin<46));
}
static RivalArc rivalArc(int id){
 RivalArc a={0};
 if(!rivalMoving(id))return a;
 Actor *actor=mob+id;Balance *b=balance+id;
 float side=actor->type==1?-1.f:1.f;
 // A glancing cut turns the near shoulder. The elbow trails behind
 // while the hips catch the weight, then the hand closes the line.
 if(b->ticks){
  float t=24-b->ticks,high=b->height;
  float w=b->force*(actor->atk?.32f:1.f);
  // Carry a parried wrist into a follow-up impact instead of
  // releasing the entire shoulder the instant the hit registers.
  if(lockedSteel.id==id && frame-lockedSteel.begin<46){
   float release=pulse(frame-lockedSteel.begin,5,16,33)*(1-ease(t,0,6));
   a.upper.twist=.36f*side*release;
   a.upper.across=.163f*side*release;
   a.upper.lift=.099f*release;
   a.upper.cut=.47f*side*release;
  }
  float s=clamp(b->twist*1.7f,-1,1);
  float shock=w*pulse(t,0,4,11),tuck=w*pulse(t,3,11,21);
  float brace=w*pulse(t,7,15,24);
  float cover=tuck-.41f*brace;
  a.upper=(Performance){a.upper.twist+s*(.126f*shock-.239f*tuck),
   (.044f-.21f*high)*shock+.152f*tuck,.018f*cover,
   -.107f*tuck+.042f*brace,a.upper.across+s*(.078f*shock-.135f*tuck),
   a.upper.lift+(.149f*high-.061f)*shock-.145f*tuck+.046f*brace,
   a.upper.cut+s*(.21f*shock-.39f*tuck),(.28f*high-.081f)*shock-.198f*tuck+.13f*brace};
  a.support=(Stumble){s*(.127f*shock-.102f*brace),s*(.039f*tuck-.024f*brace),
    .036f*tuck+.014f*brace,s*(-.072f*shock+.129f*tuck-.044f*brace),
    -.046f*shock+.074f*cover};
 }else if(lockedSteel.id==id&&actor->stagger){
  // The hilt is knocked out of line first. The shoulder follows
  // after the release and the rival has to haul their guard back.
  float t=frame-lockedSteel.begin;
  float open=pulse(t,5,16,33),save=pulse(t,17,31,46);
  float sway=side*(open-.71f*save);
  a.upper=(Performance){.36f*sway,-.139f*open+.19f*save,.057f*save,
    -.08f*open+.026f*save,.163f*sway,.099f*open-.127f*save,
    .47f*sway,.162f*open-.354f*save};
  a.support=(Stumble){.21f*sway,.052f*sway,.068f*save,-.09f*sway,.066f*(save-open)};
 }else if(actor->wind){
  // Keep the loaded tell alive as a transfer from heel to toe.
  // Finish on the authored pose before the strike goes active.
  float t=1.f-actor->wind/(float)steelWind(actor);
  float coil=pulse(t,.11f,.53f,.91f),drive=pulse(t,.48f,.84f,1.f);
  float rock=side*(coil-.57f*drive);
  a.upper=(Performance){-.126f*rock,-.066f*coil+.084f*drive,.026f*coil,
    -.043f*coil+.03f*drive,-.061f*rock,.056f*coil-.009f*drive,
    -.162f*rock,.115f*coil-.058f*drive};
  a.support=(Stumble){-.085f*rock,-.047f*rock,.031f*drive,.037f*rock,-.043f*coil+.027f*drive};
  // Raise the strong of the blade to cover the temple while the
  // weight rolls to the rear heel. Keep the knees soft. Unwind the
  // waist, then let the hilt settle into the original attacking line.
  float show=id==1?((float[]){.43f,1.f,.38f,.76f,.26f,.57f,.31f})[ch]:.30f;
  float set=show*pulse(t,.13f,.45f,.82f);
  float brace=show*pulse(t,.38f,.77f,.997f);
  float roof=show*ease(t,.18f,.52f)*(1-ease(t,.71f,1.f));
  a.upper.twist+=side*(.52f*set-.32f*brace);
  a.upper.lean+=-.141f*set-.076f*brace;
  a.upper.dip-=.053f*set;
  a.upper.reach-=.265f*roof;
  a.upper.across-=side*.258f*roof;
  a.upper.lift+=.159f*roof+.035f*brace;
  a.upper.pitch+=1.16f*roof+.56f*brace;
  a.upper.cut+=side*.013f*roof;
  a.support.waist+=side*(.21f*set-.16f*brace);
  a.support.shift+=side*(.045f*set-.092f*brace);
  a.support.bank+=side*(.068f*set-.140f*brace);
  a.support.dip-=.045f*set;
  a.support.lean-=.05f*set;
 }
 return a;
}
static void playResponse(int id,Pose*p){
 ResponseBlend d=exchangePart[id];
 if(!mob[id].hp||(!rivalMoving(id)&&frame-d.now.begin>=(d.now.role?21:4)))return;
 Performance arc=rivalArc(id).upper;
 Performance x=responseAt(d.now),y=responseAt(d.prior);
 float a=d.now.weight,b=d.prior.weight*(1-ease(frame-d.now.begin,0,4));
 #define RESPONSE(k) (x.k*a+y.k*b+arc.k)
 V f=dir(mob[id].ang),r=dir(mob[id].ang+PI/2);
 p->torso+=RESPONSE(twist);
 p->lean+=RESPONSE(lean);
 p->bend+=RESPONSE(dip);
 p->hand=rise(along(along(p->hand,f,RESPONSE(reach)),r,RESPONSE(across)),RESPONSE(lift));
 turnSteel(p,rise(along(p->axis,r,RESPONSE(cut)),RESPONSE(pitch)));
 // The first falling cut has a forward-loaded tip. After it is
 // checked, turn the point down outside the receiving arm while
 // recovering the hilt above the belt. Preserve the outgoing arc
 // through a cancelled swing with the same blend as the shoulders.
 if(!id){
  loop(i,2){
   Exchange e=i?d.prior:d.now;
   if(e.role!=EX_FOILED||e.side<0||e.weight>=1.f)continue;
   float t=frame-e.begin,mix=i?1-ease(frame-d.now.begin,0,4):1.f;
   if(t>=15||mix<=0)continue;
   float deflect=mix*pulse(t,0,2.35f,7.f);
   float draw=mix*pulse(t,2,7,15);
   p->hand=rise(along(p->hand,r,-.055f*draw),.129f*draw);
   turnSteel(p,rise(p->axis,-.36f*deflect));
  }
 }
 float draw=0,shed=zahraRelease(id,&draw);
 if(shed>0){
  V low=unit(rise(dir(mob[id].ang-.69f-.31f*draw),-.58f+.14f*draw));
  p->hand=rise(along(p->hand,r,-(.05f+.031f*draw)*shed),-.099f*shed);
  turnSteel(p,between(p->axis,low,shed));
 }
 #undef RESPONSE
}

// Keep the trailing foot available to catch a miss. The pelvis follows
// the chest by several ticks, including the opposite bank on recovery.
// EX_RECEIVE already has the impulse-driven stagger in recoil.h.
static Stumble stepThrough(Exchange e){
 float t=frame-e.begin;
 if(t<1||t>=21||!e.role||e.role==EX_RECEIVE)return (Stumble){0};
 float follow=pulse(t,1,8,16),brake=pulse(t,9,15,21);
 if(e.role==EX_SLIP){follow=pulse(t,1,5,10);brake=pulse(t,5,9,13);}
 float scale=e.role==EX_DRIVE?.57f:e.role==EX_FOILED?-.73f:e.role==EX_COVER?-.54f:1.f;
 float reach=e.role==EX_SLIP?.27f:scale;
 float direction=e.role==EX_SLIP?-1.f:scale;
 float swing=follow-.31f*brake;
 float rotate=e.side*direction*swing;
 return (Stumble){
  .125f*rotate,.022f*rotate,.022f*fabsf(scale)*follow,
  -.037f*rotate,.041f*reach*swing};
}
static Stumble actingWeight(int id){
 ResponseBlend d=exchangePart[id];
 if(!mob[id].hp||(!rivalMoving(id)&&frame-d.now.begin>=(d.now.role?21:4)))return (Stumble){0};
 Stumble w=rivalArc(id).support;
 Stumble x=stepThrough(d.now),y=stepThrough(d.prior);
 float a=d.now.weight,b=d.prior.weight*(1-ease(frame-d.now.begin,0,4));
 return (Stumble){
  x.waist*a+y.waist*b+w.waist,x.shift*a+y.shift*b+w.shift,x.dip*a+y.dip*b+w.dip,
  x.bank*a+y.bank*b+w.bank,x.lean*a+y.lean*b+w.lean};
}
