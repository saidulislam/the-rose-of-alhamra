// A short impulse propagates from the contact into the trunk, then into
// the feet. All springs are integrated at the 60 Hz simulation rate.
typedef struct {
 V recoil,velocity,drift,impactLine;
 float turn,spin,dip,knee,neck,headSpeed,force,height,twist;
 int ticks;
} Balance;
static Balance balance[N+1];
static int reactions,highHits,lowHits,heavyHits;
static float frameKick,frameVelocity;
static int queuedEdges;
static void resetResponse(void);
static void clearBalance(void){
 resetResponse();
 memset(balance,0,sizeof balance);frameKick=frameVelocity=0;queuedEdges=0;
}
static V capped(V a,float limit){
 float d=dot(a,a);return d>limit*limit?mul(a,limit/sqrtf(d)):a;
}
static void receive(int id,V push,V at,float strength,int slash){
 Actor *a=mob+id;
 Balance *q=balance+id;
 float ht=clamp((at.y-a->p.y-.86f)/.81f,0,1);
 V fw=dir(a->ang),rt=cross(fw,up);
 push.y=0;
 if(dot(push,push)<.01)push=mul(fw,-1.f);
 push=unit(push);
 float lateral=dot(rt,push),off=clamp(dot(sub(at,a->p),rt)*4.4f,-1,1);
 float inertia=id==1?(ch==4?.67f:ch==6?.82f:.91f):1;
 strength=clamp(strength*inertia,.44f,1.66f);
 float torsion=clamp(lateral*.74f-off*.52f+slash*.36f,-1,1);
 V line=unit(along(push,rt,slash*.33f));
 q->drift=capped(along(q->drift,line,.062f*strength),.096f);
 q->velocity=capped(along(q->velocity,line,(.037f+.04f*ht)*strength),.093f);
 q->spin=clamp(q->spin+torsion*strength*.153f,-.20f,.20f);
 q->knee=clamp(q->knee+(.058f-.041f*ht)*strength,.006f,.079f);
 q->headSpeed+=(torsion*.077f+slash*.025f)*strength;
 q->impactLine=line;
 q->force=strength;q->ticks=24;q->height=ht;q->twist=torsion;
 frameVelocity+=.016f*strength;
 if(id){reactions++;if(ht>.55f)highHits++;else lowHits++;if(strength>1.1f)heavyHits++;}
}
static void respond(void){
 frameVelocity=(frameVelocity-.22f*frameKick)*.65f;
 frameKick=clamp(frameKick+frameVelocity,-.045f,.045f);
 loop(i,count+1){
  Balance *q=balance+i;
  if(!q->ticks)continue;
  q->ticks--;
  if(!impact){
   mob[i].p=add(mob[i].p,q->drift);
   q->drift=mul(q->drift,.787f);
  }
  q->velocity=mul(along(q->velocity,q->recoil,-.095f),.745f);
  q->recoil=capped(add(q->recoil,q->velocity),.178f);
  q->spin=(q->spin-.087f*q->turn)*.767f;
  q->turn=clamp(q->turn+q->spin,-.43f,.43f);
  q->headSpeed=(q->headSpeed+.09f*(q->turn*.47f-q->neck))*.71f;
  q->neck=clamp(q->neck+q->headSpeed,-.29f,.29f);
  q->knee=(q->knee-.052f*q->dip)*.76f;
  q->dip=clamp(q->dip+q->knee,-.017f,.17f);
  // Yield to the weapon, then catch the head and wrists in sequence.
  // Ease the remaining offsets to zero before retiring the response.
  if(q->ticks<7){
   float fade=ease(q->ticks,0,7);
   q->neck*=fade;q->turn*=fade;q->dip*=fade;
   q->recoil=mul(q->recoil,fade);
  }
  if(!q->ticks)*q=(Balance){0};
 }
}
static void turnSteel(Pose *p,V axis){
 if(dot(axis,axis)<.001f)return;
 axis=unit(axis);
 V side=sub(p->side,mul(axis,dot(axis,p->side)));
 if(dot(side,side)<.0002f)side=cross(axis,p->normal);
 p->axis=axis;p->side=unit(side);p->normal=cross(p->side,axis);
}
typedef struct {float waist,shift,dip,bank,lean;} Stumble;
#include "response.h"
static void feelHit(int id,Pose *p){
 playResponse(id,p);
 Balance *b=balance+id;
 if(!b->ticks)return;
 // The guard briefly lags behind the ribs. After a low impact it
 // folds inward to protect the trunk, then rises with the recovery.
 float tick=24-b->ticks;
 float give=b->force*pulse(tick,1,6,15);
 float gather=b->force*pulse(tick,7,14,24);
 float drop=(1-b->height)*give;
 float turn=b->turn+.035f*b->twist*(give-gather);
 p->torso+=turn;
 p->bend+=b->dip+.025f*drop;
 p->hand=rise(along(p->hand,b->recoil,.62f),-b->dip*1.25f-.026f*drop+.024f*gather);
 p->hand=along(p->hand,dir(mob[id].ang),-.028f*give+.013f*gather);
 p->hand=along(p->hand,dir(mob[id].ang+PI/2),.21f*turn);
 float roll=b->turn*.64f+b->twist*(.086f*give-.042f*gather);
 turnSteel(p,rise(along(p->axis,p->side,roll),-b->dip*1.65f-.094f*drop+.058f*gather));
}
// Let the displaced shoulder pull the pelvis off its support several ticks
// after contact. A low hit folds the trunk while a high one rocks it back.
// This follows the simulation clock through hit stop without moving a weapon.
static Stumble loseBalance(int id){
 const Balance *q=balance+id;
 if(state!=PLAY)return (Stumble){0};
 Stumble action=actingWeight(id);
 if(!q->ticks)return action;
 float t=24-q->ticks;
 float scale=.8f*q->force;
 float flinch=scale*pulse(t,0,4,11);
 float stumble=scale*pulse(t,3,10,19);
 float catch=scale*pulse(t,11,17,24);
 // The shove is expressed in world space. As a fighter pivots to face
 // a new opponent the pelvis still catches the original line of force.
 // An off-centre thrust tips the trunk even when it causes little spin.
 V forward=dir(mob[id].ang);
 float across=dot(q->impactLine,cross(forward,up)),back=-dot(q->impactLine,forward);
 float side=q->twist;
 float weight=across*(.034f*stumble-.011f*catch);
 float brace=back*(.022f*stumble-.009f*catch);
 return (Stumble){
  action.waist+side*(.21f*flinch-.29f*stumble+.07f*catch),
  action.shift+side*(.034f*stumble-.019f*catch)+weight,
  action.dip+(.013f+.035f*(1.f-q->height))*stumble-.013f*catch,
  action.bank+side*(.075f*flinch-.039f*stumble)+across*.031f*flinch,
  action.lean+(.055f-.103f*q->height)*flinch+.040f*stumble-.02f*catch+brace};
}
