// The shoulders mount under the pauldrons. The elbow solutions share a
// chest frame, with opposite poles so that the two forearms stay separated.
static V armJoint(V shoulder,V wrist,V outside,V front,V palmSide,V metacarpal,float lift){
 V segment=sub(wrist,shoulder);
 float distance=len(segment);
 V axis=unit(segment);
 // The elbow hangs under the shoulder in guard. As the wrist rises
 // the upper arm opens slightly, retaining a bend under the pommel.
 float extension=ease(distance,.39f,.66f);
 V pole=add(mul(outside,.395f+.21f*lift+.142f*extension),mul(palmSide,.138f));
 pole=rise(pole,-1.01f+.39f*lift);
 // Swivel forward for a low hand. Prevent the elbow from folding into the
 // breastplate or pointing straight back on a deep return cut.
 pole=along(pole,front,.064f-.19f*axis.y-.122f*extension);
 // Seek a straight line through the long finger, wrist and ulna.
 // Only the tangential part affects swivel on the two-bone IK circle.
 V target=along(metacarpal,axis,-dot(metacarpal,axis));
 // In a tight raised guard the shoulder-to-wrist lever is short.
 // Ease out the influence of the palm before it can cancel the pole.
 // Let the elbow open laterally unless the arm is already pointing out.
 float fold=(1-ease(distance,.18f,.50f))*ease(lift,.10f,.92f)
          *(1-ease(dot(axis,outside),.65f,.96f));
 pole=along(pole,target,-(state==FINALE?1.08f:.68f)*(1-fold));
 pole=rise(along(pole,outside,.85f*fold),.52f*fold);
 // In a temple guard the lead elbow must come forwards and under
 // the hilt. Use the chest frame as the arm crosses the midline.
 if(state==STUDY&&portrait==1){
  float high=ease(guardPhase,.97f,1.68f);
  float lead=dot(cross(front,up),outside)>0;
  V goal=rise(along(mul(front,lead?.25f:-.45f),outside,lead?.13f:.55f),-1.f);
  pole=between(pole,goal,high);
 }
 // On the second return, let the folded pommel arm open with the turn.
 // Guide the swivel while the wrist passes close under the shoulder.
 if(state==FINALE&&cut==1&&dot(cross(front,up),outside)<0.f){
  float w=ease(age,57,68)*(1-ease(age,70,77))*(1-ease(distance,.295f,.35f));
  pole=along(pole,rise(along(mul(outside,.60f),front,.30f),.30f),w);
 }
 V bend=along(pole,axis,-dot(pole,axis));
 // Near vertical arm alignments keep the swivel biased toward the
 // outside of the rib cage. Avoid a one-frame elbow flip at full flex.
 float poleLength=dot(bend,bend);
 if(poleLength<.16f){
  V lateral=along(outside,axis,-dot(outside,axis));
  // Blend toward gravity as the arm reaches sideways past the shoulder.
  lateral=between(along(mul(up,-1),axis,axis.y),lateral,ease(dot(lateral,lateral),.10f,.32f));
  bend=along(bend,unit(lateral),.45f*(1-ease(poleLength,0,.16f)));
 }
 float upper=.342f,fore=.312f;
 float proj=distance>.08f?(distance*distance+upper*upper-fore*fore)/(2.f*distance):.5f*distance;
 proj=clamp(proj,.23f*distance,.75f*distance);
 // A soft extension limit keeps a slight residual bend at the end of
 // a cut. Use a smooth maximum to keep the angular velocity continuous.
 float r2=upper*upper-proj*proj;
 float radius=sqrtf(.5f*(r2+.0016f+sqrtf((r2-.0016f)*(r2-.0016f)+.000004f)));
 V mid=along(shoulder,axis,proj);
 return along(mid,unit(bend),radius);
}
// The elbow is a ring in the sleeve itself. Parallel transport of the seam
// from shoulder to wrist keeps the folds moving with the cloth as the elbow
// flexes. No hinge cap is needed at the crook.
typedef struct {V point,n; float u,t;} SleevePoint;
static void sew(SleevePoint a,SleevePoint b,SleevePoint c,SleevePoint d,int color,int mat){
 #define THREAD(g) put(g.point,g.n,color,mat,g.u,g.t)
 THREAD(a);THREAD(b);THREAD(c);THREAD(a);THREAD(c);THREAD(d);
 #undef THREAD
}
static V sleeveRay(V first,V last,V r){
 // Minimal rotation between two tangent planes. Interpolate via the
 // bisector, avoiding the antiparallel case when the arm folds back.
 return unit(along(r,add(first,last),-dot(last,r)/max(.004f,1+dot(first,last))));
}
static inline float reliefArm(float d,float span){float u=d/span,k=max(0.f,1.f-u*u);return k*k;}
// Individual patterns in millimetres. Work in the same spatial scale
// as the bind skeleton. Keep the sword, cuffs and joint pivots invariant.
typedef struct{
 // Seven horizontal sections, sampled at the belt, waist, lower ribs,
 // sternum, chest, axilla and shoulder. Exterior measurements include
 // any gambeson or textile padding underneath the armour.
 short breadth[7], face[7], dorsal[7];
 // Outward and downward reach of each shoulder guard, upper arm,
 // sleeve at elbow, forearm, knee, tibia, calf. Last two are corrections
 // to length and breadth of the shoe beyond the ball of the foot.
 short wing[2], drop[2], arm, elbow, fore, knee, tibia, calf, toe, last;
 // Cut of the skirt at the front, flank and rear, diagonal and flare.
 short apron, flank, train, bias, flare;
 int leggings, shaft, vambrace;
} TirazForm;
static const TirazForm courtForms[]={
 // Zayd. Pitched yoke under an asymmetric pair of fluted guards.
 {{184,155,161,183,212,229,211},{137,114,119,138,150,141,113},{143,126,129,147,162,155,112},
  {10,-11},{12,-13},-9,-5,-3,-4,4,0,12,-3, 134,209,459,-51,-32, 0x505c6f,0x263655,0x213858},
 // Harith. Short coat, low ribs and a high rolled shoulder.
 {{211,193,201,217,241,249,238},{157,149,156,164,177,162,121},{159,148,154,165,182,171,119},
  {9,7},{9,7},3,3,2,3,8,8,-3,2, 188,181,253,0,2, 0x49292a,0x532923,0x652a20},
 // Zahra. Fitted silk sleeves, angled overskirt, tucked back seam.
 {{185,168,168,176,188,207,191},{135,123,128,134,142,137,106},{146,132,133,141,151,143,109},
  {-7,-3},{-11,-9},-3,-2,-3,-6,1,-4,9,-6, 239,391,535,69,-8, 0x321d35,0x502940,0x4a2542},
 // Nadir. Offset lamellar sleeve on the sword arm and a long tailcoat.
 {{184,166,173,184,201,221,214},{132,121,126,131,151,147,109},{143,125,128,144,166,157,127},
  {-9,11},{-19,25},-4,-2,-1,-3,4,6,7,-1, 107,184,478,27,-21, 0x505e73,0x344957,0x2a4a5e},
 // Safiya. Heavy falling silk over a light hauberk and tall boots.
 {{203,187,185,193,208,211,188},{148,138,141,152,159,152,112},{156,150,147,159,163,148,108},
  {1,-3},{16,7},1,1,2,0,3,3,2,-4, 315,478,591,-38,2, 0x48716d,0x174341,0x174240},
 // Bashir. Thick arming coat. Pronounced medial calf and shield side.
 {{224,218,224,241,255,264,254},{165,179,190,181,183,175,125},{170,165,174,182,196,189,145},
  {19,12},{27,20},6,4,6,5,12,12,4,4, 182,241,302,-9,11, 0x432e1e,0x583921,0x603818},
 // Khalid. Lean with a tucked midriff, almost no shoulder padding.
 {{172,146,152,163,185,204,192},{128,107,113,118,133,133,102},{132,118,121,130,153,138,113},
  {-11,-8},{-17,-9},-8,-4,-3,-6,3,-5,13,-5, 85,116,227,-26,-32, 0x1c202f,0x272137,0x29203a},
 // Zahir. Long royal split robe and a high, square yoke.
 {{204,178,183,203,225,246,233},{145,132,136,154,163,150,118},{155,139,142,157,177,166,133},
  {8,8},{3,3},1,-1,1,-1,7,7,16,-1, 251,342,529,0,-15, 0x3f2024,0x521c23,0x552022}
};
static const TirazForm *tirazForm(int id){
 return courtForms+(!id?0:id==1?1+ch:1+(ch+id)%7);
}
// Remap the bind cross-section onto the tailored body while retaining
// the local creases, breathing and strain from the two shoulder sockets.
static V carveTunic(V p,const TirazForm *form,int j,float x,float z,float w,float d){
 if(j<6){
  float fade=(6-j)/6.f;
  p.x+=x*.001f*form->flare*fade;
  p.z+=z*.0005f*form->flare*fade;
  return p;
 }
 if(j>=23)return p;
 const float guide[]={0,0,0,0,0,0,0,0,0,.14f,.28f,.48f,.82f,1,1.52f,2,3,3.55f,4,5,5.58f,6,6};
 float t=guide[j];
 int a=min(5,(int)t);float b=t-a;
 float width=(form->breadth[a]*(1-b)+form->breadth[a+1]*b)*.001f;
 const short *depth=z>0?form->face:form->dorsal;
 float thick=(depth[a]*(1-b)+depth[a+1]*b)*.001f;
 float blend=j==22?.13f:j==6?.56f:j<12?.78f:.94f;
 float back=max(0.f,-z),front=max(0.f,z);
 float axilla=reliefArm(t-4.63f,1.82f);
 float shoulder=reliefArm(t-5.3f,1.1f);
 float blade=reliefArm(fabsf(x)-.50f,.41f);
 float waist=reliefArm(t-1.44f,1.6f);
 // Clavicle plane, hollow just below each arm and the curved side
 // of the rib cage. Across the back, a channel between the scapulae.
 p.x+=blend*x*(width-w-.013f*axilla*x*x+.014f*shoulder*z*z+.007f*waist*back);
 p.z+=blend*z*(thick-d+axilla*(back*(.011f*blade-.013f*reliefArm(x,.33f))
                    +front*(.012f*x*x-.008f*reliefArm(x,.17f))));
 p.y+=blend*(.022f*shoulder*(1-1.43f*x*x)+.015f*x*waist);
 return p;
}

#include "nasimrig.h"
#include "carvedLimb.h"
static void cloakArm(V root,V joint,V wrist,V side,V face,int id,int detail,int rear,int trim,V palm,float pressure){
 int player=!id;
 const TirazForm *form=tirazForm(id);
 const NasimFit *fit=nasimFor(form);
 V hum=unit(sub(joint,root)),ulna=unit(sub(wrist,joint));
 V hinge=unit(add(hum,ulna));
 if(dot(hinge,hinge)<.5f)hinge=side;
 float curl=clamp((1-dot(hum,ulna))*.54f,0.f,1.f);
 V outside=unit(sub(hum,ulna));
 V line=along(side,hinge,-dot(side,hinge));
 if(dot(line,line)<.03f)line=outside;
 V ridge=unit(along(unit(line),outside,.44f*curl));
 V base=sleeveRay(hinge,hum,ridge),end=sleeveRay(hinge,ulna,ridge);
 // Transfer roll through the radius first. The last cuff course follows
 // the hand as the sword rotates while the ulnar edge stays flatter.
 // The projected hand side loses leverage when parallel to the ulna.
 // Keep that attenuation to avoid a seam flip through the pole.
 float sign=rear?-1.f:1.f;
 float twist=.82f*dot(face,cross(ulna,end))*(1.f+.48f*sign*fit->bias);
 NasimRoll head=nasimRoll(twist*fit->radialHead);
 NasimRoll wristRoll=nasimRoll(twist*fit->wristRoll);
 float lift=ease(hum.y,-.97f,.22f);
 float bend=state==FREE?0:clamp(1-dot(ulna,palm),0,1.7f);
 V foldAxis=unit(sub(palm,mul(ulna,dot(ulna,palm))));
 int large=detail||(!cheap&&state==STUDY)||(!cheap&&len(sub(eye,wrist))<1.8f);
 // At fight distance the hidden bracer lip projects below one pixel.
 // Preserve its profile and spend the radial samples on close hands.
 int play=state==FINALE||state==PLAY;
 if(play&&len(sub(eye,wrist))>2.85f)large=0;
 int around=large?(state==STUDY?24:state==FINALE?12:14):cheap?8:play?10:12;
 // Keep the two sides of the elbow and the bevel at the bracer mouth
 // even on distant opponents. Drop short courses under the spaulder.
 static const int medium[]={0,2,4,5,7,8,9,10,11,12,13,14,16,17,19,20};
 static const int low[]={0,3,5,7,9,10,12,13,15,17,20};
 int n=large?21:cheap?11:16;
 // Station, radius, normal pitch and gather depth. Taper through the
 // arm band to the elbow, then flare into the rolled bracer lip.
 static const float tailor[][4]={
  {-.117,.053,-.29,0},{.081,.073,-.21,0},{.252,.074,.01,.002},
  {.392,.068,.09,.0015},{.489,.065,.09,.001},{.546,.062,.10,.001},
  {.591,.061,.10,.001},{.681,.056,.14,.0015},{.779,.052,.12,.002},
  {.884,.049,.12,.0015},{1,.046,.01,0},
  {1.081,.047,-.11,.0015},{1.135,.050,-.15,0},{1.181,.055,-.18,0},
  {1.281,.057,-.03,0},{1.392,.054,.10,0},{1.522,.048,.13,0},
  {1.713,.039,.09,0},{1.810,.037,.02,0},{1.883,.035,.13,0},{2.005,.031,.12,0}};
 // Fitted upper sleeve and bracer share the same build as the mantle.
 int pattern=(int)(form-courtForms);
 // Shoulder and forearm use separate cuts. Millimetres describe the
 // deltoid, triceps sweep, drape under the upper arm, radial ridge,
 // depth under the bracer and how far its raised centre line runs.
 static const float cutSleeve[][6]={
  { 5, 3, 4,6, 1,1.63}, {10, 8, 2,9, 4,1.54},
  {-3, 2, 3,3,-3,1.76}, { 6, 4, 2,8, 0,1.60},
  { 1, 3, 5,4,-2,1.72}, {12,10, 1,9, 6,1.56},
  {-4,-3, 1,5,-4,1.74}, { 8, 6, 6,7, 3,1.67}};
 const float *cutFit=cutSleeve[pattern];
 float build=((float[]){1.f,1.055f,.935f,1.f,.96f,1.078f,.95f,1.048f})[pattern];
 // Use the bisector frame to sweep a rounded elbow. At either end
 // the tangent matches its bone. Inside the bend the two surfaces
 // approach contact while the longer outside edge rolls over the ulna.
 float halfSin=dot(hum,outside),halfCos=dot(hum,hinge);
 float arc=.068f+.035f*curl;
 float upperLen=len(sub(joint,root)),foreLen=len(sub(wrist,joint));
 SleevePoint cloth[21][25];
 float sine=sinf(TAU/around),cosine=cosf(TAU/around);
 for(int j=0;j<n;j++){
  int k=large?j:cheap?low[j]:medium[j];
  SleevePoint *now=cloth[j];
  const float *m=tailor[k];
  float f=m[0];int lowArm=k>=10;
  V axis=lowArm?ulna:hum;
  float y=(f-1)*(lowArm?foreLen:upperLen);
  float u=clamp(y/arc,-1.f,1.f);
  float angle=u*(1.5f-.5f*u*u);
  float proximity=1.f-fabsf(angle);
  V tangent=axis,center=along(joint,axis,y);
  if(proximity>0){
   tangent=unit(along(hinge,outside,-angle*halfSin/max(.001f,halfCos)));
   // Integral of the cubic tangent gives a C2 blend at both ends.
   float d=arc*(.375f+u*u*(.75f-.125f*u*u));
   center=along(along(joint,hinge,y*halfCos),outside,-halfSin*d);
  }
  // Soften the wrist silhouette. The last rings rotate toward the
  // metacarpals while the forearm and wrist anchors remain fixed.
  if(k>=18&&state!=FREE){
   float flex=ease(f,1.79f,2.01f);
   tangent=unit(between(ulna,palm,(.44f-.06f*bend)*flex));
   center=along(center,palm,.007f*flex);
  }
  V radial=sleeveRay(axis,tangent,lowArm?end:base);
  V orth=cross(tangent,radial);
  NasimSleeve skinFit=nasimSleeve(fit,f,sign,curl,lift,pressure,upperLen,foreLen,head,wristRoll);
  float rot=lowArm?0.f:-.17f*(1-f);
  float x=cosf(rot),z=sinf(rot);
  V crossRidge=cross(hinge,ridge);
  for(int i=0;i<=around;i++){
   float skew=.55f*z+.84f*x;float ripple=(k&1?1:-1)*skew;
   V dir=along(mul(radial,x),orth,z);
   float outsideFold=dot(along(mul(ridge,x),crossRidge,z),outside);
   float wr=m[3]*(.56f*ripple+2*x*z);
   float radius=m[1]*(build+(1-build)*ease(f,1.25f,1.96f))+wr;
   if(k>=17&&state!=FREE){
    float cuff=ease(f,1.68f,1.98f);
    float flat=dot(dir,face);
    float near=dot(dir,foldAxis);
    float compress=max(near,0.f)*bend;
    radius*=1.f+cuff*(.079f-.185f*flat*flat);
    // Flexor tendons recess into the inside bend. The outside
    // edge rolls forward, keeping a soft transition into the palm.
    radius-=.0042f*compress*cuff;
    radius+=.0026f*pulse(f,1.72f,1.87f,2.03f)*max(0.f,-flat);
   }
   float outer=max(0.f,outsideFold),inner=max(0.f,-outsideFold);
   float slope=0.f;
   if(k>0&&k<10){
    // The triceps runs farther down the back of the arm than the
    // belly on the flexor side. Draw a shallow channel between them.
    float shoulder=max(0.f,dot(side,dir));
    // Shift the deltoid upward on elevation, relaxing the underside.
    // The flexor belly shortens toward the shoulder on a tight guard.
    float load=lift*(.66f+.34f*clamp(pressure,0,1));
    float crown=max(0.f,.63f*shoulder+.77f*dir.y);
    nasimPress(nasimLift(f,.26f-.068f*lift,.33f,9.f,upperLen),load*crown,&radius,&slope);
    nasimPress(nasimLift(f,.51f-.08f*curl,.27f,6.f,upperLen),curl*inner,&radius,&slope);
    radius-=.004f*load*max(0.f,-dir.y)*reliefArm(f-.32f,.29f);
    float sweep=reliefArm(f-.54f-.07f*outer,.39f);
    float cap=reliefArm(f-.22f+.08f*shoulder,.32f);
    float hem=reliefArm(f-.69f-.06f*curl,.30f);
    radius+=.001f*(cutFit[0]*cap*shoulder+cutFit[1]*sweep*outer+
      cutFit[2]*hem*max(0.f,-dir.y));
    radius-=.004f*hem*(1.f-outsideFold*outsideFold);
    radius+=.004f*reliefArm(f-.46f+.06f*curl,.31f)*inner;
   }
   if(k>=6&&k<=10){
    // A pair of bias folds converges on the inside of the crook.
    // Tilt the normals with the folds to keep their edges soft.
    float tension=(.45f+.55f*curl)*(1.f-.82f*outer*outer);
    float bias=.09f*z*sign;
    nasimPress(nasimLift(f,.74f-bias,.115f,5.f,upperLen),tension,&radius,&slope);
    nasimPress(nasimLift(f,.84f-bias,.106f,-7.f,upperLen),tension,&radius,&slope);
    nasimPress(nasimLift(f,.935f-.5f*bias,.085f,3.5f,upperLen),tension,&radius,&slope);
    slope*=1.8f;
   }
   if(k>=7&&k<=13){
    radius+=halfSin*arc*.375f*proximity*outer*outer;
    radius+=curl*(.006f*outer-.006f*inner)*reliefArm(f-.98f,.25f);
   }
   radius+=.001f*(form->arm*reliefArm(f-.44f,.40f)
     +form->elbow*reliefArm(f-.87f,.34f)+form->fore*reliefArm(f-1.36f,.49f));
   float plate=max(0.f,x);plate*=plate;plate*=plate;
   if(k>=13&&k<19)radius+=.0035f*plate;
   float tilt=wr*1.3f;
   if(k>=13&&k<=17){
    float crest=reliefArm(f-1.32f,.43f);
    float flute=reliefArm(f-cutFit[5],.34f);
    float thumb=max(0.f,sign*z);
    radius+=crest*(.001f*cutFit[3]*plate-.004f*z*z+.002f*outer);
    radius+=flute*(.001f*cutFit[4]+.005f*thumb*(1.f-.4f*x));
    // Two bevels on a raised plate taper away into a paired tendon
    // near the thumb side of the wrist.
    radius+=flute*(.0037f*reliefArm(fabsf(z)-.36f,.22f)*max(0.f,x)-.0019f*plate);
    tilt-=.016f*plate*crest;
   }
   if(k>=17&&state!=FREE){
    tilt-=.009f*dot(dir,foldAxis)*bend*ease(f,1.69f,1.92f);
   }
   // The proximal leather lip sweeps down from its outer tip.
   if(k>=12&&k<=14)tilt-=.013f*plate;
   if(k>=13&&k<=17){
    float belly=reliefArm(f-1.35f,.32f);
    radius+=belly*(.004f+.004f*sign*z)-.003f*reliefArm(f-1.65f,.23f);
   }
   if(k>=1&&k<19){
    float lateral=max(0.f,dot(dir,side));
    float flexSide=dot(dir,face);
    // Inside the crook, move cloth away from the contact line and
    // flatten the fold. Recover volume on the two sides of the elbow.
    nasimPress(skinFit.cap,.18f+.82f*lateral*lateral,&radius,&slope);
    nasimPress(skinFit.flex,inner*inner-.19f*outer,&radius,&slope);
    nasimPress(skinFit.extend,outer*outer-.14f*inner,&radius,&slope);
    nasimPress(skinFit.tuck,.14f-.64f*inner+.10f*outer,&radius,&slope);
    nasimPress(skinFit.grip,.76f-.65f*flexSide*flexSide+.21f*inner,&radius,&slope);
    tilt+=skinFit.tuck.r*inner*clamp((f-1)*8.f,-1.f,1.f);
   }
   // Radius and axial shift are in the animated limb basis. Transport
   // the tangential part too so that the ridge can move over the seam.
   int col=((i*24+around/2)/around)%24;
   const short *edit=carvedSleeve[pattern][k][col];
   // Shallow relief on padded cloth, full grain at the wrist. Clamp
   // the offset at the crook so it cannot overwhelm the joint profile.
   // Flexion shortens the belly toward the shoulder, carries
   // the elbow point out under the leather and flattens the inner cuff.
   // The muscle axes use the bend plane, never the viewing direction.
   if(k>=2&&k<=15){
    float biceps=reliefArm(f-.54f+.085f*curl,.30f);
    float triceps=reliefArm(f-.46f,.36f);
    float hingePoint=reliefArm(f-1.02f,.17f);
    float fore=reliefArm(f-1.32f,.28f);
    float flank=1.f-outsideFold*outsideFold;
    float load=.42f+.58f*curl;
    radius+=biceps*load*(.0065f*inner+.0038f*flank)
           +triceps*(.0056f*outer-.0019f*flank)
           +hingePoint*curl*(.0068f*outer-.0015f*inner)
           +fore*(.0043f*flank+.0033f*max(0.f,dot(dir,face))*pressure);
    tilt-=.009f*curl*biceps*inner;
   }
   float weight=k<4?.74f:k<11?.30f:k<17?.56f:1.f;
   float dx=edit[0]*.0001f*weight,dz=edit[2]*.0001f*weight;
   radius+=x*dx+z*dz;
   tilt-=edit[1]*.0001f*weight;
   V pt=along(along(center,dir,radius),tangent,tilt);
   V nrm=unit(along(dir,tangent,m[2]-slope+wr*26.f));
   V seam=cross(tangent,dir);
   pt=along(pt,seam,x*dz-z*dx);
   if(k>=4&&k<=17&&outsideFold<0){
    // Impose a sliding contact on the inside of a folded sleeve. Keep
    // the two sides ordered in the bisector plane, even at full flex.
    float alongArm=dot(sub(pt,joint),hinge);
    float signY=y<0?-1.f:1.f;
    float limit=.14f*halfCos*fabsf(y)-signY*alongArm;
    if(limit>0)pt=along(pt,hinge,signY*limit*ease(-outsideFold,0.f,.45f));
   }
   if(k>10&&k<20){
    // Rotate the skinned section, including its UV seam and normal,
    // around its own centre. The wrist rim remains in the palm frame.
    pt=add(center,nasimRotate(sub(pt,center),tangent,skinFit.twist));
    nrm=nasimRotate(nrm,tangent,skinFit.twist);
   }
   now[i]=(SleevePoint){pt,nrm,i/(float)around,f};
   float oldX=x;x=oldX*cosine-z*sine;z=z*cosine+oldX*sine;
  }
 }
 // Fair the sleeve lengthwise across the point of the elbow. Use
 // the original neighbours on both sides so the crease stays centred.
 // Leave the rigid bracer lip and shoulder binding untouched.
 for(int i=0;i<around;i++){
  V before=cloth[0][i].point;
  for(int j=1;j<n-1;j++){
   int k=large?j:cheap?low[j]:medium[j];
   V here=cloth[j][i].point;
   if(k>=8&&k<=12){
    V mid=between(before,cloth[j+1][i].point,.5f);
    float w=k==10?.61f:k==9||k==11?.46f:.23f;
    cloth[j][i].point=between(here,mid,w*(cheap?.63f:1.f));
   }
   before=here;
  }
 }
 for(int j=0;j<n;j++)cloth[j][around].point=cloth[j][0].point;
 // Derive the lighting from the actual posed surface. Blend toward
 // the radial hint where the cloth pinches on the inside of the joint.
 for(int j=0;j<n;j++){
  SleevePoint *now=cloth[j],*prev=cloth[j?j-1:0],*next=cloth[j==n-1?j:j+1];
  int k=large?j:cheap?low[j]:medium[j];
  int to=around/5;
  for(int i=0;i<=around;i++){
   V span=sub(now[i==around?1:i+1].point,now[i?i-1:around-1].point);
   V length=sub(next[i].point,prev[i].point);
   V surface=unit(cross(span,length));
   float align=dot(surface,now[i].n);
   V nrm=now[i].n;
   if(align>0)nrm=unit(between(nrm,surface,.76f*ease(align,0,.56f)));
   now[i].n=nrm;
   V pt=now[i].point;
   if(i&&j&&(!cheap||dot(add(nrm,prev[i].n),sub(eye,pt))>-.86f)){
    int plateFace=i<=to||i>around-to;
    int mat=246;
    int tint=player?(k<=5?0x233853:0x1c293b):0x30242b;
    if(k>=13){
     mat=241;tint=player?0x664033:0x492c22;
     if(plateFace){
      tint=rear&&player?0x8d6943:player?0x594533:0x59483a;
      mat=246;
     }
     if(k==13||k==19){mat=241;tint=rear?trim:0x95643a;}
     if(k==20){mat=249;tint=0xac8b76;}
    }
    if(k==7||k==9||k==11)tint=player?0x203449:0x342833;
    if(k>=13&&k<=18&&plateFace){mat=241;tint=player?0x502e22:0x473327;}
    if(k==5&&player&&large)tint=0x162539;
    if(player){
     if(k<=12){
      tint=k<5?0x1c3151:k==5?0x394e7a:k==11?0x978566:0xb4a384;
      mat=k==5?237:242;
     }else if(k==13||k==19){
      tint=k==13?0xd4a155:0x945c2b;mat=255;
     }else if(k<=18&&plateFace){
      tint=rear?0x7d5237:0x293e57;mat=241;
     }
    }
    if(!player&&state!=LESSON&&k<=12){
     tint=((int[]){0x732e1d,0xc15750,0x7e95a2,0xaddbc1,0x5d3822,0x322544,0x9f1936})[ch];
     mat=k==5?(ch==1||ch==6?239:ch==2||ch==4?240:237):242;
    }
    if(k>=14&&k<=18&&plateFace){
     tint=dye(form->vambrace,i==1||i==around?1.5f:1.f);
     if(k==14)mat=242;
    }
    if(k==5||k==6){
     if(k==6){tint=pattern==6?0x64435d:0xe4b76f;mat=255;}
     else {mat=pattern==1||pattern==5?240:pattern==2||pattern==7?239:237;}
    }
    if(k==15&&plateFace&&pattern!=6){mat=pattern==7?239:237;}
    // Baked-in contact shade. As the wrist pulls back, the cloth
    // darkens inside the elbow, under the cap and under the bracer.
    // Vertex lighting alone loses the fold on a sunlit ivory sleeve.
    if(k<5)tint=dye(tint,.57f+.085f*k);
    if(k>=7&&k<=12){
     float crease=max(0.f,-dot(nrm,outside));
     float core=k==9||k==10?1.f:k==8||k==11?.76f:.36f;
     float occlusion=curl*core*crease*(.50f+.16f*pressure);
     tint=dye(tint,1.f-occlusion-(k==12?.17f:k==7?.12f:0.f));
    }
    if(k==19&&player){
     // A fitted leather binding with narrow edge piping. Gold crosses
     // the hand at the seam only, leaving wrist orientation readable.
     mat=241;tint=plateFace?0x543329:0x402522;
    }
    if(k==20)tint=dye(tint,.57f);
    SleevePoint a=prev[i-1],b=prev[i],c=now[i],d=now[i-1];
    sew(a,b,c,d,tint,mat);
    // Layla's two-turn signal. Stitch both loops directly onto the
    // deformed bracer so no free tail can cross the hands in the reply.
    if(state==FREE&&large&&player&&!rear&&k==17){
     V n0=unit(add(a.n,d.n)),n1=unit(add(b.n,c.n));
     float shift0=.076f*sinf(6.283185f*a.u),shift1=.076f*sinf(6.283185f*b.u);
     for(int wrap=0;wrap<2;wrap++){
      V left[5],right[5];
      const float depth[5]={.0013f,.003f,.004f,.003f,.0013f};
      const int yarn[4]={0x184462,0x338db3,0x51b0c8,0xc89a55};
      for(int strand=0;strand<5;strand++){
       float t=.10f+.46f*wrap+.082f*strand;
       left[strand]=along(between(a.point,d.point,t+shift0),n0,depth[strand]);
       right[strand]=along(between(b.point,c.point,t+shift1),n1,depth[strand]);
       if(strand)plane(left[strand-1],right[strand-1],right[strand],left[strand],unit(add(n0,n1)),yarn[strand-1],255);
      }
     }
    }
    if(large&&k==19&&player){
     // Continuous, slightly slanted cuff welts follow the actual sleeve
     // surface, including the correction against the hilt.
     V u=unit(add(a.n,b.n)),q=unit(add(c.n,d.n));
     V l=along(between(a.point,d.point,.18f),u,.0007f);
     V h=along(between(b.point,c.point,.18f),u,.0007f);
     V l1=along(between(a.point,d.point,.32f),q,.0007f);
     V h1=along(between(b.point,c.point,.32f),q,.0007f);
     plane(l,h,h1,l1,unit(add(nrm,a.n)),0xc88f50,255);
    }
    if(large&&k>=14&&k<=18&&(i==to||i==around-to)){
     V l=along(b.point,b.n,.001f),h=along(c.point,c.n,.001f);
     V span=mul(unit(cross(nrm,ulna)),.0016f);
     plane(sub(l,span),add(l,span),add(h,span),sub(h,span),nrm,trim,255);
    }
   }
   // Turn the cuff inward under the glove. Its rim can be seen
   // edge-on during pronation, even when both hands hold the hilt.
   if(i&&k==20){
    V hub=along(wrist,ulna,.014f);
    V a=unit(add(now[i-1].n,ulna)),b=unit(add(nrm,ulna));
    put(now[i-1].point,a,0x865d45,249,0,0);
    put(pt,b,0x865d45,249,1,0);
    put(hub,ulna,0x79523d,249,.5,1);
   }
  }
  if(large&&k==16){
   // A single offset compass rose at the high point of the left bracer.
   V ctr=along(now[0].point,now[0].n,.0017f);
   if(rear&&player)azulejo(ctr,now[0].n,ulna,unit(cross(ulna,now[0].n)),.0165f,trim);
  }
 }
}
// Project a small clearance correction onto the elbow swivel circle. This
// keeps both segment lengths intact and leaves the sword and wrist immobile.
static V bracerClearance(V start,V joint,V wrist,V neck,V lateral,V front,
                        V opposite,Pose sword){
 V axis=unit(sub(wrist,start));
 V mid=along(start,axis,dot(sub(joint,start),axis));
 float radius=len(sub(joint,mid));
 if(radius<.018f)return joint;
 V radial=unit(sub(joint,mid));
 V normalAway=unit(sub(wrist,sword.hand));
 for(int pass=0;pass<2;pass++){
  V offset=zero;
  // Approximate the breastplate by a tapered, tilted elliptical section.
  // Test the biceps, elbow, and inside rim of the vambrace.
  loop(k,4){
   V pt=k==0?between(start,joint,.61f):between(joint,wrist,(k-1)*.32f);
   float drop=neck.y-pt.y;
   if(drop>-.055f&&drop<.82f){
    V section=along(neck,front,-sword.lean*clamp(drop/.61f,0.f,1.f));
    V radialPt=sub(pt,section);
    float x=dot(radialPt,lateral),z=dot(radialPt,front);
    float fit=.274f-.036f*ease(drop,.28f,.62f);
    float gap=fit-sqrtf(x*x+1.42f*z*z);
    if(gap>0){
     V push=unit(add(mul(lateral,max(.045f,x)),mul(front,max(.022f,z)*1.42f)));
     offset=along(offset,push,gap*(k==1?.56f:.79f));
    }
   }
   if(k<2)continue;
   // Protect the other hand and the leather around the pommel on cross-cuts.
   V ptOff=sub(pt,sword.hand);
   V toAxis=along(ptOff,sword.axis,-clamp(dot(ptOff,sword.axis),-.28f,.15f));
   float dist=len(toAxis);
   if(dist<.107f)offset=along(offset,unit(along(toAxis,normalAway,.012f)),.107f-dist);
   V away=sub(pt,opposite);float space=len(away);
   if(space<.136f)offset=along(offset,unit(away),.136f-space);
  }
  V tangent=cross(axis,radial);
  float delta=dot(offset,tangent);
  if(fabsf(delta)<.0002f)break;
  float slope=delta/sqrtf(radius*radius+6.f*delta*delta);
  radial=unit(along(radial,tangent,slope));
  joint=along(mid,radial,radius);
 }
 return joint;
}
// The count rides the first phrase. The elbow leads the lift and the
// fingers soften before the hand returns to the side.
static float offerHand(int lead){return lead?ease(age,98,136)*(1-ease(age,193,249)):0;}
static float countHand(int lead){return lead?ease(age,117,137)*(1-ease(age,158,185)):0;}
static Pose atRest(Pose p,V neck,V rt,int j){
 if(state!=FREE)return p;
 float sign=j?1:-1;
 V outside=mul(rt,sign),front=cross(up,rt);
 int lead=sign>0;
 float t=age;
 float breath=sinf(.039f*t+.7f*sign);
 float wait=1-ease(t,23,97);
 float offer=offerHand(lead);
 float count=countHand(lead);
 float answer=lead?pulse(t,169,199,229):0;
 // The trailing hand settles first. Keep both elbows loose, with the
 // leading palm ready to turn up into the answering gesture.
 float hold=lead?1-ease(t,45,112):1-ease(t,6,67);
 float recover=lead?pulse(t,183,241,312):0;
 V wrist=along(rise(neck,-.694f+.079f*hold+.014f*recover+.006f*breath),outside,.280f+.011f*hold+.012f*sign);
 wrist=along(wrist,front,.088f+.162f*hold+.043f*recover+.014f*breath);
 V raised=along(along(rise(neck,-.209f+.021f*count-.034f*answer),outside,.151f-.056f*answer),front,.409f-.102f*answer);
 // Two beats to match the count. The forearm settles between the
 // two syllables, then rolls back to a listening pose.
 raised=rise(raised,.015f*pulse(t,119,129,138)+.009f*pulse(t,138,147,157));
 // The elbow carries the hand out of the guard in an arc before
 // the count. Keep the palm clear of the cuirass on its way down.
 float lift=lead?pulse(t,98,119,138):0;
 float lower=lead?pulse(t,193,222,249):0;
 wrist=between(wrist,raised,offer);
 wrist=along(along(wrist,outside,.036f*lift+.019f*lower),front,.034f*lift+.044f*lower);
 wrist=along(wrist,outside,.048f*pulse(t,102,124,145));
 p.hand=add(p.hand,sub(wrist,gripWrist(p,j)));
 return p;
}
static V armRoot(V socket,V wrist,V front){
  if(state==FREE)return rise(socket,-.011f+.017f*ease(wrist.y-socket.y,-.5f,-.12f));
  float reach=len(sub(wrist,socket));
  float drive=ease(reach,.438f,.787f);
  V root=along(socket,unit(sub(wrist,socket)),.081f*drive);
  root=along(root,front,.013f*drive);
  // Elevate the clavicle into the top guard and let it settle with a
  // low wrist. Both the solver and the mesh use this shoulder location.
  root=rise(root,.021f*ease(wrist.y-socket.y,-.04f,.38f)-.009f*ease(socket.y-wrist.y,.09f,.42f));
  // End-range scapular glide before the elbow reaches full extension.
  float extra=len(sub(wrist,root))-.631f;
  root=along(root,unit(sub(wrist,root)),clamp(extra*.89f,0.f,.052f));
  return root;
}
// Solve a given pair of wrist targets once for the collision hull,
 // sleeve and shoulder plates in the same pose.
static V linkedElbow(Pose p,V neck,V crossDir,int j,int low,V wrist,V other){
  float sign=j?1.f:-1.f;
  V front=cross(up,crossDir),outside=mul(crossDir,sign);
  V socket=along(rise(neck,-.097f),outside,.192f);
  V root=armRoot(socket,wrist,front);
  if(state==FREE){
   float offer=offerHand(j);
   V axis=unit(sub(wrist,root));
   V pole=along(rise(mul(outside,.35f),-1.f),front,-.78f+.55f*offer);
   V bend=unit(along(pole,axis,-dot(pole,axis)));
   float d=len(sub(wrist,root)),proj=.5f*(d+.01962f/d);
   return along(along(root,axis,proj),bend,sqrtf(max(.0016f,.342f*.342f-proj*proj)));
  }
  Pose grip=handRoll(gripFrame(p),j);
  V palm=unit(sub(rolledKnuckle(grip,j),wrist));
  V joint=armJoint(root,wrist,outside,front,mul(grip.side,sign),palm,ease(wrist.y-neck.y,-.4,.08));
  if(!low)joint=bracerClearance(root,joint,wrist,neck,outside,front,other,p);
  return joint;
}
static V elbowFor(Pose p,V neck,V crossDir,int j,int low){
 return linkedElbow(p,neck,crossDir,j,low,gripWrist(p,j),low?zero:gripWrist(p,1-j));
}
static V dressedElbow(int id,Pose p,V neck,V crossDir,int j,int low);
#include "gestures.h"
// A change of pressure turns the soft part of the sleeve around the
// shoulder-wrist line. The bend radius and both end points stay fixed.
// Keep this in the cloth pass, after the rigid two-actor solve.
static float sleeveRoom(int id,int hand);
static V sleeveYield(int id,V root,V joint,V wrist,V outside,float pressure,int hand){
 if(state!=PLAY && state!=FINALE)return joint;
 V axis=unit(sub(wrist,root));
 V mid=along(root,axis,dot(sub(joint,root),axis));
 V radius=sub(joint,mid),tangent=cross(axis,radius);
 float r2=dot(radius,radius);
 if(r2<.0004f)return joint;
 // The support elbow opens slightly later. The sword arm carries the
 // higher load. Fade out on straight arms and at the top of a bend.
 float cue=ease(pressure,.22f,.91f)*(hand?.013f:.010f);
 if(cue<=0)return joint;float step=cue*sleeveRoom(id,hand)*dot(tangent,outside)/(r2+.004f);
 V arc=along(radius,tangent,step);
 return along(mid,arc,1.f/sqrtf(1.f+step*step));
}
static void arms(Pose originalPose,V neck,V crossDir,int hi,int id,int metal,int gold){
 int player=!id;
 Pose p=originalPose;V front=cross(up,crossDir);
 int close=player&&hi,trim=player?0xc08c51:gold;
 // Keep sculpted knuckles at close range. Reduce only the tessellation
 // of distant gloves in finishes or large encounters.
 float gripDistance=len(sub(eye,p.hand));
 float detailRange=state==FINALE||(state==PLAY&&count>=3)?2.45f:3.8f;
 int handDetail=player?(gripDistance<detailRange):(!cheap&&gripDistance<2.35f);
 if(state==PLAY)handDetail=gripDistance<(count>=3?1.9f:2.6f);
 loop(j,2){
  float sign=j?1.f:-1.f;
  V outside=mul(crossDir,sign);
  V socket=along(rise(neck,-.097f),outside,.192f);
  p=atRest(originalPose,neck,crossDir,j);
  // The support hand releases first. Both elbows open toward the stone,
  // while the sword settles beside the dominant hand.
  float loose=fallWeight(id);
  if(loose>.32f||(!j&&handHold(id)>0)){
   float settle=ease(loose,.32f,.89f);
   V startWrist=gripWrist(p,j);
   V rest=along(along(rise(neck,j?-.58f:-.52f),outside,j?.252f:.339f),front,-.086f);
   // The free palm pushes against the stone. Avoid raising both
   // hands in lockstep while the sword arm is still trailing.
   float press=!j?handHold(id):0;
   V wrist=between(startWrist,rest,settle);
   if(press>0){
    // Blend the solved wrist once. Blending both the goal and the blend
    // fraction made it overshoot when the fingers let go of the floor.
    wrist=between(wrist,unrollPoint(supportPoint(id,1),folds[id]),press);
   }
   V elbowRest=along(along(rise(socket,-.248f),outside,j?.154f:.107f),front,-.071f);
   V joint=between(dressedElbow(id,p,neck,crossDir,j,cheap),elbowRest,settle);
   if(press>0){
    FallFrame floor=folds[id];
    V stone=unrollDir(up,floor);
    V point=unrollDir(dir(mob[id].ang-ground[id].returnYaw*ease(ground[id].rising,7,29)-.57f),floor);
    V plant=unit(along(point,stone,-.14f));
    V axis=unit(between(unit(sub(wrist,joint)),plant,press));
    V toward=elbow(socket,wrist,along(outside,front,-.55f),.328f);
    joint=between(joint,toward,press);
    V thumb=unit(between(unit(cross(axis,outside)),unit(cross(axis,stone)),press));
    gestureHand(wrist,unit(sub(wrist,joint)),axis,thumb,sign,.48f+.45f*press,.12f*(1-press),1,1,0);
   }else offeredGlove(wrist,unit(sub(wrist,joint)),outside,sign,.48f,.12f);
   cloakArm(socket,joint,wrist,outside,outside,id,close,!j,trim,zero,0.f);
   continue;
  }
  float pressure=gripForce(j,id);
  V joint=dressedElbow(id,p,neck,crossDir,j,cheap);
  V wrist=state==FREE?gripWrist(p,j):fittedGrip(p,j,pressure,joint,state==STUDY?2:handDetail);
  V root=armRoot(socket,wrist,front);
  // The sleeve starts under the shoulder, with room for the clavicle to
  // protract on long thrusts. The palm stays attached to the hilt.
  V start=between(socket,root,.62f);
  // Keep the triceps on the outside of the shoulder seam as the hand
  // reaches across the sternum. Shift the sleeve, not the wrist target.
  float inward=dot(sub(start,socket),outside);
  start=along(start,outside,.009f-min(0.f,inward));
  if(state==FREE){
   offeredGlove(wrist,unit(sub(wrist,joint)),outside,sign,offerHand(j),countHand(j));
   cloakArm(start,joint,wrist,outside,outside,id,1,!j,trim,zero,0.f);continue;
  }
  Pose grip=handRoll(gripFrame(p),j);
  V knuckle=rolledKnuckle(grip,j);
  joint=sleeveYield(id,start,joint,wrist,outside,pressure,j);
  cloakArm(start,joint,wrist,outside,mul(grip.side,sign),id,close||(!cheap&&hi),!j,trim,unit(sub(knuckle,wrist)),pressure);
 }
}
