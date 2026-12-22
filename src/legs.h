#include "courtstride.h"
// World-space thigh segments, populated before rendering a fighter.
static V bootPos[N+1][2],bootDir[N+1][2];
static V knees[N+1][2], sockets[N+1][2];
static _Thread_local int hemSamples,hemProblems;
static _Thread_local float deepestHem;
static V hemCheck(int id,V p){
 if(!testing)return p;
 // Measure the actual deformed panel vertices against the moving thigh.
 loop(j,2){
  V root=sockets[id][j],edge=sub(knees[id][j],root);
  float t=clamp(dot(sub(p,root),edge)/max(.001f,dot(edge,edge)),0,1);
  V d=sub(p,along(root,edge,t));
  float radius=.120f-.009f*ease(t,.40f,.95f);
  hemSamples++;
  if(dot(d,d)<radius*radius){hemProblems++;deepestHem=max(deepestHem,radius-len(d));}
 }
 return p;
}
// Rotate about the ball, in the same splayed frame as the shoe loft.
// The hinge is 14 cm forward and 92 mm below the ankle at rest.
// Solve this BEFORE the knee, so raising the heel cannot shorten the shin.
static V pushOff(V ankle,V toe,V across,float side,float angle){
 V axis=unit(along(toe,across,.14f*side));
 float c=cosf(angle),s=sinf(angle);
 return along(rise(ankle,.139f*s-.092f*(1-c)),axis,.139f*(1-c)+.092f*s);
}
// One loft runs from the hip, around a shared patella loop, to the heel.
// Adjacent rings share vertices even in a deep crouch.
static void limbBand(V a,V b,V c,V d,V n,V m,V u,V v1,int tint,int tex,float l,float h,float bottom,float topUV){
 put(a,n,tint,tex,l,bottom);put(b,m,tint,tex,h,bottom);put(c,u,tint,tex,h,topUV);
 put(a,n,tint,tex,l,bottom);put(c,u,tint,tex,h,topUV);put(d,v1,tint,tex,l,topUV);
}
static int skipLegMesh;
// Keep the ground solver synchronous. The triangle work can overlap
// the two costume workers after all body and hand targets are fixed.
typedef struct {int id;V root,knee,foot,toe,rt;float sign;int metal,gold,low;} LegDraw;
static LegDraw pairLegs[2*(N+1)];
static int deferLegs,legCount;
static void shapeLeg(int id,V root,V knee,V foot,V toe,V rt,float sign,int metal,int gold){
 V across=unit(cross(toe,up)),soleUp=cross(across,toe);
 // On a long lunge the rear leg settles through the ball of the foot.
 // Keep the ankle target intact. Ease the lower shaft and boot toward
 // the support plane as the shin reaches horizontal.
 float gap=foot.y+.139f*toe.y-.092f*soleUp.y-.003f;
 float settle=ease(-toe.y,.13f,.27f)*(1-ease(knee.y-foot.y,.145f,.29f));
 if(state==FINALE&&cut==7&&settle>0){
  float land=settle*(1-ease(gap,.047f,.085f));
  foot.y-=land*clamp(gap,0.f,.047f);
  // Rock the trailing boot around its loaded ball. The leather above
  // the heel follows this turn, while the toe pad stays on the floor.
  V pivot=along(along(foot,toe,.139f),soleUp,-.092f);
  // Ankle pitch is limited by the shin rather than a fixed extra
  // rotation. Ease the rear leg into the load without a broken line.
  V shinDir=unit(sub(knee,foot));
  float swing=land*clamp(.64f*dot(shinDir,toe)-.06f,.0f,.28f);
  toe=along(mul(toe,cosf(swing)),soleUp,-sinf(swing));
  soleUp=cross(across,toe);
  foot=along(along(pivot,toe,-.139f),soleUp,.092f);
  gap=pivot.y-.003f;
 }
 const TirazForm *form=tirazForm(id);
 int near=(!id&&state==TITLE)||state==STUDY||state==FINALE;
 int sections=state==FINALE?10:near?20:state==PLAY&&id>1&&count>=3?6:id?8:10;
 int model=(int)(form-courtForms);
 // During a close shot cull only if even a padded capsule is outside
 // one clip plane. Transform its endpoints through the live fall frame.
 if(state==FINALE){
  FallFrame ff=folds[id];
  V points[]={root,knee,foot,along(foot,toe,.23f)};
  int reject=15;
  loop(q,4){
   V d=points[q];
   if(ff.weight>0)d=add(rise(ff.origin,ff.height),rolled(sub(d,rise(ff.origin,.9f)),ff));
   d=sub(d,eye);
   float z=dot(d,view),x=dot(d,right)*lens*.5625f,y=dot(d,top)*lens;
   int outer=(x>z+.47f)|((x< -z-.47f)<<1)|((y>z+.65f)<<2)|((y< -z-.65f)<<3);
   reject&=outer;
  }
  if(reject)return;
 }
 const StrideSection *shape=strides[model];
 const int lod[]={0,1,2,4,6,8,9,10,11,12,15};
 int coarse=id&&!near;int rings=coarse?11:16;
 V prev[16],pn[16],current[16],normals[16];
 V axis1=unit(sub(root,knee)),axis2=unit(sub(knee,foot));
 float sn=sinf(TAU/sections),cs=cosf(TAU/sections),x=0,z=1;
 V collar[21],collarN[21];
 V centers[16],fronts[16],sides[16];
 loop(j,rings){
  const StrideSection *s=shape+(coarse?lod[j]:j);float f=.001f*s->along;
  V center=f<1?between(root,knee,f):between(knee,foot,f-1);
  V axis=unit(between(axis1,axis2,ease(f,.80f,1.19f)));
  // Dorsiflexion around the ankle, easing out of the shin plane
  // and into the sole frame. This also carries toe-out into the vamp.
  float ankle=ease(f,1.58f,2.06f);
  axis=unit(between(axis,soleUp,ankle));
  fronts[j]=unit(cross(axis,between(rt,across,ankle)));sides[j]=cross(fronts[j],axis);
  centers[j]=along(along(center,fronts[j],.001f*s->forward),sides[j],.001f*s->lateral*sign);
 }
 float flexion=ease(1-dot(axis1,axis2),.02f,1.52f);
 V hiFront=unit(cross(axis1,rt)),loFront=unit(cross(axis2,rt));
 LimbRig rig={{cross(hiFront,axis1),mul(axis1,-1),hiFront},
  {cross(loFront,axis2),mul(axis2,-1),loFront},knee,flexion};
 // Follow-through at the ankle compresses the instep and tensions
 // the heel cords. Distribute dorsiflexion up the shaft.
 float bend=clamp(dot(axis2,toe),-.58f,.91f);
 float advance=max(bend,0.f);
 float longBone=len(sub(knee,root)),shortBone=len(sub(foot,knee));
 // Follow the knee pole relative to the splayed foot. This signed
 // projection fades on extension, where the bend plane is undefined.
 const NasimFit *fit=nasimFor(form);
 float swing=dot(sub(axis2,axis1),across);
 NasimRoll tibia=nasimRoll(clamp(swing,-.52f,.52f)*fit->shinRoll);
 float support=1-ease(gap,.007f,.095f);
 float push=support*ease(advance-.55f*toe.y,.08f,.78f);
 NasimLeg control[16];
 loop(j,rings){
  float f=.001f*shape[coarse?lod[j]:j].along;
  control[j]=nasimLeg(fit,f,sign,flexion,support,push,longBone,shortBone,tibia);
 }
 for(int i=0;i<=sections;i++){
  if(i==sections){x=0;z=1;}
  GreaveCut greave=greaveAt(model,sign*x,z);
  for(int j=0;j<rings;j++){
   int idx=coarse?lod[j]:j;
   const StrideSection *s=shape+idx;float f=.001f*s->along;
   V front=fronts[j],side=sides[j],ctr=centers[j];
   float span=.001f*s->breadth,depth=.001f*s->radius;
   // Flare below the outer thigh, narrow above the patella. Keep the
   // fitted trouser within the clearance of the split riding coat.
   float inner=-sign*x;
   float head=reliefArm(f-.86f-.04f*inner,.231f);
   float plate=reliefArm(f-1.26f,.56f);
   float crest=max(0.f,z);crest*=crest;crest*=crest;
   float muscle=reliefArm(f-1.38f-.058f*inner,.34f);
   span+=.001f*(form->knee*head+form->calf*muscle)
        -.009f*reliefArm(f-.69f,.31f)+.003f*inner*head;
   depth+=.001f*form->tibia*plate*crest-.008f*reliefArm(f-.67f,.28f)
        +.004f*head*crest+.001f*form->calf*muscle*max(0.f,-z);
   NasimLeg joint=control[j];
   float correction=0.f,slope=0.f;
   float medial=max(0.f,.71f*inner+.70f*z);
   float lateral=max(0.f,-.88f*inner+.47f*z);
   float posterior=max(0.f,-z);
   nasimPress(joint.inner,medial*medial,&correction,&slope);
   nasimPress(joint.outer,lateral*lateral,&correction,&slope);
   nasimPress(joint.back,.45f*x*x-posterior*posterior,&correction,&slope);
   nasimPress(joint.calf,posterior*(.84f+.46f*inner),&correction,&slope);
   // Twill spirals toward the inside on the compressed leg.
   float twist=relief(f-.72f,.47f)*flexion;
   float clothBias=.004f*twist*x*sign*z;
   float bevel=.001f*greave.bevel*plate;
   span+=correction+clothBias+bevel;
   depth+=correction-clothBias;
   V radial=add(mul(front,z*span/depth),mul(side,x));
   // The trouser cloth bunches behind the bent knee. It stretches over
   // the leading patella and crosses the boot in a diagonal fold.
   float sweep=idx&1?x*z*2:x*x-z*z;
   float wrinkle=idx>1&&idx<=5?(.0028f+.002f*flexion)*sweep:0;
   float shin=max(0.f,z);shin*=shin;shin*=shin;
   if(idx==4||idx==5)ctr=along(ctr,axis1,(.009f*x+.004f*z+.0006f*greave.gather)*(idx==4?-1:1));
   // Pointed knee guard dips behind the joint and separates at the
   // instep. The raised ridge carries onto the calf plate.
   if(idx==8||idx==9)ctr=along(ctr,axis2,.001f*greave.rise);
   if(idx==10||idx==11)ctr=along(ctr,axis2,-.017f*shin+.009f*inner);
   if(idx==12||idx==13)ctr=along(ctr,axis2,-.007f*x*sign);
   if(idx>=13){
    float turn=ease(f,1.71f,1.97f);
    V ankle=along(along(foot,soleUp,(2-f)*shortBone),toe,-.005f);
    ctr=between(ctr,ankle,turn);
   }
   if(idx>5&&idx<9&&z<0)wrinkle+=.013f*z*flexion;
   V p=along(along(ctr,side,(span+wrinkle)*x),front,(depth+wrinkle)*z);
   // Twin calf heads sit behind the tibia, with the medial belly
   // reaching lower. Let the tendon narrow above the boot counter.
   if(idx>=10){
    p=along(p,front,bevel*max(z,0.f));
    radial=unit(along(radial,side,.36f*plate*z*z*x));
    float medial=-x*sign,back=max(-z,0.f);
    float calf=pulse(f,1.17f,1.38f+.082f*medial,1.76f);
    p=along(p,front,.006f*shin*(1-ease(f,1.6f,1.9f))-.005f*calf*back*back);
    p=along(p,side,-sign*.004f*calf);
    // Thin the quarter where it meets the lower calf. Fade into the
    // original boot opening before the shared seam at the ankle.
    float ankle=pulse(f,1.43f,1.79f,1.99f);
    p=along(p,side,-.0074f*ankle*x);
    p=along(p,front,-.005f*ankle*z);
    // Outside ankle sits lower than the medial one, with a slim
    // Achilles recess on either side of the heel counter.
    float bone=relief(f-(1.91f+.038f*sign*x),.083f);
    float seam=relief(f-1.81f-.056f*x*sign,.063f);
    float crease=relief(f-1.883f-.037f*x*sign,.063f);
    float pinch=advance*max(z,0.f);
    float gather=(.003f+.006f*pinch)*(seam-crease);
    p=along(p,side,x*(.0054f*bone-.004f*back*relief(f-1.78f,.19f)+gather));
    p=along(p,front,z*gather+.012f*advance*shin*relief(f-1.944f,.11f));
    radial=unit(along(radial,axis2,.23f*(crease-seam)*max(z,0.f)));
   
   }
   float foldSlope=idx==4?.19f:idx==5?-.18f:idx==7?.08f:idx==10?-.02f:idx==11?-.15f:idx==12?-.12f:0;
   foldSlope+=slope;
   radial=unit(along(radial,idx<=6?axis1:axis2,foldSlope+wrinkle*25.f));
   if(idx>0&&idx<=9){
    float sweepUnder=max(0.f,-z);
    float tuck=pulse(f,.21f,.53f,.955f);
    float cloth=tuck*(.007f+.006f*(x*x-z*z)*x*z);
    cloth-=.003f*reliefArm(f-.75f,.17f);
    float pinch=flexion*sweepUnder;
    float sideR=span+cloth+wrinkle;
    float frontR=depth+cloth*.76f+wrinkle;
    float offset=dot(sub(ctr,centers[j]),f<=1?axis1:axis2);
    float yBind=(f-1)*(f<1?longBone:shortBone)-offset;
    float w=ease(f+.051f*flexion*z+.015f*x*sign,.755f,1.245f);
    BindPoint vertex={v(.001f*s->lateral*sign+sideR*x,yBind,.001f*s->forward+frontR*z),
      v(x,-foldSlope-wrinkle*25.f-tuck*.10f+.12f*pinch,z),w};
    p=poseSkin(rig,vertex,&radial);
   }
   // The leg mesh is edited on the outside-facing right leg and
   // mirrored in the local sagittal plane before the tibial roll.
   int meridian=((i*20+sections/2)/sections)%20;
   const short *edit=carvedLeg[model][idx][sign>0?meridian:(20-meridian)%20];
   if(edit[0]|edit[1]|edit[2]|edit[3]|edit[4]){
    V axis=idx<6?axis1:axis2;
    p=along(along(along(p,side,sign*.0001f*edit[0]),axis,.0001f*edit[1]),front,.0001f*edit[2]);
    V acrossRing=along(mul(side,z),front,-x);
    radial=unit(along(along(radial,axis,.01f*edit[4]),acrossRing,.01f*sign*edit[3]));
   }
   // The loaded thigh broadens above the knee while the cloth
   // pulls tight at its sides. Keep the calf crest on the shin and
   // taper the shaft below it, leaving the ankle seam untouched.
   if(idx>=3&&idx<=8){
    float load=push*flexion;
    float thigh=idx==3?.48f:idx==4?1.f:idx==5?.59f:0.f;
    float rim=idx==6||idx==7?1.f:idx==8?.44f:0.f;
    p=along(p,side,x*(.008f*load*thigh-.0065f*rim));
    p=along(p,front,-.006f*rim*z*(1.f-crest));
    radial=unit(along(radial,axis1,.10f*load*(idx==5?-1.f:thigh)));
   }else if(idx>=11&&idx<=14){
    float shaft=idx==11?.32f:idx==14?.55f:1.f;
    p=along(p,side,-.0055f*shaft*x);
    p=along(p,front,-.006f*shaft*z*(1.f-crest));
   }
   if(idx>=4&&idx<=12){
    // Track the patella distally in flexion. Roll the leather as a
    // single piece, letting the front piping follow the moving shin.
    V axis=unit(cross(front,side));
    p=along(p,axis,joint.track*crest);
    p=add(centers[j],nasimRotate(sub(p,centers[j]),axis,joint.twist));
    radial=nasimRotate(radial,axis,joint.twist);
   }
   if(i&&j&&(!cheap||dot(add(radial,pn[j]),sub(eye,p))>-.95f)){
    int inset=max(1,sections/5),fore=i<=inset||i>sections-inset;
    int outer=sign>0?i>inset&&i<=sections/2:i<=sections-inset&&i>sections/2;
    int tex=idx<=7?246:241;
    int col=idx<=7?dye(form->leggings,idx==5?.72f:idx==6?.83f:1.f):0x301e1a;
    if(idx==6&&outer){col=0x503224;tex=241;}
    if(idx<=5&&outer&&z>.04f&&z<.48f)col=dye(form->leggings,.84f);
    if(idx==8||idx==9){col=idx==9?0xcf9658:0x472d25;tex=idx==9?255:241;}
    if(idx>=10&&idx<=12){
     col=fore?form->shaft:outer?0x50332a:0x301e20;
     if(fore&&(id==0||id==1&&(ch==0||ch==4||ch==6))){
      // Pairs of fluted leading facets catch the light during a step.
      col=dye(col,i==1||i==sections?1.7f:1.12f);
      if(idx==10)tex=242;
     }
     if(!cheap&&(i==inset||i==sections-inset)){
      V a=along(current[j-1],normals[j-1],.0019f),b=along(p,radial,.0019f);
      V w=mul(unit(cross(radial,sub(b,a))),.0028f);
      plane(sub(a,w),add(a,w),add(b,w),sub(b,w),radial,0xb98547,255);
     }
     if(idx==10&&i==sections&&(!cheap||!id)){
      V n=unit(add(normals[j-1],radial));
      V at=along(between(current[j-1],p,.35f),n,.0045f);
      if(near)opalSeal(at,n,side,.024f,id?0x71241e:0x267c7e,6);
      else inlay(at,n,side,.020f,0xe4b472);
     }
    }
    if(near&&(idx==11||idx==12)){
     int low=idx==12;
     float u=greaveSeam(model,sign*(x*cs-z*sn),z*cs+x*sn,low);
     float w=greaveSeam(model,sign*x,z,low);
     greaveFacing(model,(i-1.f)/sections,u,w,prev[j-1],current[j-1],p,prev[j],
                  pn[j-1],normals[j-1],radial,pn[j]);
    }
    if((idx==5||idx==6)&&model==3){tex=idx==5?237:241;col=idx==5?0x457699:0x17334a;}
    if(model==3&&ch==2&&state!=LESSON){
     if(idx<=5)col=idx==5?0x528880:outer?0x263d43:0x1a2d32;
     if(idx==9)col=0xadbbb7;
     if(idx>=10&&idx<=12&&fore)col=0x355457;
    }
    if(model==6&&idx>=8&&idx<=13){col=idx==9?0x895957:idx==11?0x4c3649:0x291f32;tex=241;}
    if(model==1&&idx==7){col=0x833224;tex=240;}
    if(model==5&&idx==10){col=0x956a40;tex=240;}
    if(idx==13)col=0x75472d;
    if(idx==14)col=0x36221e;
    // Narrow piping sewn over the outside quarter seam.
    if(near&&idx>=10&&idx<=14&&i==(sign>0?sections/4:3*sections/4)){
     V a=along(current[j-1],normals[j-1],.001f),b=along(p,radial,.001f);
     V tape=mul(front,.0026f);
     plane(sub(a,tape),add(a,tape),add(b,tape),sub(b,tape),radial,0x78523a,255);
    }
    limbBand(prev[j-1],current[j-1],p,prev[j],pn[j-1],normals[j-1],radial,pn[j],col,tex,(i-1.f)/sections,1.f*i/sections,shape[coarse?lod[j-1]:j-1].along*.00116f+.05f,f*1.16f+.05f);
   }
   current[j]=p;normals[j]=radial;
  }
  collar[i]=current[rings-1];collarN[i]=normals[rings-1];
  loop(j,rings){prev[j]=current[j];pn[j]=normals[j];}
  float nx=x*cs+z*sn;z=z*cs-x*sn;x=nx;
 }
 // Continue the same ankle loop down to the welt. Longitudinal
 // stations run from the toe around the outer edge to the back seam.
 const CourtLast *last=courtLasts[model];
 // At distant LOD keep the waist of the sole between heel and ball.
 // Add points at the toe spring and at the back seam without adding
 // quadriceps geometry. The collar is shared exactly on all detail tiers.
 int shoeClose=near&&(state!=FINALE||len(sub(eye,foot))<2.5f);
 int arc=shoeClose?20:coarse?12:14;
 int rows=coarse?4:shoeClose?8:6;
 V bottom[21],bottomN[21];
 V prevRow[9],prevN[9];
 int priorK=0;
 V heelStart=zero,heelEnd=zero;
 V heelCenter=along(along(foot,toe,-.027f),soleUp,-.093f);
 heelCenter.y=max(.002f,heelCenter.y);
 V down=mul(soleUp,-1);
 // Rotate the metatarsals with the ankle and plant the toes separately.
 // Release the ball joint as the leg lifts, never faster than the pad can
 // clear the floor. A loaded heel can pivot without dragging the great toe.
 float roll=max(0.f,-toe.y);
 V flat=cross(up,across);
 V ball=along(along(foot,toe,.139f),soleUp,-.092f);
 float unload=ease(gap,.002f,.073f);
 float descent=min(roll*unload,max(0.f,gap)/.103f);
 V fore=roll>0?rise(mul(flat,sqrtf(max(0.f,1-descent*descent))),-descent):toe;
 V padUp=cross(across,fore);
 float load=(1-unload)*ease(roll,0.f,.74f);
 float spring=.86f-.53f*load;
 for(int i=0;i<=arc;i++){
  int half=min(i,arc-i);
  int k=shoeClose?half:coarse?((int[]){0,2,4,6,7,9,10})[half]:((int[]){0,2,3,4,5,7,9,10})[half];
  float side=i<=arc/2?1:-1;
  float angle=k*(TAU/20.f);
  const CourtLast *m=last+k;
  float z=.001f*m->length,x=.001f*(side*m->radius-sign*m->inset);
  // The sparse arc must still touch each original collar vertex once,
  // or gaps appear between trouser and boot when the ankle rolls.
  int slot=near?(half*sections+arc/2)/arc:sections==6?((int[]){0,1,1,2,2,3,3})[half]:coarse?((int[]){0,1,2,3,3,4,4})[half]:((int[]){0,1,1,2,3,4,5,5})[half];
  int a=side==1?slot:sections-slot;
  V upper=collar[a],normal=collarN[a];
  float back=ease(-z,.012f,-.001f*last[10].length),front=ease(z,.143f,.001f*last[0].length);
  float inside=max(0.f,-sign*side);
  float arch=inside*relief(z-.065f,.072f);
  float archCut=(.004f+.006f*inside)*relief(z-.060f,.078f);
  x-=side*archCut;
  // Bent toe, rounded heel and undercut waist. Blend the flex across
  // the sides of the foot to avoid a sharp corner at toe-off.
  float flex=ease(z,.101f,.174f);
  V support=unit(between(soleUp,padUp,flex));
  V forward=cross(support,across);
  V rim=unit(along(mul(across,k==10?0:side*sinf(angle)),forward,front-back));
  float thickness=.001f*m->sole+.092f;
  float floorHeight=k<4?thickness*spring:thickness+.008f*arch;
  V sole=along(along(along(ball,across,x),k<4?fore:toe,z-.139f),support,floorHeight);
  sole.y=max(.002f,sole.y);
  float instep=ease(z,.018f,.202f);
  float cap=ease(z,.124f,.001f*last[0].length);
  // A domed toe pocket cut from the lower quarter. The top of the
  // shoe is built in the two bone frames, so the crown rolls over the
  // ball instead of sliding backward through the ankle at deep flexion.
  V vamp=along(along(sole,support,.001f*(m->vamp-m->sole)-.006f*instep+.004f*cap),rim,-.0045f-.006f*cap);
  V quarter=between(upper,vamp,.24f);
  quarter=along(quarter,soleUp,(-.004f-.004f*advance)*instep);
  quarter=along(quarter,rim,.0024f*(1.f-instep));
  V throat=between(upper,vamp,.54f);
  throat=along(throat,soleUp,-(.006f+.006f*load)*instep);
  throat=along(throat,rim,.0015f*(1.f-instep));
  V crown=between(throat,vamp,.62f);
  crown=along(crown,support,-.004f*advance*instep);
  crown=along(crown,rim,-.002f);
  V now[]={upper,quarter,throat,crown,vamp,along(along(sole,support,.014f),rim,-.0035f),
           along(sole,support,.011f),along(sole,support,.008f),sole};
  int meridian=sign*side>0?k:(20-k)%20;
  for(int j=1;j<=4;j++){
   const short *edit=carvedBoot[model][j][meridian];
   float scale=.0001f*(1.f-.64f*cap*ease(j,1,4));
   now[j]=along(along(along(now[j],support,scale*edit[1]),across,.0001f*sign*edit[0]),forward,scale*edit[2]);
  }
  // Compressed leather forms a ridge just behind the flex seam.
  now[2]=along(now[2],soleUp,.005f*load*instep);
  now[3]=along(now[3],support,(.006f*load-.004f)*cap);
  // Let the leather crease behind the toe cap as the forefoot loads.
  // Cup the sides of the heel and pull the quarter in above the arch.
  float seam=relief(z-.14f,.070f),waist=relief(z-.030f,.09f);
  now[1]=along(now[1],rim,-.005f*waist);
  now[2]=along(now[2],rim,-.004f*waist-.003f*seam);
  now[3]=along(now[3],rim,-.003f*waist-.002f*seam);
  now[3]=along(now[3],support,-load*seam*.008f);
  now[4]=along(now[4],support,-(.008f+.006f*load)*seam-.015f*waist);
  now[4]=along(now[4],rim,.002f*waist);
  // Leave the ball and outsole planted while tailoring the toe box
  // to a lower asymmetric almond rather than a squared leather cap.
  float taper=instep*(1-.34f*inside)*(.38f+.62f*cap);
  now[2]=along(now[2],rim,-.005f*taper);
  now[3]=along(along(now[3],rim,-.004f*taper),support,-.004f*taper);
  now[4]=along(along(now[4],rim,-.002f*taper),support,-.003f*taper);
  V n1=unit(along(rim,soleUp,.14f+instep*1.2f));
  V n2=unit(along(rim,support,.25f+instep*(2.0f+load)));
  V shoeN[]={normal,n1,n2,unit(along(rim,support,.31f+instep*3.f)),
    unit(along(rim,support,.15f+instep*.45f)),rim,unit(along(rim,support,.5f)),rim,rim};
  float u=i/(float)arc;
  int l=0;
  for(int r=1;r<=rows;r++){
   int j=coarse?((int[]){0,2,4,6,8})[r]:shoeClose?r:((int[]){0,2,4,5,6,7,8})[r];
   if(i){
    int color=j==8?0x161419:j==7?0x97603a:j==6?(!id&&state==PLAY?0x7e4d33:0x462b22):0x271c1a;
    if(j<=5){
     int span=min(i,arc-i+1);
     int tip=span<=(shoeClose?3:1),counter=span>(shoeClose?7:coarse?4:5);
     color=tip?0x382522:counter?0x302020:j==1?0x38241d:j==5?0x3d231a:0x482b20;
     if(j==3&&tip)color=0x493228;
    }
    limbBand(prevRow[l],now[l],now[j],prevRow[j],prevN[l],shoeN[l],shoeN[j],prevN[j],
             color,j<=5?241:255,(u-1.f/arc)*2,u*2,l*.15f,j*.15f);
   }
   l=j;
  }
  // A saddle-stitched side panel and two small peened rivets.
  // Track actual seam vertices, including the buckled quarter.
  if(i&&(near||(!id&&state==PLAY))&&min(priorK,k)>=5&&max(priorK,k)<=9){
   V aa=along(prevRow[3],prevN[3],.0019f),bb=along(now[3],shoeN[3],.0019f);
   V cc=along(now[4],shoeN[4],.0019f),dd=along(prevRow[4],prevN[4],.0019f);
   V norm=unit(add(prevN[3],shoeN[3]));
   V l1=unit(sub(dd,aa)),r1=unit(sub(cc,bb));
   V l2=along(aa,l1,.0032f),r2=along(bb,r1,.0032f);
   plane(aa,bb,r2,l2,norm,0x81502f,255);
   plane(l2,r2,along(r2,r1,.0032f),along(l2,l1,.0032f),norm,0x2c1815,255);
   if(side==sign&&min(priorK,k)<=6){
    // Place the fastener in the centre of the facing, with its plane
    // aligned to the actual seam tangent rather than the ankle axis.
    V c=along(between(aa,bb,.5f),norm,.0015f);
    V w=mul(unit(sub(bb,aa)),.0048f);
    V p=mul(unit(cross(norm,w)),.0048f);
    plane(add(c,p),add(c,w),sub(c,p),sub(c,w),norm,0xdaa05d,255);
   }
  }
  priorK=k;
  V edge=along(along(foot,across,x),toe,z);
  bottom[i]=sole;bottomN[i]=rim;
  if(k>=7){
   V heel=along(along(edge,soleUp,-.093f),rim,-.006f);
   if(k==7)heel=along(heel,toe,-.008f);
   heel.y=max(.002f,heel.y);
   if(i<=arc/2&&k==7)heelStart=heel;
   else{
    limbBand(bottom[i-1],sole,heel,heelEnd,bottomN[i-1],rim,rim,bottomN[i-1],
             0x251818,255,0,1,0,1);
    put(heelEnd,down,0x171114,255,0,0);put(heel,down,0x171114,255,1,0);
    put(heelCenter,down,0x171114,255,.5f,1);
   }
   heelEnd=heel;
  }
  memcpy(prevRow,now,sizeof now);memcpy(prevN,shoeN,sizeof shoeN);
 }
 // Heel breast, underside of the heel and the outsole forward of it.
 int h=shoeClose?7:coarse?4:5;
 plane(heelStart,heelEnd,bottom[arc-h],bottom[h],toe,0x201518,255);
 put(heelEnd,down,0x171114,255,0,0);put(heelStart,down,0x171114,255,1,0);
 put(heelCenter,down,0x171114,255,.5f,1);
 loop(i,h)plane(bottom[i],bottom[i+1],bottom[arc-i-1],bottom[arc-i],down,0x1a1518,255);
}

static void legs(int id,V root,V knee,V foot,V fw,V rt,float sign,int metal,int gold){
 V toe=unit(along(fw,rt,.14f*sign));
 bootPos[id][sign>0]=foot;bootDir[id][sign>0]=toe;
 if(skipLegMesh)return;
 if(deferLegs){
  if(legCount>=2*(N+1)){puts("leg batch overflow");exit(7);}
  pairLegs[legCount++]=(LegDraw){id,root,knee,foot,toe,rt,sign,metal,gold,cheap};
 }else shapeLeg(id,root,knee,foot,toe,rt,sign,metal,gold);
}
#include "braceleg.h"
typedef struct{Vertex mesh[2200];V anchor,seen,forward;int district,length;} RestBoot;
static RestBoot bootCache[6][2];
static void finishLegs(void){
 int prior=cheap;
 loop(i,legCount){
  LegDraw l=pairLegs[i];cheap=l.low;
  int start=num;
  FallFrame f=folds[l.id];float w=f.weight;
  if(w>0){
   V fw=mul(f.dir,-1),rt=cross(fw,up);
   float s=l.sign;
   l.root=between(l.root,along(rise(f.origin,.857f),rt,.105f*s),w);
   // Solve the shin and thigh in the fall plane in world space,
   // then map the knee and heel back to the costume's bind frame.
   int get=state==PLAY&&ground[l.id].rising;
   int plant=(s>0)==(l.id%2==0);
   float tuck=get?pulse(ground[l.id].rising,0,10,28):pulse(w,.02f,.51f,1);
   // Allow one knee to stay bent on a defeated escort. Do not move the
   // resting root, change the obstacle or widen the assigned footprint.
   float slack=state==PLAY&&l.id>1&&ground[l.id].dead?
      ease(w,.5f,1.f)*((l.id+ch)%3==0?.17f:(l.id+ch)%3==1?.045f:.107f):0;
   int fold=(l.id+ch)%2?plant:!plant;
   float spread=(plant?.218f:.156f)-(fold?.25f:.1f)*slack;
   float ankleH=.103f+(!get&&!plant?.095f:0)*tuck;
   float dy=f.height-.043f*f.c-ankleH;
   float span=(plant?.763f:.792f)-tuck*(get?(plant?.31f:.175f):(plant?.167f:.063f));
   span-=fold?slack:.07f*slack;
   float dx=sqrtf(max(.006f,span*span-dy*dy));
   float chord=sqrtf(dx*dx+dy*dy);
   float arc=sqrtf(max(.002f,.401f*.401f-.25f*chord*chord))/chord;
   float kx=dx*.5f+dy*arc,ky=-dy*.5f+dx*arc;
   V base=rise(f.origin,.857f);
   V k=along(along(rise(base,-kx*f.s+ky*f.c),fw,kx*f.c+ky*f.s),rt,s*(.134f+spread*.18f));
   V boot=along(along(rise(base,-dx*f.s-dy*f.c),fw,dx*f.c-dy*f.s),rt,s*spread);
   float pull=ease(w,.025f,.65f);
   l.foot=between(l.foot,boot,pull);l.knee=between(l.knee,k,pull);
   l.toe=unit(between(l.toe,unit(along(rise(fw,-.34f*tuck),rt,s*(plant?.35f:.71f))),pull));l.rt=unit(cross(l.toe,up));
  }
  missStep(&l,f);if(w>0)braceLeg(&l,f);
  RestBoot *cache=l.id>1&&l.id<=5?&bootCache[l.id][l.sign>0]:NULL;
  int resting=cache&&state==PLAY&&w==1.f&&ground[l.id].dead&&ground[l.id].time>=55;
  if(resting&&cache->length&&cache->district==ch&&len(sub(cache->anchor,f.origin))<.0001f
   &&len(sub(cache->forward,f.dir))<.0001f&&len(sub(cache->seen,eye))<.15f&&num+cache->length<400000){
   memcpy(data+num,cache->mesh,sizeof(Vertex)*cache->length);num+=cache->length;continue;
  }
  if(cache)cache->length=0;
  shapeLeg(l.id,l.root,l.knee,l.foot,l.toe,l.rt,l.sign,l.metal,l.gold);
  if(w>0)floorMesh(l.id,start);
  if(resting&&num>start&&num-start<=2200){
   cache->anchor=f.origin;cache->forward=f.dir;cache->seen=eye;cache->district=ch;cache->length=num-start;
   memcpy(cache->mesh,data+start,sizeof(Vertex)*cache->length);
  }
 }
 cheap=prior;legCount=deferLegs=0;
}
