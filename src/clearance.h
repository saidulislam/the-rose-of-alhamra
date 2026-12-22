// Build every actor's skeleton first. Project the rigid sword away from the
// floor and the other moving silhouettes before binding either glove.
typedef struct{
 V pos,fw,rt,chestDir,crossDir,hip,neck;
 float alpha,twist,fall,trail;
 int metal,gold,cloth,cheapMode,active;
 Pose hand;
} Figure;
static Figure figure[N+1];
typedef struct {V center;float radius;} Volume;
enum {STATIC_HULL=18, CONTACT_HULL=32};
static Volume hull[N+1][32];
static int testedEdges,adjustments,piercing,groundFaults,overlaps,ownFaults;
static float worstDepth,lowestPoint=10;
static void makeHull(int id){
 Figure*g=figure+id;Volume*h=hull[id];
 h[0]=(Volume){rise(g->neck,.161),.154};
 h[1]=(Volume){between(g->hip,g->neck,.79),.242};
 h[2]=(Volume){between(g->hip,g->neck,.38),.212};
 h[3]=(Volume){rise(g->hip,-.061),.23};
 loop(j,2){
  float s=j?1:-1;
  h[4+j]=(Volume){along(rise(g->neck,-.091f),g->crossDir,.192*s),.128};
  h[6+j]=(Volume){along(between(g->pos,g->hip,.57),g->rt,.128*s),.14};
 }
 h[8]=(Volume){between(g->pos,g->hip,.28),.124};
 loop(j,2){
  V k=knees[id][j],root=sockets[id][j];
  h[9+j]=(Volume){k,.132};
  h[11+j]=(Volume){between(root,k,.56f),.153f};
  h[13+j]=(Volume){between(root,k,.26f),.154f};
  h[15+j]=(Volume){along(rise(g->hip,-.172f),g->crossDir,j?.133f:-.133f),id?.194f:.163f};
 }
 h[17]=(Volume){rise(g->neck,.277f),.139f};
}
// Quadratic steel lies within curve/4 of the chord between guard
// and tip, because the deviation is curve*t*(1-t). Reject distant
// body samples before solving for the nearest point on the curve.
typedef struct {V base,edge;float reciprocal,margin;} BladeBound;
static inline BladeBound swordBound(const Pose*p){
 V a=bladePoint(*p,0),u=sub(bladePoint(*p,1),a);
 return (BladeBound){a,u,1.f/dot(u,u),.028f+.25f*fabsf(steels[p->kind].curve)*len(p->normal)};
}
static inline int clearOf(BladeBound b,Volume h){
 V d=sub(h.center,b.base);
 float t=clamp(dot(d,b.edge)*b.reciprocal,0.f,1.f);
 V q=along(d,b.edge,-t);float r=b.margin+h.radius;
 return dot(q,q)>r*r;
}
static float interval(Pose *p,V c){
 float u=clamp((dot(sub(c,p->hand),p->axis)-.143f)/steels[p->kind].length,0.f,1.f);
 return clamp(u+dot(sub(c,bladePoint(*p,u)),p->normal)*(2.f*steels[p->kind].curve*u/(steels[p->kind].length*steels[p->kind].length)),0.f,1.f);
}
static void avoidFloor(Pose*p){
 V tip=bladePoint(*p,1);
 if(tip.y>=.064f)return;
 // Keep the sword length exact. Rotate around the hilt instead of
 // flattening the geometry against the courtyard.
 float elevation=clamp((.066f-p->hand.y-steels[p->kind].curve*p->normal.y)/(.143f+steels[p->kind].length),-.994f,.994f);
 V level=p->axis;level.y=0;
 if(dot(level,level)<.00001)level=dir(0);
 turnSteel(p,rise(mul(unit(level),sqrtf(1-elevation*elevation)),elevation));
}
static int redirects;
static int safeArc(Pose *p,int *ids,int k){
 if(bladePoint(*p,1).y<.048)return 0;
 BladeBound limit=swordBound(p);
 loop(i,k)loop(a,STATIC_HULL){
  Volume h=hull[ids[i]][a];if(clearOf(limit,h))continue;V d=sub(bladePoint(*p,interval(p,h.center)),h.center);
  float r=h.radius+.025f;
  if(dot(d,d)<r*r)return 0;
 }
 return 1;
}
static void clearSteel(int id,Pose*p){
 Figure*g=figure+id;
 static V error[N+1];
 static int stamp[N+1],modeWas[N+1];
 V original=p->axis;
 int parrying=state==PLAY&&lockedSteel.id&&frame-lockedSteel.begin<=3&&(!id||id==lockedSteel.id);
 if(!parrying&&stamp[id]==frame-1&&modeWas[id]==state&&age>2){
  turnSteel(p,along(original,error[id],.68f));
 }
 stamp[id]=frame;modeWas[id]=state;
 int ids[N+1],k=0;
 loop(j,count+1)if(figure[j].active){
  V d=sub(figure[j].hip,p->hand);
  if(dot(d,d)<5.0)ids[k++]=j;
 }
 if(state==STUDY&&id&&count==0)ids[k++]=id;
 for(int pass=0;pass<9;pass++){
  avoidFloor(p);BladeBound limit=swordBound(p);float deepest=0;V correction=zero;
  loop(i,k){
   int j=ids[i]; Volume*h=hull[j];
   if(parrying&&j!=id)continue;
   loop(a,STATIC_HULL){
    if(clearOf(limit,h[a]))continue;
    float u=interval(p,h[a].center);
    V radial=sub(bladePoint(*p,u),h[a].center);
    float sq=dot(radial,radial),r=h[a].radius+.026f;
    if(sq>=r*r)continue;
    float dist=sqrtf(sq),depth=r-dist;
    if(depth<=deepest)continue;
    deepest=depth;
    V n=dist>.0001f?mul(radial,1.f/dist):p->side;
    V tangent=along(n,p->axis,-dot(n,p->axis));
    if(dot(tangent,tangent)<.02f)tangent=p->side;
    float weight=.143f+steels[p->kind].length*u;
    correction=mul(unit(tangent),min(.36f,(depth+.004f)/weight));
   }
  }
  if(deepest<.0006f)break;
  if(!pass)adjustments++;
  turnSteel(p,add(p->axis,correction));
 }
 avoidFloor(p);avoidFloor(p);
 // If two constraints oppose each other, choose the first clear
 // direction on successively wider cones around the corrected blade.
 if(!safeArc(p,ids,k)){
  redirects++;int found=0;Pose base=*p;
  for(int ring=1;ring<=7&&!found;ring++){
   float angle=.063f*ring*ring;
   for(int spoke=0;spoke<12;spoke++){
    float az=spoke*.5235988f;
    V lateral=add(mul(base.side,cosf(az)),mul(base.normal,sinf(az)));
    Pose q=base;
    turnSteel(&q,along(mul(base.axis,cosf(angle)),lateral,sinf(angle)));
    if(safeArc(&q,ids,k)){*p=q;found=1;break;}
   }
  }
  if(!found)*p=base;
 }
 error[id]=capped(sub(p->axis,original),.46f);
 }
static void measure(int id,Pose*p){
 Figure*g=figure+id;
 int ids[N+1],k=0;
 loop(j,N+1)if(figure[j].active)ids[k++]=j;
 testedEdges++;
 float bottom=min(bladePoint(*p,1).y,bladePoint(*p,0).y);
 lowestPoint=min(lowestPoint,bottom);
 if(bottom<.025f)groundFaults++;
 int me=0,other=0;
 loop(i,k){
  int j=ids[i];Volume*h=hull[j];
  loop(a,STATIC_HULL){
   V d=sub(bladePoint(*p,interval(p,h[a].center)),h[a].center);
   float depth=h[a].radius+.023f-len(d);
   if(depth>.001f){
    worstDepth=max(worstDepth,depth);
    if(j==id)me=1;else other=1;
   }
  }
  if(j<id&&len(sub(figure[j].pos,g->pos))<.696f)overlaps++;
 }
 piercing+=other;ownFaults+=me;
}

// The solver precedes cloth. Fade its secondary motion smoothly before
// any blade reaches a moving sleeve sample, including the wearer's blade.
static float sleeveRoom(int id,int hand){
 float room=1.f;
 loop(i,count+1){
  if(!figure[i].active)continue;
  Pose *p=&figure[i].hand;
  V reach=sub(p->hand,hull[id][26+hand].center);
  if(dot(reach,reach)>3.61f)continue;
  for(int h=22+hand;h<=29;h+=2){
   Volume q=hull[id][h];
   V d=sub(bladePoint(*p,interval(p,q.center)),q.center);
   float r=q.radius+.044f;
   if(dot(d,d)<=r*r)return 0.f;
   room=min(room,ease(dot(d,d),r*r,(r+.06f)*(r+.06f)));
  }
 }
 return room;
}
