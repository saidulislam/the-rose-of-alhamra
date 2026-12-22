// Solve once, on loss of balance. Score short outward slides and shoulder
// turns against the resting footprint of each other body, in court space.
static float floorClearance(V p,V line,V other,V axis,V *escape){
 V delta=sub(p,other);
 float best=-10;
 V axes[4]={cross(axis,up),cross(line,up),axis,line};
 loop(a,4){
  V n=axes[a];float d=dot(n,delta);
  float clearance=fabsf(d)-.77f*(fabsf(dot(n,line))+fabsf(dot(n,axis)));
  if(clearance>best){*escape=d<0?mul(n,-1):n;best=clearance;}
 }
 return best;
}
#include "rails.h"
static void landingRoom(int id){
 Actor*a=mob+id;Ground*g=ground+id;
 int others[N+1],n=0;
 loop(j,count+1)if(j!=id&&ground[j].time&&len(sub(a->p,mob[j].p))<3.2f)others[n++]=j;
 if(!n&&len(a->p)<6.1f)return;
 float best=1e6f;int retry=0;
 for(int k=-6;k<=6;k++){
  float turn=k*(PI/12),score=.067f*turn*turn;
  V line=mul(dir(a->ang+turn),-1),p=a->p;
  // A downed swordsman occupies more width than the ankle trip test.
  loop(pass,4){
   loop(m,n){
    int j=others[m];V axis;
    float gap=floorClearance(p,line,add(mob[j].p,ground[j].pending),ground[j].line,&axis);
    if(gap<.655f)p=along(p,axis,.655f-gap);
   }
   for(int s=-1;s<=1;s+=2){
    V end=along(p,line,s*.87f);float r=len(end);
    if(r>6.89f)p=along(p,end,6.89f/r-1);
   }
   p=add(a->p,capped(sub(p,a->p),.76f));
  }
  float outside=max(len(along(p,line,.87f)),len(along(p,line,-.87f)))-6.89f;
  int invalid=outside>.0001f;
  if(outside>0)score+=300*outside*outside;
  V travel=sub(p,a->p);score+=dot(travel,travel);
  loop(m,n){
   int j=others[m];V axis;
   float gap=floorClearance(p,line,add(mob[j].p,ground[j].pending),ground[j].line,&axis);
   if(gap<.64f)invalid=1;
   float overlap=max(0.f,.64f-gap);score+=80*overlap*overlap;
  }
  if(score<best){
   best=score;retry=invalid;g->pending=travel;g->turn=turn;g->line=line;
  }
 }
 if(retry||len(g->pending)>.68f)findLandingLane(id,others,n);
}
static void landingAdvance(Actor*a,Ground*g){
 if(g->time>30)return;
 // Most rotation happens as the knees buckle. Momentum runs out before
 // the back settles. Consume only the remaining displacement each tick.
 float t=g->time;
 // In a confined lane commit the travel to the two stumbling steps.
 // The pelvis must decelerate before the shoulder lands.
 float move=fallTravel(g,t),oldMove=fallTravel(g,t-1);
 float turn=ease(t,1,27),oldTurn=ease(t-1,1,27);
 V delta=mul(g->pending,(move-oldMove)/max(.00001f,1-oldMove));
 float twist=g->turn*(turn-oldTurn)/max(.00001f,1-oldTurn);
 a->p=add(a->p,delta);g->pending=sub(g->pending,delta);
 a->ang+=twist;g->turn-=twist;
}
