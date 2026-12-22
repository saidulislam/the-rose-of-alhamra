// A downed actor remains in the encounter. The planted pelvis, shoulder
// line and heels define a swept foot obstacle, shared by every fighter.
typedef struct { int time,rising,request,grace,target,low,landed,dead; V line,pending,travel;float turn,returnYaw,bank,weaponX,weaponY; } Ground;
static Ground ground[N+1];
static float crowdFall(Ground *g){return ease(dot(g->travel,g->travel),.34f,1.03f);}
static float fallTravel(Ground*g,float t){
 // A long stumble needs a full stride between push-off and braking.
 float a=ease(t,3,30),s=clamp(t-1,0.f,23.f);
 float b=s<4?s*s/152.f:s>19?1.f-(23-s)*(23-s)/152.f:(s-2.f)/19.f;
 return a+crowdFall(g)*(b-a);
}
#include "landing.h"
#include "fallensteel.h"
static int lastLow,defeatHold;
static void resetGround(void){memset(ground,0,sizeof ground);lastLow=defeatHold=0;}
static float lie(int i){
 Ground*g=ground+i;
 if(!g->time)return 0;
 return ease(g->time,1+5*crowdFall(g),32)*(1-ease(g->rising,1,29));
}
static void dropActor(int id,int killed){
 Actor*a=mob+id;Ground*g=ground+id;
 int flat=g->time>0;
 if(!flat){*g=(Ground){.time=1,.line=mul(dir(a->ang),-1)};}
 if(!flat&&(!killed||(id>1&&alive>1))){
  landingRoom(id);
  g->travel=g->pending;g->returnYaw=-g->turn;
  g->bank=ease(len(g->pending),.50f,1.35f)*(dot(g->pending,dir(a->ang+PI/2))<0?-1:1);
  if(len(g->pending)>.001f)balance[id].drift=zero;
 }
 if(!flat)laySteel(id);
 if(killed){g->dead=1;a->fall=flat?1:47;}
 g->low=g->target=0;a->atk=a->wind=a->stagger=0;a->speed=0;
 if(!id)guard=dash=queue=chain=shield=0;
 if(killed||!flat)bodyCue(killed?1:0,id,ch);
}
static int lowOpen(int id){
 Ground*g=ground+id;
 return mob[id].hp&&g->time>=32&&g->rising<13;
}
static int lowTarget(void){
 int best=0;float near=1.96f;
 for(int i=1;i<=count;i++)if(lowOpen(i)&&!heldBack(i)){
  float r=len(sub(hero.p,mob[i].p));if(r<near){near=r;best=i;}
 }
 return best;
}
static float floorDistance(V p,int id){
 V d=sub(p,mob[id].p),u=ground[id].line;
 return len(along(d,u,-clamp(dot(d,u),-.74f,.73f)));
}
static int stumble(int i,V prev){
 Actor*a=mob+i;Ground*g=ground+i;
 if(!a->hp||g->time||g->grace||heldBack(i)||(!i&&altitude>.21f))return 0;
 V step=sub(a->p,prev);float distance=len(step);
 if(distance<.029f||distance>.55f)return 0; // teleports have no swept feet
 for(int j=1;j<=count;j++){
  if(!ground[j].dead||ground[j].time<34)continue;
  float r=floorDistance(prev,j);
  if(r<=.34f||r>distance+.34f)continue;
  int steps=1+(int)(distance/.07f);
  for(int k=1;k<=steps;k++){
   V q=along(prev,step,k/(float)steps);
   if(floorDistance(q,j)>.34f)continue;
   a->p=q;
   dropActor(i,0);
   if(!i){
    answerTicks=leap=0;altitude=0;inputBuffer=(CombatInput){0};
    releasePart();resetBind();
   }else{
    if(i==1){curse=0;exposed=max(exposed,120);}
    if(answerId==i)answerTicks=0;
   }
   balance[i]=(Balance){0};
   return 1;
  }
 }
 return 0;
}
static void groundStep(int id,int pressed){
 Ground*g=ground+id;Actor*a=mob+id;
 dec(g->grace);
 if(!g->time)return;
 if(g->time<600)g->time++;
 landingAdvance(a,g);
 if(g->time==30&&!g->landed){bodyCue(2,id,ch);g->landed=1;}
 if(g->dead){
  // A strike caught during push-off sends the shoulders back to the
  // floor over several ticks. Continue the roll even if the fight ended.
  if(g->rising){
   int t=g->rising;g->rising=max(t-2,0);
   a->ang+=g->returnYaw*(ease(g->rising,7,29)-ease(t,7,29));
   g->line=mul(dir(a->ang),-1);
  }
  return;
 }
 if(!id&&(pressed&B))g->request=1;
 if(g->time>=32&&(g->request||(id&&g->time>=78+id*4)||(!id&&assist&&g->time>=46))){
  int t=++g->rising;
  // Unwind the shoulder roll as the planted foot takes the load.
  float unwind=ease(t,7,29)-ease(t-1,7,29);
  a->ang+=g->returnYaw*unwind;
  g->line=mul(dir(a->ang),-1);
  if(t>=29){
   *g=(Ground){.grace=38};a->delay=14;
   if(!id){shield=12;cool=10;inputBuffer=(CombatInput){0};}
  }
 }
}
