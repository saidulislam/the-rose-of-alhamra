// Visual-only sword bind. The simulation still chooses the parry and damage.
// Resolve both sides once, after the strike push and actor separation. This
// keeps results independent of which fighter the renderer visits first.
typedef struct {
 int id,begin,ready,side;
 Pose held[2];
 V anchor[2],meet;
 float crossing[2];
} SteelBind;
static SteelBind lockedSteel;
// Catch height, separation, cant, redirection, counter lift, coil, beat.
// Used by the approach and the contact solver so the hands do not pop
// when the attack clock hands control to the paired pose.
typedef struct{float height,width,slant,sweep,lift,coil,delay;} CrossCut;
static const CrossCut captainCrossings[7]={
 { .068f,.010f, .046f, .041f, .042f, .075f, 0}, // Harith drives high
 {-.093f,.048f,-.053f, .075f,-.061f, .148f,-1}, // Zahra flings wide
 { .024f,-.022f,.062f,-.026f, .096f,-.065f, 1}, // Nadir lifts inside
 {-.068f,.031f, .035f, .061f, .051f, .111f,-1}, // Safiya yields and turns
 { .105f,-.014f,-.078f,-.014f,-.084f, .072f, 2}, // Bashir bears down
 {-.049f,.055f,-.036f, .083f,-.032f, .154f, 0}, // Khalid sweeps out
 { .092f,.014f, .075f, .034f, .105f, .105f, 1}  // Zahir climbs across
};
static CrossCut catchShape(int id){return id==1&&ch>=0&&ch<7?captainCrossings[ch]:(CrossCut){0};}
void resetBind(void){lockedSteel=(SteelBind){0};}
void startBind(int id){
 if(id<=0||id>count)return;
 // The first sword caught on a tick owns the two-handed guard. Other
 // successful counters on this tick must not drag it to a second target.
 if(lockedSteel.id&&lockedSteel.begin==frame)return;
 lockedSteel=(SteelBind){.id=id,.begin=frame,.side=mob[id].type==1?-1:1};
}
// Smooth interpolation on the unit sphere. The reference vector gives
// the rotation plane for a nearly antiparallel recovery (rear attacks).
static V bindArc(V a,V b,V ref,float k){
 if(k<=0)return a;
 if(k>=1)return b;
 float cosab=clamp(dot(a,b),-1.f,1.f);
 if(cosab>.998f)return unit(between(a,b,k));
 V tangent=along(b,a,-cosab);
 if(dot(tangent,tangent)<.000001f)tangent=along(ref,a,-dot(ref,a));
 float angle=acosf(cosab)*k;
 return add(mul(a,cosf(angle)),mul(unit(tangent),sinf(angle)));
}
// Keep the emission origin in world space at first touch. The solver
// corrects the nominal crossing to the surfaces of the two bevels.
static V hotSteel,steelTangent;
static void bindSpray(V point,V line){
 hotSteel=point;steelTangent=line;
 sprayStart=slot;sprayFrame=frame;
 // Local deterministic distribution keeps animation out of the gameplay RNG.
 V normal=unit(cross(line,up));
 for(int i=0;i<26;i++){
  float u=i*2.39996323f;
  V ray=add(mul(normal,cosf(u)),mul(up,sinf(u)));
  ray=along(ray,line,.38f*sinf(u*2.4f));
  // Keep the contact legible. A few hot shards travel beyond the
  // guard, the smaller ones fall away next to the edge.
  float speed=(i%6==0?.107f:.024f+.009f*(i%5));
  V vel=rise(mul(ray,speed),.018f);
  sparks[slot++%350]=(Spark){point,vel,7+i%10,i%3?GOLD:WHITE};
 }
}
static void setupCatch(SteelBind *b){
 Actor *enemy=&mob[b->id];
 V diff=sub(enemy->p,hero.p);diff.y=0;
 V toward=len(diff)>.02f?unit(diff):dir(hero.ang);
 V side=mul(cross(toward,up),b->side);
 V hand[2];CrossCut shape=catchShape(b->id);
 // Diagonally opposed hilts create a crossing even in a crowded clinch.
 // Lower the lead wrist when the defender is airborne.
 for(int i=0;i<2;i++){
  Actor *a=i?enemy:&hero;
  float sign=i?-1.f:1.f;
  V fw=mul(toward,sign);
  b->anchor[i]=a->p;
  float y=(i?1.24f:1.13f+.81f*altitude)+shape.height+sign*shape.slant;
  float reach=clamp(len(diff)*.29f,.415f,.546f);
  hand[i]=along(along(rise(a->p,y),fw,reach),side,sign*(.215f+shape.width));
 }
 b->meet=rise(between(hand[0],hand[1],.5f),.405f);
 b->meet=along(b->meet,side,.082f+.88f*shape.slant);
 for(int i=0;i<2;i++){
  Actor *a=i?enemy:&hero;
  V fw=mul(toward,i?-1.f:1.f);
  V delta=sub(b->meet,hand[i]);float distance=len(delta);
  V chord=unit(delta);
  V lateral=unit(cross(chord,up));
  if(dot(lateral,lateral)<.5f)lateral=cross(fw,up);
  V vertical=cross(lateral,chord);
  float roll=(i?-.52f:.49f)*b->side;
  V broad=add(mul(lateral,cosf(roll)),mul(vertical,sinf(roll)));
  // The curve is measured along the spine, orthogonal to the blade axis.
  // Invert its chord length so each rigid sword goes through the same
  // world point. Clamp to the blade, never the quillons or the pommel.
  int kind=weaponFor(i?b->id:0);float t=clamp((distance-.143f)/steels[kind].length,.04f,.98f);
  b->crossing[i]=t;
  float curve=steels[kind].curve*t*t;
  V axis=unit(along(chord,cross(broad,chord),-curve/max(.01f,distance)));
  V spine=cross(broad,axis);
  // Align the sternum to the grip instead of squaring both actors.
  float twist=wrap(yaw(fw)-a->ang+.224f*b->side);
  Pose result={hand[i],axis,broad,spine,twist,i?.061f:.101f,i?.098f:.057f,kind};
  result.hand=add(result.hand,sub(b->meet,bladePoint(result,t)));
  if(!i)result.hand=rise(result.hand,-altitude);
  b->held[i]=result;
 }
 b->ready=1;
}
// Follow the sword axis by the smallest rotation, then apply the
// remaining pronation about that axis. Blending the side independently
// could flip the wrist as the incoming guard passed through vertical.
static V followEdge(V from,V side,V axis){
 V hinge=cross(from,axis);
 float c=dot(from,axis);
 if(c<-.997f)return unit(along(side,axis,-dot(side,axis)));
 V tangent=cross(hinge,side);
 return unit(along(add(side,tangent),cross(hinge,tangent),1.f/(1.f+c)));
}
static V rollEdge(Pose a,Pose b,V axis,float mix){
 V side=followEdge(a.axis,a.side,axis);
 V target=followEdge(b.axis,b.side,axis);
 V spine=cross(side,axis);
 float twist=atan2f(dot(target,spine),dot(target,side))*mix;
 return add(mul(side,cosf(twist)),mul(spine,sinf(twist)));
}
// As a telegraphed cut comes down, present the strong third of the
// blade. Neither the timing window nor the simulation hit sweep changes.
static void braceGuard(int id,Pose*out){
 if(!guard||state!=PLAY||(lockedSteel.id&&frame-lockedSteel.begin<12))return;
 int threat=0;float best=20;
 for(int j=1;j<=count;j++){
  Actor *a=mob+j;
  if(!a->hp||(!a->wind&&a->atk<11))continue;
  float distance=len(sub(a->p,hero.p));
  if(distance>2.25f)continue;
  float ticks=a->wind?a->wind+2:a->atk-20;
  if(ticks<best){threat=j;best=ticks;}
 }
 if(!threat||(id&&id!=threat))return;
 float amount=(1-ease(best,0,8))*ease((assist?20:17)-guard,0,3)*ease(guard,0,3);
 // An uncaught cut leaves the brace as the weapon travels past.
 // Release the same two targets smoothly before threat eligibility ends.
 amount*=ease(best,-10.f,-1.f);
 if(amount<.001f)return;
 SteelBind stage={.id=threat,.side=mob[threat].type==1?-1:1};
 setupCatch(&stage);
 Pose aim=stage.held[id!=0];
 // Bring the tips up outside the crossing, then lay the cutting
 // edges together on the catch instead of waiting in a static X.
 // Lead the turn by two ticks so the point is already descending
 // as a fast thrust reaches the first possible contact sample.
 float entry=ease(best,-1.7f,2.7f)*ease((assist?20:17)-guard,0,3)*(1-ease(best,3,7))*ease(guard,0,3);
 V axis=bindArc(out->axis,aim.axis,out->normal,amount);
 if(entry>0){
  V back=unit(sub(mob[id].p,mob[id?0:threat].p));
  V ready=unit(along(up,back,id?.18f:.08f));
  axis=bindArc(axis,ready,out->normal,entry*(id?.83f:.78f));
 }
 V side=rollEdge(*out,aim,axis,amount);
 V n=cross(side,axis);
 if(dot(n,n)<.0001f)return;
 out->axis=axis;out->normal=unit(n);out->side=cross(axis,out->normal);
 V from=sub(out->hand,mob[id].p),to=sub(aim.hand,mob[id].p);
 float distance=hypotf(from.x,from.z)*(1-amount)+hypotf(to.x,to.z)*amount;
 V direction=dir(yaw(from)+wrap(yaw(to)-yaw(from))*amount);
 out->hand=rise(along(mob[id].p,direction,distance),from.y+(to.y-from.y)*amount);
 out->torso+=wrap(aim.torso-out->torso)*amount;
 out->bend+=(aim.bend-out->bend)*amount;
 out->lean+=(aim.lean-out->lean)*amount;
}
static void solveBind(void){
 setupCatch(&lockedSteel);
 bindSpray(lockedSteel.meet,unit(sub(lockedSteel.anchor[1],lockedSteel.anchor[0])));
}
static float pulseBind(float t,float a,float b,float c){return ease(t,a,b)*(1.f-ease(t,b,c));}
void bindPose(int id,Pose *out){
 SteelBind *b=&lockedSteel;
 if(!b->id||b->id>count||(id&&id!=b->id)||state!=PLAY)return;
 int tick=frame-b->begin;
 if(tick<0||tick>=17)return;
 if(!b->ready)solveBind();
 int i=id!=0;
 Pose p=b->held[i];
 // The wrists catch the impulse before the shoulders load. Feed that
 // compression into the original recovery while the knees take the weight.
 float pressure=pulseBind(tick,0,3,8);
 // Release the crossing according to the incoming cut. A reversed
 // cut gets swept outside, a descending cut is shed under the guard,
 // and the direct thrust is turned aside in a short rising beat.
 int style=mob[b->id].type;
 int outside=style==1,under=style==2;
 CrossCut shape=catchShape(b->id);
 float lever=pulseBind(tick,3,(under?9:outside?8:7)+shape.delay,under?16:14);
 float recoil=pulseBind(tick,under?6:5,(under?11:outside?9:10)+shape.delay,17);
 float release=ease(tick,i?7:5,17);
 // Separate gradually after a successful catch. Let the lead
 // wrist carry the point out before the counter accelerates.
 if(dash||riftFlash>18)release=max(release,ease(tick,3,7));
 else if(hero.atk)release=max(release,ease(tick,3,i?9.f:10.5f));
 V diff=sub(b->anchor[1],b->anchor[0]);diff.y=0;
 V line=unit(diff),side=mul(cross(line,up),b->side);
 // Slide the crossing up each curved edge, under a shared downward
 // impulse. Rotate the steel about that moving contact, not the fist.
 // Both arms fold independently. The point starts to turn away before
 // the hands separate, letting the strong of the guard shed the cut.
 float load=pulseBind(tick,0,2.2f,6);
 V drift=rise(mul(line,-.041f*pressure-.019f*load),-.033f*pressure-.013f*load);
 drift=along(drift,side,-.017f*pressure);
 if(tick>0&&tick<7){
  float slide=pulseBind(tick,0,3,7);
  float station=b->crossing[i];
  V at=bladePoint(p,station);
  float travel=(i?.037f:.016f)*slide/steels[p.kind].length;
  V edge=along(p.axis,side,(i?-.141f:.112f)*load);
  edge=rise(edge,(i?-.074f:-.054f)*load);
  edge=unit(edge);
  p.side=followEdge(p.axis,p.side,edge);
  p.axis=edge;p.normal=cross(p.side,edge);
  p.hand=add(p.hand,sub(at,bladePoint(p,min(.99f,station+travel))));
 }
 p.hand=add(p.hand,add(drift,sub(mob[id].p,b->anchor[i])));
 // The lead initiates the release. The attacker's elbow follows
 // two ticks later. Neither blade pivots on a frozen wrist.
 float amount=i?recoil:lever;
 float riseH=under?(i?.059f:-.112f):outside?(i?-.046f:.036f):(i?-.094f:.102f);
 float sweep=under?.071f:outside?.118f:.065f;
 float lift=under?(i?.34f:-.56f):outside?(i?-.24f:.029f):(i?.11f:.16f);
 float curve=under?.44f:outside?.91f:.64f;
 float turn=under?.16f:outside?.31f:.238f;
 sweep+=shape.sweep;turn+=shape.coil;
 riseH+=(i?-.71f:1.f)*shape.lift;
 curve+=2.35f*shape.sweep;lift+=(i?-1.25f:1.5f)*shape.lift;
 p.hand=along(p.hand,line,(i?.079f:under?.054f:.092f)*amount);
 p.hand=along(p.hand,side,(i?-1.08f:1.f)*sweep*amount);
 p.hand=rise(p.hand,riseH*amount);
 p.torso+=b->side*(i?-.082f*pressure+1.38f*turn*recoil:.059f*pressure-turn*lever);
 p.lean+=i?.055f*pressure-.143f*recoil:-.032f*pressure+(under?.142f:.085f)*lever;
 p.bend+=i?.026f*pressure+.047f*recoil:.058f*pressure+(under?.054f:-.031f)*lever;
 V bent=unit(rise(along(p.axis,side,(i?-1.14f:1.f)*curve*amount),lift*amount));
 V axis=bindArc(bent,out->axis,p.normal,release);
 V rawSide=rollEdge(p,*out,axis,release);
 V normal=cross(rawSide,axis);
 if(dot(normal,normal)<.0001f)normal=along(p.normal,axis,-dot(axis,p.normal));
 if(dot(normal,normal)<.0001f)normal=cross(p.axis,axis);
 normal=unit(normal);
 out->axis=axis;out->normal=normal;out->side=cross(axis,normal);
 // The returning hilt travels around the chest, even after a catch
 // behind the fighter. Straight interpolation would cross the rib cage.
 V root=mob[id].p,src=sub(p.hand,root),dst=sub(out->hand,root);
 float yawShift=wrap(yaw(dst)-yaw(src));
 float radial=hypotf(src.x,src.z)*(1-release)+hypotf(dst.x,dst.z)*release;
 V path=dir(yaw(src)+yawShift*release);
 out->hand=rise(along(root,path,radial),src.y+(dst.y-src.y)*release);
 out->torso=p.torso+wrap(out->torso-p.torso)*release;
 out->lean=p.lean+(out->lean-p.lean)*release;
 out->bend=p.bend+(out->bend-p.bend)*release;
}
