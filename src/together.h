// Joint solve. Freeze the body frames first. Only the rigid sword and its
// two IK targets move in this pass. Never bend the blade to get clearance.
static int ids[N+1],actors,partner,gloveHits,sleeveHits,pairHits,pairs,locks;
static float gapWorst,lockError;
static int silkChecks,silkHits;
static float silkMin=1;
// Only reuse data for an exact live match. Noncombat gestures,
 // study poses and the finishers can each use a different off hand.
static V dressedElbow(int id,Pose p,V neck,V crossDir,int j,int low){
 Figure*g=&figure[id];
 if(state==PLAY&&g->active&&g->cheapMode==low&&!memcmp(&p,&g->hand,sizeof p)
    &&!memcmp(&neck,&g->neck,sizeof neck)&&!memcmp(&crossDir,&g->crossDir,sizeof crossDir))
   return hull[id][26+j].center;
 return elbowFor(p,neck,crossDir,j,low);
}
#include "swivel.h"
static void refresh(int i){
 Figure*g=&figure[i];Pose p=g->hand;Volume*h=hull[i];
 Pose shared=gripFrame(p);
 Pose grip[2]={handRoll(shared,0),handRoll(shared,1)};
 V wrists[2]={gripHeel(grip[0],0),gripHeel(grip[1],1)};
 loop(j,2){
  V wrist=wrists[j];
  V joint=linkedElbow(p,g->neck,g->crossDir,j,g->cheapMode,wrist,wrists[1-j]);
  V shoulder=along(rise(g->neck,-.097f),g->crossDir,j?.192f:-.192f);
  if(state==PLAY)joint=carryElbow(i,j,joint,wrist,wrists[1-j],shoulder,p);
  h[18+j]=(Volume){gripPoint(grip[j],gripStation(j),j?.017f:-.017f,0),.084f};
  h[20+j]=(Volume){wrist,.052f};
  h[22+j]=(Volume){between(joint,wrist,.646f),.077f};
  h[24+j]=(Volume){between(joint,wrist,.328f),.090f};
  h[26+j]=(Volume){joint,.077f};
  h[28+j]=(Volume){between(shoulder,joint,.56f),.112f};
  h[30+j]=(Volume){gripPoint(p,.12f,0,(j?1:-1)*(i?.036f:.107f)),i?.048f:.067f};
 }
}
static V pushOut(V d,float radius,V fallback){
 float sq=dot(d,d);
 if(sq>=radius*radius)return zero;
 if(sq<1.e-10f)return mul(fallback,radius);
 return mul(d,radius/sqrtf(sq)-1);
}
static int beat(int age0){return age>=age0&&age<age0+4;}
static int lockPartner(){
 if(state==TRUCE&&(age==22||age==50))return 1;
 if(state==PLAY&&lockedSteel.id&&frame-lockedSteel.begin<4&&lockedSteel.ready)return lockedSteel.id;
 if(state==FINALE&&cut!=7&&(beat(firstBind())||((cut==3||cut==6)&&beat(41))||(cut==6&&beat(63))))return fallen;
 return -1;
}
// Closest points of finite segments, including almost parallel guards.
static float nearLines(V a,V d,V b,V e,float *t,float *u){
 V r=sub(a,b);
 float x=dot(d,d),y=dot(e,e),s=dot(d,e),f=dot(e,r),g=dot(d,r),det=x*y-s*s;
 float p=det>1e-9f?clamp((s*f-y*g)/det,0,1):0;
 float q=(f+p*s)/y;
 if(q<0||q>1){q=clamp(q,0,1);p=clamp((s*q-g)/x,0,1);}
 *t=p;*u=q;
 V diff=along(along(r,d,p),e,-q);return dot(diff,diff);
}
// Project both sharpened bevels and the raised ridge onto the separating
// normal. The plane of the broad face matters as a blade rolls over.
static float thickness(Pose p,V n,float t){
 float z=dot(p.normal,n)*halfEdge(p.kind,t);
 return max(fabsf(z),.34f*z+.0048f*fabsf(dot(p.side,n)));
}
static V carryNormal[N+1][N+1];
static int lastPair[N+1][N+1];
static int pairSolve(int a,int b,int check){
 Pose *p=&figure[a].hand,*q=&figure[b].hand;
 float s=0,t=0;
 V l=bladePoint(*p,0),r=bladePoint(*q,0);
 float ds=nearLines(l,sub(bladePoint(*p,1),l),r,sub(bladePoint(*q,1),r),&s,&t);
 int pin=!a&&b==partner;
 if(check==1)pairs++;
 if(ds>.15f*.15f&&!pin)return 0;
 // Five short chords match the low detail mesh. Refine on the actual curve.
 float best=100;
 V x[6],y[6];loop(j,6){x[j]=bladePoint(*p,j*.2f);y[j]=bladePoint(*q,j*.2f);}
 loop(j,5)loop(k,5){
  float u,w,dist=nearLines(x[j],sub(x[j+1],x[j]),y[k],sub(y[k+1],y[k]),&u,&w);
  if(dist<best){best=dist;s=(j+u)*.2f;t=(k+w)*.2f;}
 }
 V d1=along(p->axis,p->normal,2.f*steels[p->kind].curve*s/steels[p->kind].length),d2=along(q->axis,q->normal,2.f*steels[q->kind].curve*t/steels[q->kind].length);
 float u,w;
 V c1=bladePoint(*p,s),c2=bladePoint(*q,t);
 float l1=steels[p->kind].length,l2=steels[q->kind].length;
 nearLines(along(c1,d1,-l1*s),mul(d1,l1),along(c2,d2,-l2*t),mul(d2,l2),&u,&w);
 c1=bladePoint(*p,u);c2=bladePoint(*q,w);
 V diff=sub(c1,c2),n=unit(diff);
 float distance=len(diff);
 if(distance<.0002f||pin){
  n=unit(cross(d1,d2));if(dot(n,n)<.5f)n=p->side;
  V ref=lastPair[a][b]>=frame-1&&age>2?carryNormal[a][b]:p->side;
  if(dot(n,ref)<0)n=mul(n,-1);
  distance=dot(diff,n);
 }
 float one=thickness(*p,mul(n,-1),u),two=thickness(*q,n,w);
 float gap=distance-one-two;
 if(check==2)return gap<.001f;
 if(check){
  if(gap<-.0005f){pairHits++;gapWorst=max(gapWorst,-gap);}
  if(pin){
   locks++;lockError=max(lockError,fabsf(gap));
   V point=between(along(c1,n,-one),along(c2,n,two),.5f);
   if(sprayFrame==frame){
    hotSteel=point;
    steelTangent=unit(along(p->axis,q->axis,-dot(p->axis,q->axis)));
    loop(k,26)sparks[(sprayStart+k)%350].p=point;
   }
  }
  return 0;
 }
 if(distance<.075f||pin){lastPair[a][b]=frame;carryNormal[a][b]=n;}
 if(!pin&&gap>.003f)return 0;
 float offset=(pin?.0008f:.004f)-gap;
 if(fabsf(offset)<.00012f)return 0;
 float share=pin?.5f:!a?.26f:.5f;
 p->hand=along(p->hand,n,offset*share);
 q->hand=along(q->hand,n,-offset*(1-share));
 return 1;
}
// Pull the guard out of a folded knee or jacket without breaking the grip.
// Move the whole hilt along the contact normal. Bias the pommel toward
// the outside of the cuirass, especially during a kneeling recovery.
static int pomFaults,handFaults,guardFaults,fistFaults;
static int hiltSpace(int id,int check){
 Figure*g=figure+id;Pose p=g->hand;
 V correction=zero;
 float deepest=.0001f;
 int problems=0;
 Volume h[5];
 h[0]=(Volume){along(p.hand,p.axis,id?-.264f:-.284f),id?.030f:.039f};
 loop(k,2){
  h[k+1]=(Volume){gripHull(p,k),.084f};
  h[k+3]=(Volume){gripPoint(p,.12f,0,(k?1:-1)*(id?.036f:.107f)),id?.048f:.067f};
 }
 loop(m,actors){
  int j=ids[m];V off=sub(figure[j].hip,p.hand);if(dot(off,off)>2.5f)continue;
  loop(k,5)for(int b=0;b<STATIC_HULL+(id!=j?2:0);b++){
   Volume a=hull[j][b];
   V d=sub(h[k].center,a.center);
   float r=a.radius+h[k].radius+.002f;
   if(dot(d,d)>=r*r)continue;
   float penetration=r-len(d);
   if(penetration>.003f)problems|=b>=18?8:k==0?1:k<3?2:4;
   if(penetration>deepest){
    deepest=penetration;
    V direction=unit(d);
    if(id==j&&k<3)direction=unit(along(direction,g->chestDir,.39f));
    correction=mul(direction,penetration+.001f);
   }
  }
 }
 if(check){
  if(check==2)return problems;
  pomFaults+=problems&1;handFaults+=(problems&2)!=0;
  guardFaults+=(problems&4)!=0;fistFaults+=(problems&8)!=0;return problems;
 }
 if(dot(correction,correction)<.0000001f)return 0;
 g->hand.hand=add(p.hand,correction);return 1;
}
static int blocked(int id, int check){
 Pose *p=&figure[id].hand;
 V motion=zero,axisDelta=zero;
 float depth=0;
 int fingers=0,sleeves=0;BladeBound limit=swordBound(p);
 loop(k,actors){
  int j=ids[k];V d=sub(figure[j].hip,p->hand);
  if(dot(d,d)>6.25f)continue;
  V radialShift=sub(d,mul(p->axis,clamp(dot(d,p->axis),0,1.4f)));
  if(dot(radialShift,radialShift)>1.96f)continue;
  loop(h,CONTACT_HULL){
   Volume v0=hull[j][h];
   if(id==j&&(h==18||h==19||h==20||h==21||h>=30))continue;
   if(!check&&clearOf(limit,v0))continue;
   float t=interval(p,v0.center);
   V radial=sub(bladePoint(*p,t),v0.center);
   float dist2=dot(radial,radial);
   float r=v0.radius+.0265f;
   if(dist2>r*r)continue;
   float overlap=r-sqrtf(dist2);
   if(check){
    if(overlap>.003f&&h>=18){
     if(h<=21||h>=30)fingers=1;else sleeves=1;
    }
    continue;
   }
   if(overlap>depth){
    depth=overlap;
    V n=unit(radial);if(dot(n,n)<.1f)n=p->side;
    V tangent=along(n,p->axis,-dot(p->axis,n));
    float arm=.143f+steels[p->kind].length*t;
    float angular=partner>0&&(!id||id==partner)?0:arm*arm*dot(tangent,tangent);
    float gain=(depth+.0015f)/(.042f+angular);
    motion=mul(n,gain*.042f);
    axisDelta=angular>0?mul(tangent,arm*gain):zero;
   }
  }
 }
 if(check){gloveHits+=fingers;sleeveHits+=sleeves;return 0;}
 if(depth<.0001f)return 0;
 p->hand=add(p->hand,motion);turnSteel(p,add(p->axis,capped(axisDelta,.24f)));
 return 1;
}
// A narrow arc can trap the iterative solve between a bracer and the
// chest. Test a complete candidate (including recomputed IK) before
// accepting a different path. Prioritize the smallest change in grip.
static int fits(int id,Pose p){
 BladeBound limit=swordBound(&p);
 if(bladePoint(p,1).y<.046f||bladePoint(p,0).y<.044f)return 0;
 loop(k,actors){
  int j=ids[k];V d=sub(figure[j].hip,p.hand);if(dot(d,d)>6.25f)continue;
  loop(h,CONTACT_HULL){
   if(j==id&&(h==18||h==19||h==20||h==21||h>=30))continue;
   Volume v0=hull[j][h];float r=v0.radius+.024f;
   if(clearOf(limit,v0))continue;
   V offset=sub(bladePoint(p,interval(&p,v0.center)),v0.center);
   if(dot(offset,offset)<r*r)return 0;
  }
 }
 return 1;
}
static int escape(int id){
 Pose *p=&figure[id].hand,base=*p;
 if(fits(id,base)&&!hiltSpace(id,2))return 0;
 if(partner>0&&(!id||id==partner))return 0;
 for(int ring=1;ring<9;ring++){
  float a=.030f*ring*ring;
  loop(s,16){
   float az=s*PI*.125f;
   V shift=add(mul(base.side,cosf(az)),mul(base.normal,sinf(az)));
   Pose q=base;
   q.hand=along(q.hand,shift,min(.09f,a*.162f));
   turnSteel(&q,along(mul(base.axis,cosf(a)),shift,sinf(a)));
   if(!fits(id,q))continue;
   *p=q;refresh(id);
   int hit=hiltSpace(id,2);
   loop(m,actors){
    int j=ids[m];if(j!=id)hit|=pairSolve(min(j,id),max(j,id),2);
   }
   if(!hit&&fits(id,q)){redirects++;return 1;}
   *p=base;refresh(id);
  }
 }
 return 0;
}
// Transport the forearm roll with the cutting plane. Independently blending
// side/axis through a reversal can flip the palm over in a single frame.
static Pose settled[N+1];static V oldBase[N+1];
static int steady[N+1],lastMode[N+1];
// A timed guard needs to arrive before the two hilts are locked.
// Share the catch timing with the guard animation. Never alter hit
// detection, the held crossing or the simulation's command buffer.
static float catchLoad(int i){
 if(i||!guard||!catchId||catchId>count||state!=PLAY)return 0;
 Actor *r=mob+catchId;
 if(!r->hp||(!r->wind&&r->atk<11))return 0;
 V toward=sub(r->p,hero.p);
 if(dot(toward,toward)>5.0625f||dot(unit(toward),guardDir)<(assist?.12f:.38f))return 0;
 float due=r->wind?r->wind+2:r->atk-20;
 return (1-ease(due,1.f,6.f))*ease(due,-9,-2);
}
static V edgeVelocity[N+1],palmVelocity[N+1];
static void dampTurn(int i,Pose *p){
 if(lastMode[i]!=state||steady[i]!=frame-1||age<3)return;
 if(partner>0&&(!i||i==partner))return;
 Pose a=settled[i];V travel=sub(figure[i].pos,oldBase[i]);
 if(dot(travel,travel)>.48f)return;
 V source=add(a.hand,travel);
 float speed=(!i&&hero.atk&&combo==2)?.245f:mob[i].atk?.187f:.132f;
 float rush=catchLoad(i);
 speed+=(.095f+.016f*ease(guard,11,14))*rush;
 // For a guard cancel facing away from a second foe, measure the
 // remaining arc around the rib cage. A chord can run through the
 // torso or leave most of the turn for the contact tick.
 int closing=state==PLAY&&guard&&catchId&&catchId<=count&&(!i||i==catchId);
 float due=0;
 if(closing){
  Actor *r=mob+catchId;
  due=r->wind?r->wind+2:r->atk-20;
  V toward=sub(r->p,hero.p);
  closing=r->hp&&due>0&&due<=6&&dot(toward,toward)<5.0625f&&
          dot(unit(toward),guardDir)>(assist?.12f:.38f);
 }
 if(closing&&!i){
  SteelBind b={.id=catchId,.side=mob[catchId].type==1?-1:1};
  setupCatch(&b);
  V from=sub(source,figure[0].pos),to=sub(b.held[0].hand,hero.p);
  float turn=wrap(yaw(to)-yaw(from));
  // At an about-face the shortest hilt arc can be opposite the
  // shoulder pivot. Carry the grip around the front of the jacket.
  if(fabsf(turn)>2.30f&&continuousMotion(0,figure[0].pos)){
   float pivot=wrap(yaw(figure[0].chestDir)-shoulderTrace[0].yaw);
   if(fabsf(pivot)>.12f&&turn*pivot<0)turn-=copysignf(2*PI,turn);
  }
  float radius=hypotf(from.x,from.z);
  float stride=fabsf(turn)*radius/(due+.7f);
  if(stride>.184f){
   float part=min(.85f,1.f/(due+.22f));
   float step=clamp(turn*part,-.58f,.58f);
   V path=dir(yaw(from)+step);
   float r0=max(.39f,radius+part*(hypotf(to.x,to.z)-radius)-.058f);
   p->hand=rise(along(figure[0].pos,path,r0),from.y+part*(to.y-from.y));
   speed=max(speed,min(.27f,.142f+.044f*((assist?20:17)-guard)));
   V point=bindArc(a.axis,b.held[0].axis,a.normal,part);
   p->side=rollEdge(a,b.held[0],point,part);
   p->axis=point;
   p->normal=cross(p->side,p->axis);
  }
 }
 // Before the clearance pass, round reversals in the rotating edge
 // frame. Work relative to the moving root, so a forward advance never
 // drags a wrist behind the chest. Keep the closing catch unrestricted.
 if(state==PLAY&&!closing&&!rush){
  V tangent=along(edgeVelocity[i],a.axis,-dot(a.axis,edgeVelocity[i]));
  V edge=along(sub(p->axis,a.axis),tangent,-.75f);
  V palm=along(sub(p->hand,source),palmVelocity[i],-.76f);
  float weight=mob[i].atk?.51f:.58f;
  V aim=unit(along(p->axis,sub(capped(edge,.073f),edge),weight));
  if(dot(aim,aim)>.99f){
   p->side=followEdge(p->axis,p->side,aim);
   p->axis=aim;p->normal=cross(p->side,aim);
  }
  p->hand=along(p->hand,sub(capped(palm,.033f),palm),weight);
 }
 V delta=sub(p->hand,source);
 if(dot(delta,delta)>speed*speed){
  V position=add(source,capped(delta,speed));
  V plane=sub(position,figure[i].pos);plane.y=0;
  float l=len(plane);
  if(l<.372f)position=along(position,unit(plane),.372f-l);
  p->hand=position;
 }
 float alignment=clamp(dot(a.axis,p->axis),-1.f,1.f);
 float limit=mob[i].atk?.514f:.381f;
 // Limit the point's return speed when a tell leaves time to gather
 // the hilt. Release the limit before an imminent catch, especially on
 // late player inputs. An actual bind always bypasses dampTurn.
 if(!i&&state==PLAY&&guard&&alignment>.12f){
  float lead=12;
  for(int j=1;j<=count;j++){
   Actor *b=mob+j;
   if(!b->hp||(!b->wind&&!b->atk))continue;
   V d=sub(b->p,hero.p);
   if(dot(d,d)<5.29f)lead=min(lead,b->wind?b->wind+2:b->atk-20);
  }
  limit-=.127f*ease(lead,0,2);
 }
 limit+=.063f*rush;
 if(closing&&!i&&speed>.18f)limit=max(limit,.409f-.115f*ease(guard,assist?17:14,assist?19:16));
 if(alignment<cosf(limit)){
  V aim=bindArc(a.axis,p->axis,a.normal,limit/acosf(alignment));
  turnSteel(p,aim);
 }
 a.side=followEdge(a.axis,a.side,p->axis);a.normal=cross(a.side,p->axis);
 float tilt=clamp(dot(a.side,p->side),-1.f,1.f);
 float swivel=state==PLAY?.435f:.5917f;
 if(closing)swivel=.51f;
 if(tilt<cosf(swivel)){
  float spin=dot(a.normal,p->side)<0?-swivel:swivel;
  p->side=add(mul(a.side,cosf(spin)),mul(a.normal,sinf(spin)));
  p->normal=cross(p->side,p->axis);
 }
}
// A clearance correction can push the cutting edge across a shoulder
// in a single frame. Limit that angular acceleration *after* solving,
// committing only candidates that keep both reach, both swords and the
// rebuilt arm hulls clear. Locked steel and teleports are discontinuities.
static int safeRecovery(int id,Pose p){
 if(!fits(id,p)||hiltSpace(id,2))return 0;
 loop(k,actors){
  int j=ids[k];if(j==id)continue;
  if(pairSolve(min(id,j),max(id,j),2)||hiltSpace(j,2))return 0;
  Pose q=figure[j].hand;
  V d=sub(q.hand,p.hand);if(dot(d,d)>6.25f)continue;
  for(int h=18;h<32;h++){
   Volume shape=hull[id][h];
   V delta=sub(bladePoint(q,interval(&q,shape.center)),shape.center);
   float r=shape.radius+.0255f;
   if(dot(delta,delta)<r*r)return 0;
  }
 }
 return 1;
}
static void flowSteel(int id){
 Figure*g=figure+id;Pose end=g->hand,a=settled[id];
 V body=sub(g->pos,oldBase[id]);
 if(lastMode[id]!=state||steady[id]!=frame-1||age<3||dot(body,body)>.42f){
  edgeVelocity[id]=palmVelocity[id]=zero;return;
 }
 a.hand=add(a.hand,body);
 V edge=sub(end.axis,a.axis),step=sub(end.hand,a.hand);
 V acceleration=sub(edge,edgeVelocity[id]),brake=sub(step,palmVelocity[id]);
 int lock=partner>0&&(!id||partner==id);
 if(!lock&&state==PLAY&&catchLoad(id)<.4f&&
    (id||!guard||!catchId||dot(step,step)<.033f)&&
    (dot(edge,edge)>.168f||dot(acceleration,acceleration)>.030f||dot(brake,brake)>.0064f)){
  // Retain momentum as the edge clears a body. If the normal
  // path would cross the opponent, draw the hilt back and test a
  // glancing rotation to either side of the contact plane first.
  int hard=dot(acceleration,acceleration)>.19f||dot(brake,brake)>.036f;
  int give=hard&&!id&&hero.atk&&hitMask;
  V v0=mul(edgeVelocity[id],.71f),v1=mul(palmVelocity[id],.68f);
  V predicted=add(v0,capped(sub(edge,v0),.174f));
  V target=unit(add(a.axis,capped(predicted,.413f)));
  V wrist=add(v1,capped(sub(step,v1),.081f));
  V desired=add(a.hand,capped(wrist,id?.148f:.166f));
  float factor=.91f;int accepted=0;
  for(int trial=0;trial<(give?8:3);trial++){
   Pose q=end;
   if(give&&trial>=1&&trial<=5){
    float t=(trial==1?.24f:trial<4?.43f:.63f);
    V retract=unit(sub(g->neck,desired));
    V lift=unit(cross(target,retract));
    float side=trial==1?0:(trial%2==0?.148f:-.148f);
    q.axis=unit(along(between(target,end.axis,t),lift,side));
    q.hand=along(between(desired,end.hand,t),retract,.088f);
   }else{
    q.axis=unit(between(end.axis,target,factor));
    q.hand=between(end.hand,desired,factor);
    factor*=.50f;
   }
   q.side=rollEdge(a,end,q.axis,.79f);
   q.normal=cross(q.side,q.axis);
   // On a hard deflection, try sliding the moving sword along the
   // obstruction before accepting a jump to its opposite side. Only
   // this actor can move. Validate against both grips and all blades.
   if(hard&&trial<3){
    g->hand=q;
    for(int turn=0;turn<7;turn++){
     refresh(id);
     int moved=hiltSpace(id,0);
     moved|=blocked(id,0);
     if(!moved)break;
    }
    q=g->hand;
    // Compare the change of direction at a 35 cm lever arm with
    // the change of wrist velocity. Avoid a worse snap after projection.
    V impulse=sub(sub(q.axis,a.axis),edgeVelocity[id]);
    V pull=sub(sub(q.hand,a.hand),palmVelocity[id]);
    if(dot(impulse,impulse)+8*dot(pull,pull)>
       dot(acceleration,acceleration)+8*dot(brake,brake))continue;
   }
   V palm=sub(q.hand,g->pos);palm.y=0;
   if(dot(palm,palm)<.144f)continue;
   int overextended=0;
   loop(h,2){
    V wrist=gripWrist(q,h);
    V socket=along(rise(g->neck,-.097f),g->crossDir,h?.192f:-.192f);
    V segment=sub(wrist,armRoot(socket,wrist,g->chestDir));
    if(dot(segment,segment)>.4583f)overextended=1;
   }
   if(overextended)continue;
   g->hand=q;refresh(id);
   if(safeRecovery(id,q)){accepted=1;break;}
  }
  if(!accepted){g->hand=end;refresh(id);}
 }
 edgeVelocity[id]=capped(sub(g->hand.axis,a.axis),.42f);
 palmVelocity[id]=capped(sub(g->hand.hand,a.hand),.20f);
}
#ifndef PREPARE_DUELS
#include "tracks.h"
static V untrack(const short*s){return v(s[0]*.000125f,s[1]*.000125f,s[2]*.000125f);}
static void loadDuet(int id){
 const short*keys=duelSamples[duelStart[cut]+age][id];
 Pose*q=&figure[id].hand;
 q->hand=untrack(keys);q->axis=unit(untrack(keys+3));
 q->normal=unit(cross(untrack(keys+6),q->axis));q->side=cross(q->axis,q->normal);
 refresh(id);
}
#endif
static void solveAll(){
 static V memory[N+1],drift[N+1];static int when[N+1],was[N+1];
 Pose initial[N+1];actors=0;partner=lockPartner();
 int duet=0;
#ifndef PREPARE_DUELS
 // Revalidate the paired motion against the current bodies. Retain
 // the live solver for parries, escort finishes and all gameplay.
 if(state==FINALE&&cut<7&&fallen==1&&age>=0&&age<cuts[cut].end&&partner<0&&figure[0].active&&figure[1].active){
  duet=1;actors=2;ids[0]=0;ids[1]=1;loadDuet(0);loadDuet(1);
 }
#endif
 if(duet){loop(j,2)initial[j]=figure[j].hand;}
 else{
 loop(i,N+1)if(figure[i].active&&(state!=PLAY||lie(i)<.68f)){
  ids[actors++]=i;
  Pose*p=&figure[i].hand;
  clearSteel(i,p);initial[i]=*p;
  int pin=partner>0&&(!i||i==partner);
  if(!pin&&age>2&&when[i]==frame-1&&was[i]==state){
   p->hand=along(p->hand,memory[i],.65f);
   turnSteel(p,along(p->axis,drift[i],.55f));
  }
  dampTurn(i,p);refresh(i);
 }
 }
 for(int step=0;step<29;step++){
  int changed=0,dirty=0;
  loop(k,actors){
   int i=ids[k];Pose*p=&figure[i].hand;
   int moved=hiltSpace(i,0);moved|=blocked(i,0);
   if(bladePoint(*p,1).y<.048f){avoidFloor(p);moved=1;}
   loop(j,k)if(pairSolve(ids[j],i,0)){dirty|=1<<j;moved=1;}
   if(moved){dirty|=1<<k;changed=1;}
  }
  if(step==7||step==12||step==17||step==22||step==26){
   loop(k,actors)changed|=escape(ids[k]);
  }
  if(!changed)break;
  loop(k,actors)if(dirty&(1<<k))refresh(ids[k]);
 }
 if(!duet){loop(k,actors)flowSteel(ids[k]);}
 loop(k,actors){
  int i=ids[k];Pose *p=&figure[i].hand;
  // The smoothing pass can bring a low point back through a prone
  // thigh. Lift about the wrist, leaving contact timing and grip intact.
  if(state==PLAY&&!ground[i].low&&min(bladePoint(*p,0).y,bladePoint(*p,1).y)<.76f){
   for(int pass=0;pass<4;pass++){
    float lift=0;
    loop(j,count+1)if(j!=i&&figure[j].active&&lie(j)>=.68f){
     loop(k,STATIC_HULL){
      Volume h=hull[j][k];float u=interval(p,h.center);
      V tip=bladePoint(*p,u),d=sub(tip,h.center);
      float radius=h.radius+.031f;
      if(dot(d,d)<radius*radius){
       float height=h.center.y+sqrtf(max(.0f,radius*radius-d.x*d.x-d.z*d.z));
       lift=max(lift,(height-tip.y+.003f)/max(.18f,len(sub(tip,p->hand))));
      }
     }
    }
    if(lift<=0)break;
    turnSteel(p,rise(p->axis,min(.29f,1.23f*lift)));
   }
  }
  settled[i]=*p;oldBase[i]=figure[i].pos;steady[i]=frame;lastMode[i]=state;
  keepShoulders(i);
  when[i]=frame;was[i]=state;
  memory[i]=capped(sub(settled[i].hand,initial[i].hand),.12f);
  drift[i]=capped(sub(settled[i].axis,initial[i].axis),.36f);
  if(testing){
   int bad=gloveHits+sleeveHits+piercing+ownFaults;
   measure(i,p);blocked(i,1);hiltSpace(i,1);
   if(bad!=gloveHits+sleeveHits+piercing+ownFaults)fprintf(stderr,"FAIL frame %d age %d c%d st%d id%d pin%d\n",frame,age,ch,state,i,partner);
 }
  loop(j,k)if(testing||(!ids[j]&&i==partner))pairSolve(ids[j],i,1);
 }
}
static void reportFit(void){
 if(!testing)return;
 testGlove();
 printf("Garment vertex checks %d inside thigh %d depth %.3f mm\n",hemSamples,hemProblems,deepestHem*1000);
 printf("Pommel %d hand %d guard %d fists %d\n",pomFaults,handFaults,guardFaults,fistFaults);
 printf("Sword pairs %d intersections %d worst %.3f mm, lock poses %d largest gap %.3f mm\n",pairs,pairHits,1000*gapWorst,locks,lockError*1000);
 printf("Blade vs glove/guard %d vs sleeve %d, scarf samples %d violations %d min %.3f mm\n",gloveHits,sleeveHits,silkChecks,silkHits,silkMin*1000);
}
