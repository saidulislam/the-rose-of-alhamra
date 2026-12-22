// Hilt frame: x points to the tip, y to the broad face, z to the spine.
V gripPoint(Pose p,float x,float y,float z){
 return along(along(along(p.hand,p.axis,x),p.side,y),p.normal,z);}
// Eight-point inlay on the crossguard and fitted gauntlet.
// Build both sides in the hilt frame so the enamel tracks axial rolls.
static void azulejo(V center,V normal,V axis,V radial,float r,int metal){
 V prev=along(center,axis,r);
 for(int j=1;j<=16;j++){
  float a=j*(TAU/16.f),q=(j&1)?.51f*r:r;
  V next=add(center,add(mul(axis,cosf(a)*q),mul(radial,sinf(a)*q)));
  put(center,normal,metal,255,0,0);put(prev,normal,metal,255,0,0);put(next,normal,metal,255,0,0);
  prev=next;
 }
 tube(center,along(center,normal,r*.11f),r*.32f,r*.24f,0x138284,8);
}
// Swing a neutral guard to the tip without importing the cutting edge's
// roll. The local +Z of each hand runs from the heel through the knuckles.
// With the point upright this is FORWARD. Both thumbs lie toward the guard,
// both palms face inward. Reflect only across the fingers, never the tang.
#include "safagriproll.h"
static Pose gripFrame(Pose p){
 V rightAxis=p.gripRight;
 if(dot(rightAxis,rightAxis)<.5f)return p; // Local mesh inspection.
 V rest=rise(mul(cross(up,rightAxis),.8f),.6f);
 // The shortest rotation is regular through upright and cross-body cuts.
 // On a fully inverted recovery use the horizontal direction as fallback.
 V across=along(rightAxis,add(rest,p.axis),
                -dot(p.axis,rightAxis)/max(.001f,1.f+dot(rest,p.axis)));
 if(state==PLAY){
  float px=dot(p.axis,rightAxis),height=p.axis.y;
  float y=p.hand.y-p.gripNeck.y;
  // Wind both palms on the same tangent as the point crosses
  // the shoulders. The normalisation below bounds the rotation.
  float roll=(.25f*px-.32f*ease(y,-.19f,.11f))*ease(height,-.45f,.55f);
  // Supinate the supporting hand as the raised point clears the brow.
  roll+=.25f*ease(height,.78f,1.f);
  across=along(across,cross(p.axis,across),roll);
  if(p.palmFollow>0){
   // Share a fraction of the actual edge rotation across the two
   // wrists. Use the corrected blade plane after collision solving.
   V tangent=cross(p.axis,across);
   float twist=dot(p.side,unit(tangent));
   across=along(across,tangent,p.palmFollow*twist);
  }
 }
 if(state==STUDY&&portrait>=3){
  float a=((float[]){.28f,0,0,0,.26f,0,.19f})[ch];
  across=add(mul(across,cosf(a)),mul(cross(p.axis,across),sinf(a)));
 }
 if(state==STUDY&&portrait==1){
  // Roll around the grip together as it passes the brow. The wrists
  // support the weight from below with the blade transverse.
  float a=2.20f*ease(guardPhase,1.05f,1.93f);
  across=add(mul(across,cosf(a)),mul(cross(p.axis,across),sinf(a)));
 }
 if(state==FINALE&&cut>=0&&cut<7&&age>=0&&age<211){
  float a=safaRoll[cut][p.kind!=0][age]*.001f;
  if(a!=0.f)across=add(mul(across,cosf(a)),mul(cross(p.axis,across),sinf(a)));
 }
 p.normal=unit(cross(p.axis,across));
 p.side=unit(cross(p.normal,p.axis));
 return p;
}
// Pronate the leading hand as the edge drops below the shoulder and
// retain the pommel from underneath. The blade axis drives the turn,
// letting interrupted cuts and blocked blows settle on the same grip.
static inline float gripDescent(Pose p){
 return state==PLAY&&!p.kind?ease(-p.axis.y,-.19f,.23f)*ease(dot(p.axis,cross(up,p.gripRight)),.20f,.82f):0;
}
static inline Pose handRoll(Pose p,int hand){
 // Set the knuckles on the leading edge of the guard, both thumbs
 // towards the blade. Rotate the entire support frame before elbow IK.
 if(state==STUDY&&!portrait){
  float a=hand?.96f:.64f;
  a*=1.f-.42f*ease(p.axis.y,.25f,.84f);
  p.side=unit(add(mul(p.side,cosf(a)),mul(p.normal,sinf(a))));
  p.normal=cross(p.axis,p.side);
 }
 float drop=gripDescent(p);
 if(drop>0){
  float a=drop*(hand?-.55f:.36f);
  V side=along(p.side,p.normal,a);
  p.side=unit(side);p.normal=cross(p.axis,p.side);
 }
 return p;
}
static float gripStation(int hand){return hand?.029f:(state==STUDY&&!portrait?-.091f:-.133f);}
static V gripHull(Pose p,int hand){
 return gripPoint(handRoll(gripFrame(p),hand),gripStation(hand),hand?.017f:-.017f,0);
}
static inline V rolledKnuckle(Pose rolled,int hand){
 return gripPoint(rolled,gripStation(hand),hand?.049f:-.049f,.012f);
}
static V gripKnuckle(Pose handFrame,int hand){
 return rolledKnuckle(handRoll(handFrame,hand),hand);
}
// The web stays fixed. Radial deviation changes at the heel instead of
// levering the whole fist against the wrist as the blade rises.
static V armRoot(V,V,V);
static V armJoint(V,V,V,V,V,V,float);
static V gripHeel(Pose p,int hand){
 V knuckle=rolledKnuckle(p,hand);
 float lift=ease(p.axis.y,.28f,1.f);
 float sign=hand?1.f:-1.f;
 V heel=gripPoint(p,gripStation(hand)-.056f+.027f*lift,.073f*sign,-.011f-.039f*lift);
 if(state==FREE||dot(p.gripRight,p.gripRight)<.5f)return heel;
 // Predict the direction of the radius from the shoulder socket, before
 // the final elbow swivel. The palm can hinge around its contact web.
 V socket=along(rise(p.gripNeck,-.097f),p.gripRight,.192f*sign);
 V line=sub(heel,socket);
 float reach=len(line);
 V towards=mul(line,1.f/max(.001f,reach));
 V pole=rise(mul(p.gripRight,.63f*sign),-.93f);
 V swivel=along(pole,towards,-dot(pole,towards));
 float flex=1.f-ease(reach,.19f,.77f);
 V radius=unit(sub(mul(towards,.99f-.61f*flex),mul(swivel,.94f*flex)));
 V relaxed=unit(sub(knuckle,heel));
 // In a reverse cut the wrist passes level with the knuckles. Ease
 // the extension bias out rather than bending the wrist back on itself.
 float returning=1.f-ease(dot(radius,p.axis),-.55f,.06f);
 V aim=between(relaxed,radius,.83f+.10f*returning);
 // Keep the web forward of the wrist and the carpus clear of the wrap.
 // Limit excursion about the knuckles even at the bottom of a cut.
 float side=clamp(-sign*dot(aim,p.side),.084f,.63f);
 float axial=clamp(dot(aim,p.axis),.08f-.43f*returning,.95f);
 float across=clamp(dot(aim,p.normal),.08f+.08f*returning,.94f);
 if(state==PLAY){
  // A cross-body return can place the forearm on the far side
  // of the neutral palm. Estimate the elbow only on that approach.
  float away=dot(aim,p.normal);
  float strain=1.f-ease(away,-.09f,.29f);
  if(strain>0){
   V front=cross(up,p.gripRight);
   V mid=armRoot(socket,heel,front);
   V elbow=armJoint(mid,heel,mul(p.gripRight,sign),front,mul(p.side,sign),relaxed,ease(heel.y-p.gripNeck.y,-.4f,.08f));
   aim=between(aim,unit(sub(heel,elbow)),.48f*strain);
  }
  side=clamp(-sign*dot(aim,p.side),.095f,.77f);
  axial=clamp(dot(aim,p.axis)-.095f,-.48f,.95f);
  // Forward flexion about the heel needs room along the tang.
  // Keep a positive dorsal reference as the axial offset crosses zero.
  float pad=ease(fabsf(axial),.02f,.29f);
  across=clamp(dot(aim,p.normal),.012f-.235f*pad,.94f);
 }
 float scale=.065f/sqrtf(side*side+axial*axial+across*across);
 V result=gripPoint(p,gripStation(hand)-min(.063f,scale*axial),
   sign*(.049f+clamp(scale*side,.006f,state==PLAY?.052f:.043f)),.012f-clamp(scale*across,state==PLAY?-.015f:.006f,.061f));
 // One correction along the ulna after the first IK estimate. Keep
 // the heel outside the braid and the socket-to-knuckle web intact.
 float follow=state==FINALE?.35f:gripDescent(p);
 if(follow>0){
  V forward=cross(up,p.gripRight);
  V root=armRoot(socket,result,forward);
  V tangent=unit(sub(knuckle,result));
  V joint=armJoint(root,result,mul(p.gripRight,sign),forward,mul(p.side,sign),tangent,ease(result.y-p.gripNeck.y,-.4f,.08f));
  V target=along(knuckle,unit(sub(joint,knuckle)),.065f);
  if(state==FINALE){
   float d=dot(sub(target,knuckle),p.normal);
   target=along(target,p.normal,-max(0.f,d+.003f));
  }
  target=along(target,p.side,sign*max(0.f,.055f-sign*dot(sub(target,p.hand),p.side)));
  result=between(result,target,follow*.94f);
 }
 if(state==STUDY&&!p.kind){
  V bind=gripPoint(p,gripStation(hand)-.032f,sign*.066f,-.045f);
  result=between(bind,result,.85f);
 }
 return result;
}
static V gripWrist(Pose p,int hand){
 return gripHeel(handRoll(gripFrame(p),hand),hand);
}
// Fingers use a loft around the handle, with the inside of each fold
// tangent to the braid even in the coarse mesh. Keeping the thumb on the
// opposing arc leaves a gap at the pads instead of overlapping two tubes.
// The pad seam is on the thumb side of the grip. Project onto its
// tangent in each hand instead of the old, symmetric z=0 plane.
#define PAD_ARC .39f
typedef struct {float mirror,minGap,contact[5],lo[5],hi[5],thumbZ,fingerZ;int edges;} GloveCheck;
static void gloveCheckEdge(GloveCheck *g,int j,V a,V b){
 // a,b are local (blade axis, side, spine). Project the entire edge onto
 // the cross section, not just its endpoints. Each face spans < PI radians.
 float dy=b.y-a.y,dz=b.z-a.z;
 float u=clamp(-(a.y*dy+a.z*dz)/(dy*dy+dz*dz+1e-14f),0.f,1.f);
 float gap=hypotf(a.y+u*dy,a.z+u*dz)-.0219f;
 g->minGap=min(g->minGap,gap);g->contact[j]=min(g->contact[j],gap);
 g->lo[j]=min(g->lo[j],a.x);g->hi[j]=max(g->hi[j],a.x);
 // Evaluate the opposing tips on the far half only. The thumb base
 // and the back of the hand intentionally share the near half.
 float y=g->mirror*a.y;
 if(y<0){
  float h=cosf(PAD_ARC)*a.z-sinf(PAD_ARC)*y;
  if(j==4)g->thumbZ=max(g->thumbZ,h);else g->fingerZ=min(g->fingerZ,h);
 }
 g->edges++;
}
// Cache the fully curled rest sections. Pressure changes each digit's
// angular travel around the tang and compresses only the outer hide.
typedef struct {V pt[12][8],norm[12][8],press[12][8];int tone[12][8],baked;} WrapPatch;
static float gripForce(int hand,int id){
 if(state==STUDY&&portrait){
  float raise=ease(guardPhase,.06f,1.77f);
  float brace=pulse(guardPhase,.82f,1.48f,1.99f);
  return clamp(.14f+.34f*raise+.31f*brace+.52f*settleHands,0,1);
 }
 if(state==STUDY)return hero.atk?.88f:.22f;
 if(state==FINALE){
  float t=age+(hand?0:-2);
  float bind=cut==7?0:pulse(t-firstBind(),-9,1,13);
  if(cut==3||cut==6)bind+=pulse(t,32,42,53);
  if(cut==6)bind+=pulse(t,56,64,72);
  return clamp(.12f+.88f*max(bind,pulse(t,cuts[cut].hit-17,cuts[cut].hit-1,cuts[cut].hit+22)),0,1);
 }
 if(state==PLAY){
  // Never squeeze the whole cast on global hit-stop. A missed cut
  // still needs purchase, but only the two bound hilts take the shock.
  const Actor *fighter=&mob[id];
  float t=frame-lockedSteel.begin-(hand?0:2);
  float bind=lockedSteel.id&&(!id||id==lockedSteel.id)?pulse(t,-1,3,15):0;
  float drive=.19f;
  if(!id&&hero.atk)
   drive+=.75f*pulse(swingTime(),.04f,hand?.37f:.45f,hand?.87f:.98f);
  else if(id&&fighter->atk)
   drive+=.69f*pulse(fighter->atk,0,hand?12:10,22);
  if(!id&&guard)drive=max(drive,.64f);
  float shock=pulse(fighter->hurt,0,id?9:13,id?13:17);
  return max(drive,.19f+.81f*max(bind,.68f*shock));
 }
 return .23f;
}
// Offline checks use the hero or the chapter leader.
static float graspLoad(int hand,int kind){return gripForce(hand,kind!=0);}
#include "hmwrap.h"
static _Thread_local WrapPatch gloveCache[3][2][5];
static void loadedFingers(Pose p,int hand,int lod,GloveCheck *check,float pressure){
 int steps=lod==2?11:lod==1?7:4,sides=lod?8:4;
 float sign=hand?1.f:-1.f,t=gripStation(hand);

 loop(j,5){
  WrapPatch *cache=&gloveCache[lod][hand][j];
  int thumb=j==4;
  // The ring and little finger secure the weapon before the index
  // settles. The lower hand keeps its purchase longer in recovery.
  float load=lod?ease(pressure,((float[]){0,.03f,.095f,.14f,.18f})[j],
                       ((float[]){.65f,.73f,.82f,.94f,1})[j]):1;
  // The pommel hand steers the return. Keep purchase through the
  // recovery, even after the upper hand has relaxed its grip.
  int hook=!hand&&j==3;
  float loosen=(1.f-load)*(hand?1.f:.21f);
  // Cache in palm coordinates. The tang station changes between menus and combat.
  float s=((float[]){-.0362f,-.0148f,.0087f,.0334f,.015f})[j];
  float halfWidth=((float[]){.00945f,.01105f,.0116f,.0114f,.01465f})[j];
  // A sloped knuckle line and progressively staggered contact pads.
  // The little finger closes less far around the braid than the middle.
  float begin=((float[]){.50f,.405f,.346f,.31f,-.295f})[j];
  float end=((float[]){2.951f,3.050f,3.106f,3.133f,-3.134f})[j];
  // The supporting index sits ahead of the knuckle fan. Let it
  // lift off the web and hook back across the middle finger's line.
  if(hook){begin=.37f;end=3.129f;}
  if(!hand&&thumb)end=-3.137f;
  // Carry the opposing pads to the seam before the terminal cap.
  int pinch=hook||(!hand&&thumb);
  // Four staggered bends come around the outside of the shaft.
  // The shorter, opposing thumb meets the side of the index finger.
  end+=PAD_ARC*(thumb||j==3?1.f:j==2?.98f:j==1?.91f:.78f);
  float intervals=lod?steps-(pinch?.86f:.65f):steps;
  float delta=(end-begin)/intervals;
  // Chord sagitta correction keeps all triangles outside the hilt.
  float liner=.02212f/cosf(.5f*delta);
  V oldPoint[8],oldN[8];
  for(int i=0;i<=steps;i++){
   float f=min(1.f,i/intervals),a=begin+(end-begin)*f;
   V point[8],norm[8];
   // Unwind each joint about the tang. A monotone decrease in angle
   // between successive sections preserves the liner clearance. Let the
   // pad lift beyond the final contact patch, as the tip follows through.
   float apart=ease(f,.19f,.98f)*loosen;
   float angle=apart*((float[]){-.068f,-.026f,-.012f,-.014f,.008f})[j]*sign;
   float ca=angle?cosf(angle):1.f,sa=angle?sinf(angle):0.f;
   float freeTip=loosen*ease(f,.61f,.96f)*(thumb?.0015f:j==3?.0024f:.0015f);
   float pullY=0,pullZ=0;
   if(freeTip){pullY=freeTip*sign*cosf(a+sign*angle);pullZ=freeTip*sinf(a+sign*angle);}
   if(!cache->baked){
   float y=sign*cosf(a),z=sinf(a);
   // A narrow crease separates each joint from the following pad.
   // PIP and DIP crowns form staggered ridges across a gripping hand.
   // Mirror across the hilt, keeping both thumb pads on the index
   // side of the fist. Advance the thumb as it folds toward the seam.
   float travel=ease(f,.23f,.95f);
   float x=s+(thumb?.014f*sinf(f*PI*.76f)+.0105f*travel:((float[]){.0031f,.0018f,.0014f,.0017f})[j]*travel);
   if(hook)x+=.0065f*pulse(f,0.f,.23f,.56f);
   float pip=hook?.408f:thumb?.49f:((float[]){.404f,.414f,.462f,.524f})[j];
   float dip=thumb?.82f:pip+.285f;
   float prox=pulse(f,pip-.17f,pip,pip+.16f);
   float distal=pulse(f,dip-.14f,dip,dip+.14f);
   float bridge=pulse(f,pip+.035f,pip+.15f,dip-.015f);
   float crown=pulse(f,.03f,.19f,.31f);
   float fold=1+.16f*prox+.09f*distal-.033f*bridge+.08f*crown;
   float height=((float[]){.0096f,.0113f,.0118f,.0119f,.0165f})[j];
   // A glove ends in a broad, rounded boxing seam. A zero radius
   // point made every tip look like a claw. Carry a small flat through
   // the cap and close the end with a tangent-facing fan below.
   float tip=i==steps?.50f:i==steps-1?.92f:1.f;
   float h=height*(1.02f-.22f*f)*fold;
   // The first phalanx glides from the MCP toward the wrap before
   // the PIP turns under. The saddle sits lower than the dorsal fan.
   float lift=(thumb?.014f:((float[]){.0095f,.0114f,.0123f,.0109f})[j])*(1-ease(f,0,.346f));
   if(hook)lift+=.004f*pulse(f,0.f,.23f,.40f);
   // Let the dorsal surface break over the first joint. The
   // straight middle pad seats against the braid and curls at the DIP.
   float block=thumb?.0018f*pulse(f,.12f,.38f,.57f):.0023f*pulse(f,.15f,pip,.59f);
   float skin=liner+lift+.00055f*ease(f,.77f,1);
   // Sample the artist-modelled finger section along the bone. Blend
   // in glove thickness and pin the inner pad against the leather wrap.
   // Stored data is hundredths of a mm, indexed from dorsal to radial.
   float slice=f*10;int lo=min(9,(int)slice);
   float profile[8];
   loop(z0,8){
    const unsigned short (*ring)[8]=handProfiles[j];
    profile[z0]=.00001f*(ring[lo][z0]+(ring[lo+1][z0]-ring[lo][z0])*(slice-lo));
   }
   float center=skin+h;
   float squeeze=(thumb?.0032f:.0026f)*tip*(.32f+.68f*crown+.24f*prox);
   float breadth=halfWidth*tip*(1.f+.052f*prox+.036f*distal-(thumb?.112f:.071f)*travel);
   if(hook)breadth*=1.f+.155f*pulse(f,0.f,.26f,.53f);
   float raised=.47f*(f<pip?-prox:prox)+.265f*(f<dip?-distal:distal);
   loop(k,sides){
    static const float circle[]={1,.70710678f,0,-.70710678f,-1,-.70710678f,0,.70710678f};
    int sector=sides==4?k*2:k;
    float cs=circle[sector],sn=circle[(sector+6)%8];
    // Keep the compression side of the hilt exact even under load.
    float hide=.00320f;
    float pad=(profile[4]+hide)*tip;
    float leather=(profile[sector]+hide)*tip;
    float fit=max(0.f,pad+cs*leather);
    // Flatten the dorsal phalanges between the rounded joint caps.
    // Their facets form a compact fist rather than concentric hoops.
    float plane=pulse(f,pip-.31f,pip-.17f,pip-.025f);
    float r=skin+.68f*fit+.32f*(center-skin+cs*h*tip)+h*(1-tip)*.68f;
    // A firmer joint capsule over both interphalangeal joints.
    // The glove lies flatter across the straight dorsal phalanges.
    r+=max(0.f,cs)*(.0042f*prox+.0027f*distal+.0016f*crown-.0011f*bridge-.0016f*plane);
    float contour=(thumb?1.08f:.920f)*(.88f*breadth+.12f*min(breadth,leather));
    // A glove has flatter, fuller flanks where adjacent phalanges meet.
    // Keep the axial extrema, radiusing only the shoulders of the pad.
    if(sn&&cs)contour*=thumb?1.147f:1.268f;
    // Under load the leather spreads across the first two joints.
    // Hold the inner contact and side edges fixed.
    if(!thumb&&cs>0){
     float roll=pulse(f,.01f,.31f,.77f);
     r+=roll*(sn?.0024f:-.0008f);
    }
    // Smooth the dorsal pad transition and fill the thumb pad in
    // opposition. The liner and axial width stay fixed.
    if(cs>0){
     float thumbPad=thumb?pulse(f,.26f,.62f,1.f):0;
     r+=cs*(.0027f*thumbPad-.0018f*prox+.0016f*bridge+.0013f*plane+block);
    }
    cache->pt[i][k]=v(x+contour*sn,r*y,r*z);
    // The displacement is zero on the inside edge even at full pressure.
    float press=squeeze*.5f*(1+cs);
    cache->press[i][k]=v(0,press*y,press*z);
    float cap=(ease(f,.82f,1.f)*2.4f+raised*max(0.f,cs))*(thumb?-1.f:1.f);
    float slope=.43f*(profile[(sector+1)%8]-profile[(sector+7)%8])/(profile[sector]+hide);
    float ny=cs+sn*slope;
    if(!thumb&&cs>0&&sn)ny+=.26f;
    cache->norm[i][k]=unit(v(sn-cs*slope,ny*y-sign*z*cap,ny*z+y*sign*cap));
    // Burnished ridges fade into the darker inter-digital folds.
    // Use a single continuous hide treatment, graded over vertices.
    float ridge=max(cs,0.f);
    float wear=prox+.42f*distal+.23f*crown-.18f*bridge;
    // Flexion creases remain under the knuckles. The exposed index
    // catches more light than the tucked little finger.
    float crease=pulse(f,pip-.165f,pip-.075f,pip)+pulse(f,dip-.127f,dip-.072f,dip);
    float light=.58f+.40f*ridge+.24f*ridge*wear+.09f*fabsf(cs);
    light*=.955f+.023f*j-.174f*crease-.080f*(1-ridge)*bridge;
    // Creases deepen on the inside of the grip. Keep the facing
    // crown continuous and bias the scuffed leather towards the tan
    // of the finger seams. The contact surface stays unchanged.
    float flank=sn*sn;
    light*=1.f-.22f*flank*(1.f-.29f*prox)+.06f*ridge*wear;
    // Broad saddle leather catches the light along the exposed plane
    // of the index and thumb. The curled ends disappear in the braid.
    // Cache this directional patina at every LOD, even on distant guards.
    light*=1.f+.17f*ridge+.08f*max(sn,0.f)-.20f*ease(f,.62f,1.f);
    if(i==steps)light=.64f+.09f*ridge;
    light*=.97f-.13f*flank+.085f*ridge;
    if(!thumb){
     float welt=pulse(f,pip-.15f,pip,pip+.14f);
     light*=.86f+.16f*welt+.08f*distal-.12f*crease+.16f*flank;
    }
    cache->tone[i][k]=((int)min(253.f,129*light)<<16)|((int)(80*light)<<8)|(int)(54*light);
   }
   }
   loop(k,sides){
    V x=cache->pt[i][k],n=cache->norm[i][k];
    if(lod){
     x=along(x,cache->press[i][k],-load);
     float y=x.y*ca-x.z*sa,z=x.z*ca+x.y*sa;
     x=v(x.x+(thumb?.004f*apart:0),y+pullY,z+pullZ);
     n=v(n.x,n.y*ca-n.z*sa,n.z*ca+n.y*sa);
    }
    point[k]=gripPoint(p,t+x.x,x.y,x.z);
    norm[k]=add(mul(p.axis,n.x),add(mul(p.side,n.y),mul(p.normal,n.z)));
   }
   if(!i&&thumb&&!check){
    V n=unit(add(mul(p.side,-sinf(a)*sign),mul(p.normal,cosf(a))));
    for(int h=1;h+1<sides;h++){
     put(point[0],n,0x704631,234,0,0);
     put(point[h+1],n,0x704631,234,.5f,1);
     put(point[h],n,0x704631,234,1,0);
    }
   }
   if(i)loop(k,sides){
    int q=(k+1)%sides;
    V a0=oldPoint[k],a1=oldPoint[q],b0=point[k],b1=point[q];
    if(check){
     gloveCheckEdge(check,j,a0,b0);gloveCheckEdge(check,j,a1,b0);
     gloveCheckEdge(check,j,b0,b1);gloveCheckEdge(check,j,a0,a1);
     continue;
    }
    if(!lod&&dot(add(norm[k],norm[q]),sub(eye,b0))<-.1f)continue;
    float l=(float)k/sides,r=(float)(k+1)/sides;
    float g=(i-1)/intervals,h=f;
    int *c=cache->tone[i-1], *d=cache->tone[i];
    put(a0,oldN[k],c[k],234,l,g);put(a1,oldN[q],c[q],234,r,g);put(b0,norm[k],d[k],234,l,h);
    put(a1,oldN[q],c[q],234,r,g);put(b1,norm[q],d[q],234,r,h);put(b0,norm[k],d[k],234,l,h);
   }
   if(i==steps){
    // A convex polygon seated on the terminal plane. The smallest
    // radius chord is the pad edge already tested by gloveCheckEdge.
    V endNormal=unit(add(mul(p.side,-sinf(a)*sign),mul(p.normal,cosf(a))));
    if(thumb)endNormal=mul(endNormal,-1);
    for(int k=1;k+1<sides;k++){
     if(check){gloveCheckEdge(check,j,point[0],point[k+1]);continue;}
     int dye=cache->tone[i][0];
     put(point[0],endNormal,dye,234,.5f,1);
     put(point[k],endNormal,dye,234,.4f,1);
     put(point[k+1],endNormal,dye,234,.6f,1);
    }
   }
   loop(k,sides){oldPoint[k]=point[k];oldN[k]=norm[k];}
  }
  cache->baked=1;
 }
}
static void leatherFingers(Pose p,int hand,int lod,GloveCheck *check){
 loadedFingers(p,hand,lod,check,graspLoad(hand,p.kind));
}
static int gloveSweep(float load,int verbose){
 Pose p={.hand=zero,.axis=v(1,0,0),.side=v(0,1,0),.normal=v(0,0,1)};
 int failures=0,total=0;
 loop(lod,3)loop(hand,2){
  GloveCheck g={.mirror=hand?1.f:-1.f,.minGap=1,.thumbZ=-1,.fingerZ=1};
  loop(j,5){g.lo[j]=g.contact[j]=1;g.hi[j]=-1;}
  loadedFingers(p,hand,lod,&g,load);
  float spacing=1,largest=0;
  loop(j,5){
   largest=max(largest,g.contact[j]);
   if(j>0&&j<4)spacing=min(spacing,g.lo[j]-g.hi[j-1]);
   if(g.lo[j]<-.235f||g.hi[j]>.085f)failures++;
  }
  // Average opposite sides of each ring to recover its centreline.
  WrapPatch *th=&gloveCache[lod][hand][4];
  int last=lod==2?11:lod==1?7:4,opp=lod?4:2;
  float base=.5f*(th->pt[0][0].x+th->pt[0][opp].x);
  float advance=th->pt[last][0].x-base;
  if(advance<.018f||gripStation(hand)+th->pt[last][0].x<g.lo[3]||gripStation(hand)+th->pt[last][0].x>g.hi[3])failures++;
  float opposed=g.fingerZ-g.thumbZ; if(opposed>.003f)failures++;
  if(!(g.minGap>=0&&largest<.001f&&spacing>0&&opposed>0&&g.edges>0))failures++;
  if(verbose||failures)printf("Glove LOD %d hand %d: min braid clearance %.3f mm, largest pad gap %.3f mm, finger gap %.3f mm, thumb gap %.3f mm\n",lod,hand,g.minGap*1000,largest*1000,spacing*1000,opposed*1000);
  total+=g.edges;
 }
 if(verbose)printf("Glove fit: %d projected edges, %d failures\n",total,failures);
 return failures;
}
// Reuse a warm cache across the Dawn study and the ordinary guard.
// Every end of every finger must travel by the same amount as the palm.
static int testGripStation(void){
 int oldState=state,oldPortrait=portrait,failed=0;
 float start[3][2][5][2];
 Pose p={.hand=zero,.axis=v(1,0,0),.side=v(0,1,0),.normal=v(0,0,1)};
 for(int visit=0;visit<3;visit++){
  state=visit==1?STUDY:PLAY;portrait=0;
  loop(lod,3)loop(hand,2){
   GloveCheck g={.mirror=hand?1.f:-1.f,.minGap=1,.thumbZ=-1,.fingerZ=1};
   loop(j,5){g.lo[j]=g.contact[j]=1;g.hi[j]=-1;}
   loadedFingers(p,hand,lod,&g,.22f);
   loop(j,5)loop(k,2){
    float x=(k?g.hi[j]:g.lo[j])-gripStation(hand);
    if(!visit)start[lod][hand][j][k]=x;
    else if(fabsf(x-start[lod][hand][j][k])>.000001f)failed++;
   }
  }
 }
 state=oldState;portrait=oldPortrait;
 printf("Grip station round trip: 120 bounds, %d failures\n",failed);
 return failed;
}
int testGlove(void){
 int fail=gloveSweep(.22f,1)+testGripStation();
 for(int j=0;j<=10;j++)fail+=gloveSweep(j*.10f,0);
 printf("Pressure sweep (0 to 100 percent): %d failures\n",fail);
 return fail;
}
#include "palms.h"
