#include "nasimsculpt.h"
// Cross-sections of eight museum figures. Reconstruct a continuous
// surface at each level of detail, including the duplicate seam.
static inline float nasimContour(int id,int row,float u){
 int model=!id?0:id==1?1+ch:1+(ch+id)%7;
 float a=(u-floorf(u))*48.f;
 int k=(int)a;
 const short *ring=nasimRelief[model][row];
 return .0001f*(ring[k%48]+(ring[(k+1)%48]-ring[k%48])*(a-k));
}
// Elliptical armor sections use the character's rotating chest frame.
// Nonuniform cross sections keep plates clear of the hilt in two-handed guards.
static inline V armorAt(V origin,V fw,V rt,float x,float y,float z){
 return along(along(rise(origin,y),fw,z),rt,x);
}
// Eight-point gilded inlay with a smaller enamel center.
static void inlay(V center,V normal,V tangent,float r,int gold){
 V prev=rise(center,r);
 for(int k=1;k<=16;k++){
  float theta=TAU*k/16.f,rad=k%2?r*.57f:r;
  V next=along(rise(center,cosf(theta)*rad),tangent,sinf(theta)*rad);
  V pivot=along(center,normal,.005f);
  put(prev,normal,gold,255,0,0);put(next,normal,gold,255,0,0);put(pivot,normal,k%2?0xffdda0:0x985320,255,0,0);
  prev=next;
 }
 V p=along(center,normal,.006f),s=mul(tangent,.28f*r);
 plane(rise(p,r*.28f),add(p,s),rise(p,-r*.28f),sub(p,s),normal,0x137770,255);
}
static V hemCheck(int id,V point);
// Shared tailoring. The upper section follows the moving shoulder girdle.
// Below the sash a dart opens over the high knee instead of carrying a rigid
// ring of metal all the way around the legs.
static _Thread_local Pose tailorPose;
static V knees[N+1][2],sockets[N+1][2],bootPos[N+1][2];
typedef struct{V p,n;float u,vv;} RobePoint;
static void robePatch(RobePoint a,RobePoint b,RobePoint c,RobePoint d,int tint,int mat){
 #define RP(q) put(q.p,q.n,tint,mat,q.u,q.vv)
 RP(a);RP(b);RP(c);RP(a);RP(c);RP(d);
 #undef RP
}
// Use a small initial clearance during the blend so an unloaded
// panel does not jump out as soon as the knee begins to lift.
static V overKnee(V q,V centre,float load,int row){
 loop(m,2){
  V shaft=sub(m?bootPos[1][1]:sockets[1][1],centre);
  float t=clamp(dot(sub(q,centre),shaft)/max(.00001f,dot(shaft,shaft)),0.f,1.f);
  V c=along(centre,shaft,t),d=sub(q,c);
  float r=m?.109f+.028f*load:.124f+.024f*load;
  if(dot(d,d)<r*r)q=along(c,unit(rise(d,.0002f)),r);
 }
 q.y=max(.027f+.005f*row,q.y);
 return hemCheck(1,q);
}
// Interleave one course along the leading vent only. Match the
// neighbouring triangles at both ends and carry trim over the same arc.
static RobePoint bendCourse(RobePoint grid[][49],int j,int k,V centre,float load){
 RobePoint low=grid[j-1][k],high=grid[j][k];
 RobePoint mid={between(low.p,high.p,.5f),unit(add(low.n,high.n)),(low.u+high.u)*.5f,(low.vv+high.vv)*.5f};
 if(load<=0.f)return mid;
 float span=len(sub(high.p,low.p));
 V a=unit(sub(high.p,grid[j-2][k].p));
 V b=unit(sub(grid[j+1][k].p,low.p));
 V q=along(mid.p,sub(a,b),.137f*span);
 mid.p=overKnee(between(mid.p,q,load),centre,load,j-1);
 return mid;
}
static int dye(int c,float k){
 return ((int)((c>>16)*k)<<16)|((int)(((c>>8)&255)*k)<<8)|(int)((c&255)*k);
}
static inline int loomDye(int c,float k){
 int r=(int)((c>>16)*k),g=(int)(((c>>8)&255)*k),b=(int)((c&255)*k);
 return (min(r,255)<<16)|(min(g,255)<<8)|min(b,255);
}
#include "courtcaps.h"
#include "bodyClay.h"
// Absolute OBJ vertices are packed relative to the neutral block, in its
// local frame. The seam wraps at 48. Sample all three axes so changes
// of grain, irregular hems and asymmetric folds survive a change of LOD.
static inline V bodyStroke(const short row[48][3],int sample,int slices){
 int scaled=sample*48, i=scaled/slices;
 const short *a=row[i%48],*b=row[(i+1)%48];
 float t=(scaled-i*slices)/(float)slices;
 return v(.0001f*(a[0]+t*(b[0]-a[0])),.0001f*(a[1]+t*(b[1]-a[1])),.0001f*(a[2]+t*(b[2]-a[2])));
}
// Turn a strip of bronze around the supporting leather. Vary the
// section normals across the roll so the edge lights on movement.
static RobePoint gildEdge(RobePoint a,RobePoint b,int cut){
 static const float offset[]={0,.0013f,.0015f,0};
 float t=((float[]){0,.27f,.72f,1})[cut];
 V n=unit(between(a.n,b.n,t)),alongArm=unit(sub(b.p,a.p));
 V normal=unit(along(n,alongArm,((float[]){-.67f,-.12f,.47f,.91f})[cut]));
 return (RobePoint){along(between(a.p,b.p,t),n,offset[cut]),normal,a.u*.34f+.025f,t*.036f+.20f};
}
static void capRoll(RobePoint *a,RobePoint *b,int k,int decorated){
 if(!decorated){
  // Bake the rolled edge across the original two triangles in combat.
  RobePoint p=a[k-1],q=b[k-1],r=b[k],s=a[k];
  int shade=0x613515,glint=k==8?0xeebb71:0xd69e54;
  put(p.p,p.n,shade,241,p.u,p.vv); put(q.p,q.n,shade,241,q.u,q.vv);
  put(r.p,r.n,glint,241,r.u,r.vv);
  put(p.p,p.n,shade,241,p.u,p.vv); put(r.p,r.n,glint,241,r.u,r.vv);
  put(s.p,s.n,glint,241,s.u,s.vv);
  return;
 }
 RobePoint p=gildEdge(a[k-1],a[k],0),q=gildEdge(b[k-1],b[k],0);
 for(int j=1;j<=3;j++){
  RobePoint r=gildEdge(a[k-1],a[k],j),s=gildEdge(b[k-1],b[k],j);
  int tint=((int[]){0,0x63391d,0xc18b47,0x84542f})[j];
  robePatch(p,q,s,r,tint,241);
  p=r;q=s;
 }
}
// The atlas is mirrored. Use a single upright pass from the neck
// down to the arm so every row overlaps the row below.
static void steelRow(RobePoint *a,RobePoint *b,int i,int steps,int k){
 static const float y[]={.245f,.404f,.544f,.651f,.747f,.816f};
 RobePoint p=a[k-1],q=b[k-1],r=b[k],s=a[k];
 float u=5.f/steps;
 p.u=s.u=u*(i-1);q.u=r.u=u*i;
 p.vv=q.vv=y[k-9];r.vv=s.vv=y[k-8];
 robePatch(p,q,r,s,0x302e2d,240);
}
// A raised rosette with a dark blue enamel field, keyed to the
// cap normal so its rim stays seated on a forward-reaching arm.
static void mantleClasp(RobePoint base){
 V n=base.n,side=unit(cross(n,up)),other=cross(side,n);
 V p=along(base.p,n,-.0023f);
 V last=other;
 for(int i=1;i<=16;i++){
  V radial=add(mul(side,sinf(TAU*i/16)),mul(other,cosf(TAU*i/16)));
  V o=along(p,n,.0035f);
  V a=along(along(p,n,-.008f),last,.018f),b=along(along(p,n,-.008f),radial,.018f);
  V c=along(o,radial,.018f),d=along(o,last,.018f);
  V mid=unit(add(last,radial));
  plane(a,b,c,d,mid,0x391f1c,255);
  V point=along(p,n,.006f);
  V x=along(point,last,.015f),y=along(point,radial,.015f);
  plane(d,c,y,x,unit(add(n,mid)),i%2?0xad6a31:0xd29b50,255);
  float l=(i%2?.013f:.006f),r=.019f-l;
  V e=along(point,last,l),f=along(point,radial,r);
  plane(x,y,f,e,n,0x142d31,255);
  put(e,n,0xb36e36,255,0,0);put(f,n,0xffdb8a,255,0,0);
  put(along(point,n,.004f),n,0x976438,255,0,0);
  last=radial;
 }
 tube(along(p,n,.008f),along(p,n,.01f),.0045f,.0035f,0x159189,7);
}
// Share a little of the coat's twist with the strap. Transport its
// resting direction with the upper arm so a lateral reach cannot
// collapse the projected seam and flip the crest toward the face.
static V mantleEdge(V high,V out,V hipSide){
 if(state!=FINALE){
  V hint=rise(out,.48f*ease(fabsf(dot(out,high)),.81f,.98f));
  return unit(along(hint,high,-dot(hint,high)));
 }
 V strap=unit(between(out,hipSide,.35f));
 return sleeveRay(up,high,strap);
}
static void mantle(int id,V neck,V fw,V rt,V pelvis,int field,int trim,int fine){
 // Domed shoulder mantle, edge-bound on the bias. The shoulder advances
 // with the arm but the medial seam stays anchored against the collar.
 int steps=fine?(state==STUDY?40:16):cheap?(id==1?8:6):12;
 if(ch==2&&state!=LESSON&&cheap)steps=id==1?12:8;
 int detailedCap=!id&&(state==STUDY||state==FREE);
 if(detailedCap&&state!=STUDY)steps=20;
 for(int j=0;j<2;j++){
  V out=mul(rt,j?1:-1),socket=along(rise(neck,-.097f),out,.192f);
  V wrist=gripWrist(atRest(tailorPose,neck,rt,j),j);
  V start=between(socket,armRoot(socket,wrist,fw),.62f);
  start=along(start,out,.009f-min(0.f,dot(sub(start,socket),out)));
  V elbow=dressedElbow(id,atRest(tailorPose,neck,rt,j),neck,rt,j,cheap);
  V high=unit(sub(start,elbow));
  // The shoulder guard floats on its straps. Let the crown take only
  // part of the arm swing while the rim tracks the deltoid underneath.
  float raised=ease(-high.y,-.96f,.36f);
  V suspension=along(up,high,-high.y);
  V roll=mul(suspension,.034f+.026f*raised);
  V edge=mantleEdge(high,out,mul(pelvis,j?1:-1));
  V front=unit(cross(edge,high));if(!j)front=mul(front,-1);
  // The sword arm wears a bound textile shoulder. The other carries a
  // deep scalloped spaulder, pivoted about the actual upper arm.
  int river=ch==2&&state!=LESSON;
  int plate=id?(!cheap&&(ch==4||ch==0||ch==6||(j&&ch==2))):1;
  const TirazForm *form=tirazForm(id);
  int model=(int)(form-courtForms);
  // Khalid leaves the sword shoulder free.
  if(model==6&&id==1&&j==1)continue;
  const CapCourse *cap=shoulderCourses[form-courtForms];
  int leather=id==1?((int[]){0x682e22,0x522246,0x284360,0x164444,0x56392a,0x302d3c,0x5d1d31})[ch]:id?0x493434:0x45281f;
  // Fit the sleeve head to the upper arm, then draw the inner crown
  // toward the clavicle. Both the moving lames and the bound sleeve
  // share this surface, including its seam on the back of the arm.
  // Normal slope and attachment weight along the upper arc.
  static const float pitch[]={-.15,-.13,-.10,-.09,-.2,-.06,-.05,-.18,.02,.20,.54,.92,2.3,4};
  static const float seamWeight[]={0,0,0,0,0,0,0,0,0,.08,.23,.47,.78,1};
  const int basic[]={0,1,2,6,9,10,11,13};
  int detailed=plate&&(!cheap||fine);
  int rows=detailed?14:8;
  RobePoint shoulderGrid[41][14];
  V topSeam=along(rise(neck,-.012f),out,.134f);
  V draw=sub(topSeam,along(start,high,.001f*cap[13].height));
  draw=capped(sub(draw,roll),.093f);
  for(int i=0;i<=steps;i++){
   RobePoint *now=shoulderGrid[i];
   float t=i/(float)steps,x=sinf(TAU*t),z=cosf(TAU*t);
   V ray=add(mul(edge,x),mul(front,z));
   float exposure=ease(x,-.49f,.84f);
   // Higher inner edge frees the armpit. The lateral binding
   // descends along the deltoid into the outer sleeve seam.
   float slope=.013f*z+.038f*(1-exposure)-(plate?.030f:.013f)*exposure;
   float fluting=plate?.0032f*cosf(TAU*6*t):.004f*sinf(TAU*5*t+.7f);
   float trimArc=.017f*exposure*(.5f+.5f*cosf(TAU*4*t));
   if(!id)trimArc=exposure*(.004f+.008f*cosf(TAU*4*t));
   loop(k,rows){
    int idx=detailed?k:basic[k];
    float elevation=.001f*cap[idx].height;
    float dome=seamWeight[idx],flap=1-ease(elevation,-.09f,.059f);
    float radius=.001f*cap[idx].radius+fluting*(1-dome)+.004f*flap;
    float lower=1-ease(elevation,-.108f,.019f);
    radius-=.007f*lower+.005f*max(0.f,-x);
    radius+=.005f*exposure*pulse(elevation,-.07,.002,.071);
    // Round the anterior lobe on a forward reach, release the
    // trailing edge into the triceps. Keep the armhole seam attached.
    float flex=clamp(dot(sub(elbow,start),fw)*3.4f,-1.f,1.f);
    float lobe=pulse(elevation,-.101f,-.033f,.067f);
    radius+=lobe*(.008f*exposure+.008f*z*flex-.004f*x*z);
    if(plate)radius+=exposure*.005f*(1-dome);
    if(!id){
     // Raised ridgeline, tucked at the rear and long on the shield arm.
     float ridged=(1-dome)*exposure;
     radius+=ridged*((j?.004f:.017f)+.007f*pulse(elevation,-.006f,.029f,.067f));
     radius-=fluting*(1-dome)*.68f;
    }
    // Give the deltoid its greater front-to-back depth. Ease
    // the padded outside into the upper arm near the bottom.
    radius+=(.004f*z*z-.005f*x*x)*(1-dome)*ease(elevation,-.105f,-.032f);
    float length=elevation+slope*flap-trimArc*lower;
    if(!id)length+=(j?.014f:-.017f)*lower*exposure+.017f*exposure*dome;
    float wing=.001f*form->wing[j];
    float sweep=exposure*(1-dome);
    float chine=reliefArm(elevation-.024f,.054f);
    // Push the crest out over the shoulder and fold the lower
    // plates in against the arm. The two cuts are independent.
    length+=sweep*(chine*(wing+.004f)-lower*.001f*form->drop[j]);
    radius+=sweep*(wing*(.54f+.46f*chine)+.012f*chine*x*x-.010f*lower);
    // Carry the source shoulder out onto the convex sleeve head.
    // The inside edge shares the old socket and the top meets the collar.
    int band=15+(idx*6)/13;
    float capTurn=(j?1.f:-1.f)*t;
    radius+=.46f*nasimContour(id,band,capTurn)*sweep;
    // Fit the outside of the cap as an ovoid. Its greatest width sits
    // just above the lower lames, tapering back to the upper arm.
    float round=reliefArm(elevation+.012f,.106f);
    float contour=(1-dome)*exposure;
    float flare=plate?.011f:.006f;
    radius+=contour*(flare*round-.009f*lower);
    radius-=sweep*(.010f*chine*x*x+.56f*wing);
    if(!id)radius-=contour*(j?.003f:.014f);
    // Ease the rounded cap into the back of the upper arm.
    length-=exposure*(1-raised)*(.015f*round+.015f*max(0.f,-z));
    radius-=.007f*exposure*round*(1-dome);
    // Cut the prince's sword shoulder low for extension. The shield
    // side retains one sweeping bronze ridge. Nadir's coat has two
    // outward-facing crescent flanges, tapering under each raised arm.
    if(river&&!id){
     radius-=exposure*(1-dome)*(j?.013f:.005f);
     length-=exposure*(1.f-raised)*(.013f*dome+(j?-.013f:.012f)*lower);
     radius+=.007f*fabsf(z)*pulse(elevation,-.064f,-.004f,.060f);
    }
    if(!id||(river&&id==1)){
     float hug=exposure*(1-dome);
     radius-=hug*(.011f+.006f*lower);length+=hug*.011f*lower;
    }
    if(river&&id){
     // Redistribute the crown over several courses. Let it turn over
     // into the clavicle instead of meeting the arm at a right angle.
     static const float curve[]={.077f,.080f,.083f,.085f,.088f,.091f,
       .097f,.099f,.101f,.098f,.083f,.061f,.034f,0};
     float lift=exposure*(1-dome);
     float ridge=lift*reliefArm(elevation+.014f,.096f);
     float target=curve[idx]+(.005f*z*z+.003f*z*flex)*(1-dome);
     target+=ridge*(id==1?.012f-.005f*raised:.004f);
     radius+=(target-radius)*(.67f*exposure+.13f);
     length+=lift*((id==1?.004f:0.f)-.54f*chine*wing);
     length-=lower*exposure*(id==1?.016f:.005f);
     if(idx>=10)length+=dome*(1-dome)*.024f;

    }
    // Roll the pauldrons in at the crown without narrowing the cuff.
    // Take the bulk out of the outer crown. Upper courses overlap
    // toward the neck. The inner seam stays on the sleeve cap.
    float crown=ease(elevation,-.093f,.027f);
    float sideSkin=exposure*crown;
    float bevel=pulse(elevation,-.066f,-.012f,.045f);
    float mass=id?(model==5?.89f:model==1?.92f:.81f):(j?.79f:.75f);
    radius*=1.f+(mass-1.f)*sideSkin;
    // Taper towards the rear strap, relieving the leading point of
    // the sword arm. Retain a stepped lip over the upper triceps.
    float leatherCut=!id&&j;
    float rear=max(0.f,-z);
    radius-=.009f*rear*exposure*(1-dome)*crown;
    length-=sideSkin*(1-.47f*raised)*((id?.013f:.023f)+.010f*rear+.008f*leatherCut);
    length+=exposure*lower*((id?.009f:.019f)+.016f*leatherCut);
    length+=.014f*exposure*z*bevel;
    if(idx==4||idx==7)radius+=.003f*exposure;
    if(idx==3||idx==6)radius-=.0025f*exposure;
    // Sweep the back of the pauldron down over the triceps.
    // The forward cutout makes room for a high guard.
    float skirt=exposure*(1-dome)*(1-.56f*raised);
    length+=skirt*(.015f*z-.023f*rear-.012f*x*x);
    radius+=skirt*(.016f*lower+.009f*rear-.007f*bevel);
    float bind=ease(elevation,-.106f,.061f);
    V p=along(along(start,high,length),roll,bind);
    p=along(p,front,-.001f*cap[idx].sweep*sweep);
    p=along(p,ray,radius);
    p=along(p,draw,dome*(.74f-.19f*x*(1-dome)));
    // Each cap has its own set of local edits, independent of the
    // torso. Transport them with the upper arm and keep the seam closed.
    V clay=bodyStroke(sleeveClay[form-courtForms][j][idx],i,steps);
    p=along(along(along(p,edge,clay.x),high,clay.y),front,clay.z);
    if(!id){
     if(idx==3||idx==6)p=along(p,high,.0025f);
     if(idx==4||idx==7)p=along(p,high,.001f);
     // Let the exposed scallops vary the silhouette by a few millimetres.
     if(!j&&detailedCap&&idx>=9&&idx<=12){
      float roll=.5f+.5f*cosf(TAU*(28*t+.5f*idx));
      p=along(p,ray,roll*.0035f);
      p=along(p,high,(.5f-roll)*.0045f);
     }
    }
    // Fold the raised edge down and out around the jaw. Leave the
    // socket and the low lames in their fitted positions.
    if(state==FINALE){
     V away=sub(p,rise(neck,.161f));
     float d2=dot(away,away);
     if(d2<.190f*.190f){
      // The crest is mounted directly on row nine. Reserve space
      // for the inlay as well as the underlying plate.
      float room=.169f+.021f*ease(x,.65f,1.f)*pulse(idx,6,9,12);
      float d=sqrtf(d2),fold=max(0.f,room-d);
      p=along(p,away,fold*fold/((fold+.012f)*max(.001f,d)));
     }
    }
    V n=unit(along(mul(ray,1-dome),high,pitch[idx]));
    n=unit(between(n,up,dome*.79f));
    now[k]=(RobePoint){p,n,t*(!id?2.83f:2.f),.92f-(elevation+.102f)*(!id?6.23f:4.1f)};
   }
  }
  // Keep crisp rolled rims but light the new ridges from the posed
  // surface itself. Use the old smooth normal near the crown pole.
  for(int i=0;i<=steps;i++){
   RobePoint *now=shoulderGrid[i],*prior=shoulderGrid[(i+steps-1)%steps];
   RobePoint *next=shoulderGrid[(i+1)%steps];
   float t=i/(float)steps;
   V ray=add(mul(edge,sinf(TAU*t)),mul(front,cosf(TAU*t)));
   loop(k,rows){
    int idx=detailed?k:basic[k];
    V p=now[k].p;
    if(idx<13&&(!cheap||id==1)){
     V across=sub(next[k].p,prior[k].p);
     V axis=sub(now[k+1].p,now[max(0,k-1)].p);
     V n=unit(cross(across,axis));
     if(dot(n,now[k].n)<0)n=mul(n,-1);
     now[k].n=unit(between(now[k].n,n,idx==4||idx==7?.29f:.62f));
    }
    if(!k&&i){
     // Turn the open underside of the spaulder back into the sleeve.
     V hub=along(start,high,.001f*cap[2].height);
     V under=mul(high,-1.f);
     put(prior[0].p,under,leather,241,0,0);
     put(hub,under,leather,241,.5,1);
     put(p,under,leather,241,1,0);
    }
    if(k&&i){
     if(!id){
      if(idx==1||(!j&&(idx==5||idx==8))){
       capRoll(prior,now,k,detailedCap);
       continue;
      }
      if(!j&&idx>=9&&detailed){
       steelRow(prior,now,i,steps,k);
       continue;
      }
     }
     int mat=idx==1?255:idx==2?241:246;
     int color=idx==1?trim:idx==2?leather:idx==6?dye(field,.72f):field;
     if(plate){
      int binding=idx==1||idx==5||idx==8;
      int lip=idx==4||idx==7;
      mat=binding||lip?255:idx==2||!id?241:240;
      color=binding?(idx==1?trim:dye(trim,.83f)):lip?0x322023:idx==2?leather:id?0x483834:idx>8?0x22354a:0x39271f;
     }
     if(!id){
      if(idx==4||idx==7){color=0x502d20;mat=241;}
      else if(idx>=9){color=j?0x442720:0x6c4727;mat=j?241:240;}
      else if(j&&idx==8){color=0x986338;mat=241;}
      else if(j&&idx>=5){color=idx==5?0x26191d:0x563022;mat=241;}
      else if(idx==6){color=0x284373;mat=237;}
      else{color=0x1e3754;mat=241;}
     }
     if(id==1&&state!=LESSON){
      const int metals[]={0,0x822915,0x653153,0x244666,0x188573,0x935823,0x323046,0x941829};
      const int top[]={0,0x3b2731,0x9d3654,0x7299ad,0x34746e,0x3f4455,0x37233f,0xbb7732};
      if(plate&&idx!=1&&idx!=4&&idx!=5&&idx!=7&&idx!=8){
       color=idx>=9?top[model]:metals[model];
       mat=model==7?239:model==5?240:241;
      }
      if(model==6&&idx!=1){mat=241;color=0x392140;}
      if(!plate&&idx>=6){
       color=top[model];mat=model==2?239:model==4?237:242;
      }
     }
     if(river&&id==1){
      color=idx==1||idx==8?0xab8d59:idx==2||idx==6?0x1f3735:idx>=10?0x52797b:0x355759;
      mat=idx==1||idx==8?255:idx>=9?242:241;
     }
     // Broad cast shadow beneath the mantle and its lapped seams.
     float shadow=(.70f+.30f*ease(sinf(TAU*t),-.49f,.84f))*(.74f+.26f*ease(idx,0,5));
     if(id&&plate&&(idx==6||idx==3))shadow*=.73f;
     if(plate&&idx==9)shadow*=.75f;
     robePatch(prior[k-1],now[k-1],now[k],prior[k],dye(color,shadow),mat);
    }
   }
   if(detailedCap&&i==steps/4)mantleClasp(now[9]);
   else if(fine&&plate&&i==steps/4){
    V crest=along(now[9].p,ray,.002f);
    tube(crest,along(crest,ray,.005),.021,.018,0x45281f,12);
    inlay(along(crest,ray,.006),ray,unit(cross(ray,up)),.016f,trim);
   }
   if(detailedCap&&i%2==1&&i<=steps/2){
    // A rivet head pressed through the leather just below the binding.
    for(int lower=0; lower<=1; lower++){
     int seam=lower?1:6;
     V s=between(now[seam].p,now[seam+1].p,lower?.33f:.52f);
     V n=now[seam].n;
     V side=unit(cross(n,high)),prev=along(s,side,.0043f);
     for(int m=1;m<=6;m++){
      V next=along(along(s,side,.0043f*cosf(m*PI/3)),high,.0043f*sinf(m*PI/3));
      put(prev,n,0x5d331e,255,0,0);put(next,n,0x8c5328,255,0,0);
      put(along(s,n,.0035f),n,m<=3?0xffdf89:0xb07d47,255,0,0);
      prev=next;
     }
    }
   }else if(!detailedCap&&fine&&plate&&i%2==0&&i>=1&&i<=steps/2-1){
    V stud=between(now[1].p,now[2].p,.5f);
    tube(stud,along(stud,ray,.004),.0036,.0026,trim,5);
   }

  }
 }
}
#include "drape.h"
// Intersect two supporting planes for the capsule at this height.
// The second plane turns away from the hip centre, so raising a knee
// does not push out the whole front of the coat.
static inline float coatPlane(float side,float travel,float down,float depth,float rad){
 float hyp=sqrtf(down*down+travel*travel);
 float t=fabsf(down)<.0001f?(travel>0):
  (depth+copysignf(rad,down)*travel/hyp)/down;
 t=clamp(t,0.f,1.f);
 float dy=depth-t*down;
 return side+travel*t+sqrtf(max(0.f,rad*rad-dy*dy));
}
// These two coats have an open front and can slide over a lifted knee.
// Keep the closed coats and the authored cinematic drapes unchanged.
static inline int kneeVent(int id){
 return state==PLAY&&(!id||(id==1&&ch==1));
}
// When the prince drops under Nadir's blade, fold the front vent over
// the raised thigh. The radial fit otherwise puts courses 3 and 4 on
// opposite sides of the leg, stretching a triangle through the knee.
static void saddleFold(RobePoint g[][49],V hip,V side,V forward){
 V bend=sub(knees[0][1],hip);
 float push=ease(bend.y,-.35f,-.095f)*ease(dot(forward,bend),.12f,.28f);
 if(push<=0)return;
 V root=sockets[0][1],shaft=sub(knees[0][1],root);
 V across=unit(cross(shaft,up)),above=unit(cross(across,shaft));
 // Warp runs down the thigh. Weft wraps from the open slit over
 // the crest to the hanging side of the coat.
 static const float arc[5]={-.70f,.02f,.79f,1.48f,2.14f};
 static const float course[7]={.864f,.835f,.747f,.614f,.453f,.317f,.226f};
 for(int k=0;k<=4;k++){
  float c=cosf(arc[k]),d=sinf(arc[k]);
  for(int j=0;j<=6;j++){
   V p=g[j][k].p;
   float t=course[j]*(1.f-.026f*k*k);
   float r=.149f-.009f*t+.006f*(j==3||j==1);
   V target=along(along(along(root,shaft,t),above,r*c),across,r*d);
   float w=push*(k==0?.80f:k==4?.83f:1.f)*(j==6?.42f:j==5?.82f:1.f);
   V q=between(p,target,w);
   loop(b,2){
    V a=sockets[0][b],axis=sub(knees[0][b],a);
    V centre=along(a,axis,clamp(dot(sub(q,a),axis)/max(.001f,dot(axis,axis)),0,1));
    V gap=sub(q,centre);
    float rad=.124f+.015f*w;
    if(dot(gap,gap)<rad*rad)q=along(centre,unit(along(gap,above,.002f)),rad);
   }
   g[j][k].p=hemCheck(0,q);
   if(!k)g[j][16].p=g[j][k].p;
  }
 }
}
// Zahra's split riding coat. The front courses formerly stretched as a
// single diagonal from the sash to the shin. Arrange the facing and two
// adjacent pleats around the raised knee, leaving the waistband untouched.
static float courtKnee(RobePoint grid[][49],int id,V hip,V side,V forward){
 if(id!=1||!kneeVent(id))return 0;
 V centre=knees[id][1],bend=sub(centre,hip);
 float lift=ease(bend.y,-.34f,-.17f)*ease(dot(bend,forward),.19f,.36f);
 if(lift<=0)return 0;
 // Millimetres from the patella along the pelvis, up and forward axes.
 static const short panel[3][5][3]={
  {{87,-158,105},{87,-144,110},{87,-38,133},{78,122,45},{65,165,-89}},
  {{161,-136,-2},{161,-122,4},{159,-52,44},{148,69,-47},{128,134,-127}},
  {{191,-151,-191},{190,-139,-191},{191,-96,-178},{188,-45,-164},{184,82,-184}}
 };
 loop(i,3)loop(j,5){
  RobePoint *cell=&grid[j][i+1];
  const short *offset=panel[i][j];
  V q=along(along(rise(centre,.001f*offset[1]),side,.001f*offset[0]),forward,.001f*offset[2]);
  q=between(cell->p,q,lift*(i==2?.74f:1.f));
  cell->p=overKnee(q,centre,lift,j);
 }
 return lift;
}
static V fittedHem(int id,V hip,V point,float pad,int row){
 V delta=sub(point,hip);delta.y=0;
 float radius=len(delta);
 if(radius<.001f)return hemCheck(id,point);
 V axis=mul(delta,1/radius),side=cross(up,axis);
 float support=radius;
 loop(j,2){
  V root=sockets[id][j],shaft=sub(knees[id][j],root),offset=sub(root,hip);
  float down=-shaft.y,depth=root.y-point.y;
  float t=clamp(depth/max(.08f,down),0.f,1.f);
  float rad=.135f-.011f*ease(t,.28f,.92f)+pad;
  if(id==1&&ch==2)rad+=.021f*pulse(t,.3f,.66f,.95f);
  float s=dot(offset,axis),travel=dot(shaft,axis);
  if(s+max(0.f,travel)+rad<support||depth<min(0.f,down)-rad||depth>max(0.f,down)+rad)continue;
  float edge=coatPlane(s,travel,down,depth,rad);
  if(edge>support){
   float cross0=dot(offset,side),alongLeg=dot(shaft,side);
   float turn=clamp(-(cross0+t*alongLeg)*4.2f,-.85f,.85f);
   float slope=sqrtf(1+turn*turn);
   float limit=coatPlane((s+turn*cross0)/slope,(travel+turn*alongLeg)/slope,down,depth,rad)*slope;
   edge=min(edge,limit);
  }
  float gap=max(.024f-fabsf(edge-support),0.f);
  support=max(support,edge)+gap*gap/.096f;
 }
 // Continue over the knee onto the boot. Use the tangent support
 // of the shin capsule at this panel height, clipped in the cross
 // direction. The open split still allows a lifted foot to leave.
 if((state==PLAY||state==STUDY||state==FREE||state==TITLE) && point.y<hip.y-.059f)loop(j,2){
  V start=knees[id][j],shaft=sub(bootPos[id][j],start),offset=sub(start,hip);
  float down=-shaft.y,depth=start.y-point.y;
  if(depth<min(0.f,down)-.139f||depth>max(0.f,down)+.139f)continue;
  float s=dot(offset,axis),travel=dot(shaft,axis);
  if(s+max(0.f,travel)+.139f<support)continue;
  float t=clamp(depth/max(.04f,down),0,1);
  float cross0=dot(offset,side),alongLeg=dot(shaft,side);
  float rad=.123f-.021f*ease(t,.45f,.94f)+pad;
  float bend=kneeVent(id)?ease(start.y-hip.y,-.35f,-.16f):0;
  float bound=.21f+.44f*bend;
  float turn=clamp(-(cross0+t*alongLeg)*(.7f+3.1f*bend),-bound,bound);
  float slope=sqrtf(1+turn*turn);
  float edge=coatPlane((s+turn*cross0)/slope,(travel+turn*alongLeg)/slope,down,depth,rad)*slope;
  edge=min(edge,coatPlane(s,travel,down,depth,rad));
  float reach=ease(depth,min(0.f,down)-.139f,min(0.f,down)-.075f);
  support+=reach*max(0.f,edge-support);
 }
 V swept=along(point,axis,support-radius);

 // Guide the apron up and over the raised thigh. The waist stays close
 // to the pelvis. Pull up each course until its underside clears both legs.
 if(state==FINALE&&!id&&ch==2&&row>=3&&support>radius){
  float demand=ease(max(knees[id][0].y,knees[id][1].y)-hip.y,-.32f,-.105f);
  float weight=ease(support-radius,.014f,.142f);
  float limit=((float[]){1,1,1,.275f,.185f,.10f,.04f,.023f,.014f,.009f,.006f,.004f,.002f})[row];
  if(demand*weight>0 && support>radius+limit){
   float draw=demand*weight*(support-radius-limit);
   V drape=along(swept,axis,-draw);
   loop(j,2){
    V a=sockets[id][j],b=knees[id][j],bone=sub(b,a);
    float extent=dot(bone,bone)-bone.y*bone.y;
    if(extent<.012f)continue;
    V local=sub(drape,a);local.y=0;
    float t=clamp(dot(local,bone)/extent,0.f,1.f);
    V c=along(a,bone,t),gap=sub(drape,c);gap.y=0;
    float outer=.151f+pad-.010f*t;
    float spare=outer*outer-dot(gap,gap);
    if(spare>0){
     float slope=min(1.35f,sqrtf(dot(bone,bone)/extent));
     drape.y=max(drape.y,c.y+sqrtf(spare)*slope+.004f);
    }
   }
   swept=drape;
  }
 }
 if(kneeVent(id)&&(!id||row>=3)){
  // A purely horizontal sweep drags the belt buckle all the way to
  // a high knee. Reserve the slack of each course, measured outwards
  // from the pattern, and let the loaded fabric turn over the thigh.
  static const float allowance[]={.166f,.158f,.134f,.101f,.065f,.032f,.019f,.011f,.008f,.006f,.005f,.004f,.002f};
  float slack=allowance[row]*(id?.90f:1.f);
  float load=ease(max(knees[id][0].y,knees[id][1].y)-hip.y,-.32f,-.07f);
  if(load>0.f&&support>radius){
   float pressure=0;
   V target=along(point,axis,min(support-radius,slack));
   loop(j,2){
    V root=sockets[id][j],shaft=sub(knees[id][j],root);
    V h=shaft;h.y=0;
    float t=clamp(dot(sub(target,root),h)/max(.0001f,dot(h,h)),0,1);
    V c=along(root,shaft,t),off=sub(target,c);off.y=0;
    float r=.141f-.011f*ease(t,.25f,.87f)+pad+.018f*(1-ease(-shaft.y,.12f,.32f));
    float q=len(off);
    float k=clamp(q/(r+.023f),0.f,1.6f);
    float angle=k*1.17f;
    pressure=max(pressure,ease(t,.0f,.29f));
    float lift=ease(shaft.y,-.325f,-.10f)*(1-ease(q,.17f,.34f));
    V over=rise(along(c,off,r*sinf(angle)/max(.0001f,q)),r*cosf(angle)-(id?.042f:.0f));
    over.y=max(over.y,target.y);
    target=between(target,over,lift);
   }
   if(pressure<=0)return hemCheck(id,swept);
   swept=between(swept,target,pressure*load*ease(support-radius,0,.036f));
   // Protect the long triangle edges between pleats with decreasing
   // clearance from the free hem to the more closely spaced sash.
   loop(pass,2)loop(j,2){
    V root=sockets[id][j],shaft=sub(knees[id][j],root);
    float t=clamp(dot(sub(swept,root),shaft)/max(.0001f,dot(shaft,shaft)),0,1);
    V c=along(root,shaft,t),gap=sub(swept,c);
    float r=(id?.155f-.020f*ease(row,3.f,7.f):.196f-.061f*ease(row,1.f,7.f))-.011f*ease(t,.28f,.92f)+pad;
    if(dot(gap,gap)<r*r)swept=along(c,unit(rise(gap,.005f)),r);
   }
  }
 }
 // Near-horizontal thighs need a local drape. Ease the open panels
 // toward their free position and slide them along the bent knee.
 // Retain the conservative radial envelope for pinched folds.
 if(state==FINALE&&id==fallen&&age>cuts[cut].hit){
  V cloth=between(swept,point,ease(age-cuts[cut].hit,0,20));
  loop(pass,4)loop(j,2){
   V root=sockets[id][j],shaft=sub(knees[id][j],root);
   float t=clamp(dot(sub(cloth,root),shaft)/max(.0001f,dot(shaft,shaft)),0,1);
   V gap=sub(cloth,along(root,shaft,t));
   float rad=.131f-.008f*ease(t,.34f,.97f)+pad;
   if(dot(gap,gap)<rad*rad)cloth=along(along(root,shaft,t),unit(along(gap,axis,.003f)),rad);
   cloth.y=max(.024f,cloth.y);
  }
  float spare=1;
  loop(j,2){
   V root=sockets[id][j],shaft=sub(knees[id][j],root);
   float t=clamp(dot(sub(cloth,root),shaft)/max(.0001f,dot(shaft,shaft)),0,1);
   V gap=sub(cloth,along(root,shaft,t));
   spare=min(spare,len(gap)-.120f+.009f*ease(t,.4f,.95f));
  }
  if(spare>.003f)return hemCheck(id,cloth);
 }
 return hemCheck(id,swept);
}

#include "tailoring.h"
#include "form.h"
#include "wardrobe.h"
#include "harness.h"
#include "courtblocks.h"
#include "courtYoke.h"
#include "courtDress.h"
#include "matar_attire.h"
#include "renaissance.h"
static void courtCoat(int id,V hip,V neck,V fw,V rt,int field,int accent,int trim,int jewel,int silk){
 enum {ROWS=26};
 int river=ch==2&&state!=LESSON;
 int nadir=river&&id==1;
 int shell=!id||nadir||id>1||(!silk&&ch!=5);
 if(nadir){field=state==PLAY&&mob[id].hurt>10?0x854339:0x124846;accent=0x2a8c87;}
 if(river&&!id){field=0x183659;accent=0x921b2b;}
 int fine=state==STUDY||state==FINALE||state==TITLE||state==FREE;
 int sectors=fine?(state==STUDY?48:state==FINALE?16:24):state==PLAY&&count>=3?(id>1?8:id?14:16):id>1?10:20;
 const TirazForm *form=tirazForm(id);
 int model=(int)(form-courtForms);
 const CourtSection *block=courtBlocks[model];
 float phase=frame*.037f+id*1.13f,beat=mob[id].step;
 float breath=.003f*sinf(phase);
 V pelvis=unit(sub(sockets[id][1],sockets[id][0]));pelvis.y=0;
 pelvis=unit(along(rt,fw,clamp(dot(pelvis,fw),-.86f,.86f)));
 ClothSpine spine=clothRig(hip,neck,pelvis,rt,.61f);
 ClothBone bones[ROWS];SectionFit pattern[ROWS];
 float heights[ROWS],liftAt[ROWS],widths[ROWS],depths[ROWS];
 V clavicle[2];
 loop(s,2){
  V socket=along(rise(neck,-.097f),rt,s?.192f:-.192f);
  clavicle[s]=sub(armRoot(socket,gripWrist(atRest(tailorPose,neck,rt,s),s),fw),socket);
 }
 float lift=ease(max(knees[id][0].y,knees[id][1].y)-hip.y,-.31f,-.012f);
 float trunk=dot(sub(neck,hip),fw);
 float winding=dot(pelvis,fw);
 float drop=.001f*form->flank;
 float ground=ease(hip.y,.24f,.65f);
 float run=state==PLAY?clamp(mob[id].speed,0,1):0;
 V lag=coatLag(id,hip,pelvis);
 float spring=clamp(run+len(lag)*4,0,1);
 // The captured stride folds the shin under the trailing panels.
 // Sample the rising boot in hip space so vertical jumps do not billow the coat.
 float calf[2]={0};
 if(state==PLAY)loop(j,2){
  V ankle=sub(bootPos[id][j],hip);
  float rearward=ease(-dot(ankle,spine.root.z),.018f,.29f);
  calf[j]=rearward*ease(ankle.y,-.76f,-.47f);
 }
 static DrapeBand skirt,riverTail;
 DrapeBand *hemBand=nadir?&riverTail:&skirt;
 if(!id||nadir){
  V seam[DRAPE_SPANS],pattern[DRAPE_SPANS];
  loop(i,DRAPE_SPANS){
   float a=TAU*i/DRAPE_SPANS,x=sinf(a),z=cosf(a);
   seam[i]=along(along(hip,pelvis,.196f*x),spine.root.z,.15f*z);
   if(nadir){
    pattern[i]=along(along(rise(hip,-.272f+.08f*z-.013f*x),pelvis,.205f*x),spine.root.z,.163f*z);
    continue;
   }
   V leg=between(knees[0][0],knees[0][1],ease(x,-.39f,.39f));
   float drive=max(0.f,dot(sub(leg,hip),spine.root.z)*z);
   pattern[i]=along(along(rise(hip,-.36f+.084f*z+.046f*x),pelvis,.258f*x),
                    spine.root.z,(.221f+.42f*drive)*z);
  }
  drapeBand(hemBand,seam,pattern,along(mul(fw,-.0013f*run),rt,.00042f*sinf(phase)),.071f,.114f,1);
 }
 if(!id&&unseenRoyal(0))return;
 // Save the fixed part of the garment in bind space. Never cache
 // the load from the arm or the moving folds across the thigh.
 typedef struct {V fit,stamp;float relief,wrap,crease,fall;} PatternPoint;
 typedef struct {int model,ch,sectors,silk; PatternPoint point[25][ROWS];} PatternCache;
 static PatternCache stock[6];
 PatternCache *cache=&stock[id<6?id:0];
 int store=id<6&&sectors<=24;
 int sample=!store||model!=cache->model||ch!=cache->ch||sectors!=cache->sectors||silk!=cache->silk;
 if(store&&sample){cache->model=model;cache->ch=ch;cache->sectors=sectors;cache->silk=silk;}
 RobePoint grid[ROWS][49];
 float light[ROWS][49];
 loop(j,ROWS){
  float y=.001f*block[j].level;
  widths[j]=.001f*block[j].halfWidth;
  depths[j]=.0005f*(block[j].front+block[j].back);
  pattern[j]=sectionFit(model?model+1:0,y);
  heights[j]=y*(y<0?drop:.61f);
  bones[j]=clothCourse(&spine,heights[j]);
  liftAt[j]=lift*.045f*pulse(heights[j],-.14f,.006f,.161f);
 }
 for(int k=0;k<=sectors;k++){
  float u=k/(float)sectors,a=k==sectors?0:TAU*u;
  float x=sinf(a),z=cosf(a),front=max(0,z),side=fabsf(x),rear=max(0,-z);
  V ray=add(mul(pelvis,x),mul(spine.root.z,z));
  V thigh=sub(between(knees[id][0],knees[id][1],ease(x,-.32f,.32f)),hip);
  float press=ease(dot(thigh,ray),.12f,.41f);
  float vent=front*front*front*front;
  float open=.024f*vent+press*(.037f+.033f*lift);
  // A separately cut front, side gore and back vent. Keep the
  // transition smooth at the side seam and gather at the raised knee.
  float depth=.001f*(form->flank+(form->apron-form->flank)*front*front
                  +(form->train-form->flank)*rear*rear+form->bias*x);
  float tail=ground*(depth-drop+courtHem(model,x,z)-.038f*press+.009f*sinf(5*a));
  // Tension at the knee raises the front, while the side folds
  // continue down the shin. The two edges no longer lift as a shelf.
  float tuck=kneeVent(id)?press*ease(thigh.y,-.35f,-.16f):0.f;
  if(tuck>0)tail+=(.147f-.097f*front*front*front+.012f*sinf(5*a+.4f*phase))*tuck;
  float kick=calf[0]+(calf[1]-calf[0])*ease(x,-.5f,.5f);
  float billow=ease(rear+.36f*side,.26f,.86f)*(.44f*max(calf[0],calf[1])+.56f*kick);
  tail-=billow*min(.23f,.81f*tail);
  V swing=(!id||nadir)?drapeSample(hemBand,u):lag;
  float hang=river?ease(rear+.39f*side,.17f,.72f):0.f;
  if(hang>0){
   // The split opens *above* the free ends. Round each lobe and draw
   // the centre back into a shallow notch. Shorten the train so its
   // unsupported corners cannot catch on the back of the shin.
   float arch=relief(side-.49f,.48f);
   float fall=(nadir?.228f:!id?.262f:min(.284f,drop))+
               rear*(.045f+.088f*arch)+.025f*x;
   float target=ground*(fall-drop-.049f*kick);
   tail+=hang*(target-tail);
  }
  float bow=dot(swing,ray),swirl=id?0:dot(swing,cross(up,ray));
  float wave=.008f*sinf(2*a+phase)+(id?.037f:.014f)*spring*sinf(beat+a);
  float flute=(sectors>20?9.f:sectors>12?6.f:3.f)*a+.55f*sinf(3*a);
  float dart=.016f*x+.009f*sinf(2*a+.6f);
  float underarm=ease(side,.46f,.96f);
  for(int j=0;j<ROWS;j++){
   const CourtSection *section=block+j;
   float y=.001f*section->level;
   PatternPoint local,*fixed=store?&cache->point[k][j]:&local;
   if(sample){
    fixed->fit=j>=12?dressBody(zero,model?model+1:0,y,u,x,z,widths[j],depths[j]):zero;
    fixed->stamp=bodyStroke(coatClay[model][j],k,sectors);
    fixed->relief=j<23?nasimContour(id,j,u):0;
    if(j>=6&&j<=12){
     fixed->wrap=dart*pulse(y,-.07f,.095f,.276f)+.006f*sinf(2*a+.67f*j);
     fixed->crease=.005f*sinf(5*a-.79f*j)+.004f*sinf(10*a+.57f*j);
    }else if(j>=13){
     float pleats=pulse(y,.19f,.43f,.89f);
     float tension=sinf(6*a+3.7f*y+.55f*sinf(2*a));
     fixed->crease=pleats*((silk?.011f:.008f)*tension+.006f*sinf(3*a-16*y));
     fixed->crease+=.005f*underarm*sinf(4*a+22*y)*pulse(y,.41f,.72f,.92f);
     fixed->wrap=((.046f*side-.026f*x)-.031f*front)*pulse(y,.23f,.53f,.93f);
     fixed->fall=.016f*(side-z)*pulse(y,.61f,.87f,1.05f);
    }
   }
   float corner=.002f*section->corner;
   float w=widths[j]+corner*z*z;
   float d=.001f*(z>0?section->front:section->back)+corner*x*x;
   float lower=max(0,-y),freeEdge=lower*lower;
   float offset=liftAt[j]+lower*(open-tail)+freeEdge*(wave+.054f*spring*rear);
   float fold=0,groove=0,sagittal=0;
   if(j<=5){
    float ridge=sinf(flute-.82f*lower+.32f*lower*sinf(phase+a)+lower*swirl*6.f);
    if(!id){
     // A lifting panel straightens its pleats. Cloth gathers on the
     // inner arc of a turn and bends under its own weight at the slit.
     offset+=freeEdge*(1.45f*dot(swing,swing)-.013f*side);
     groove=.011f*ridge*clamp(.62f-6*bow,0.f,1.f);
    }
    groove+=(.015f+.015f*lower)*(.5f+.5f*ridge)+.006f*sinf(4*a+1.26f*lower);
    w+=.007f*lower;
    d+=lower*rear*(.036f+.051f*spring);
   }else if(j<=12){
    // Each wrap crosses the previous pass at a shallower angle.
    offset+=fixed->wrap;
    fold=fixed->crease;
   }else{
    fold=fixed->crease;
    offset+=fixed->wrap;
    offset+=fixed->fall;
    // The yoke carries tension from the leading arm to the opposite
    // waist. Give the ribs a flattened front and more room across the
    // shoulder blades, with folds gathering on the compressed side.
    float yoke=pulse(y,.48f,.82f,.984f);
    float tensionSide=dot(clavicle[x>0],fw);
    float gather=pulse(y,.189f,.39f,.66f);
    float pull=clamp(tensionSide*9.f,-1.f,1.f);
    float diagonal=sinf(32*y+3*x+6*winding*y+pull*(.9f-y)*3);
    fold+=gather*pull*side*.009f*cosf(39*y-5*x);
    offset+=yoke*.013f*pull*side;
    float compressed=clamp(trunk*front*3.f-winding*x*.65f,0.f,1.f);
    fold+=gather*(.004f+.011f*compressed)*diagonal;
    w+=yoke*(.012f*z*z-.009f*underarm);
    d+=yoke*(.017f*x*x+.21f*tensionSide*rear-.012f*front);
    // Retain the shoulder volume during reach, pulling up the opposite seam.
    float blade=rear*yoke*side;
    w+=.009f*yoke*side-.008f*gather*(1-underarm);
    d+=blade*(.009f+.009f*pull);
    offset+=.011f*gather*x*winding+.009f*blade*pull;
    sagittal=-.014f*rear*gather;
    offset+=side*yoke*(.012f+.18f*clavicle[x>0].y);
    d+=breath*pulse(y,.43f,.76f,.91f);
   }
   V bind=v(.001f*section->shift+(w+fold)*x,heights[j]+offset,(d+fold)*z+sagittal);
   if(j>=13)bind=torsoVolume(bind,y,x,z,winding,clavicle[x>0],fw,id==1&&(ch==4||ch==0));
   if(j>=13)bind=sculptCoat(bind,pattern[j],x,z,13*dot(clavicle[x>0],fw),winding);
   if(j>=12)bind=add(bind,fixed->fit);
   if(j>=13&&j<=22)bind=courtShell(bind,model,x,z,y,winding,clamp(12*dot(clavicle[x>0],fw),-1.f,1.f));
   // Apply the individual sculpt before skinning. Ease out at the collar
   // and reduce depth at the sash for the rigid buckles and weapon.
   if(j<23){
    float amount=j<=5?.69f:j<13?.40f:j==21?.60f:j==22?.25f:.91f;
    float dr=amount*fixed->relief;
    bind.x+=x*dr;
    bind.z+=z*dr;
   }
   // Sculpt before skinning and fitting. All attached metalwork,
   // facing and trim reuse the very same points after the fit.
   bind=add(bind,fixed->stamp);
   {
    // The foundation cage, silhouette correction and garment scan all
    // contain the same scapula. Summing all three used to turn Zayd's
    // 192 mm shoulder joint into a 337 mm rib half-width. Fit the cloth
    // around the armhole once and preserve the moving folds as residuals.
    if(j>=11&&j<=22){
     static const short rib[4][12][3]={
      {{181,135,143},{172,125,133},{164,119,127},{165,120,130},
       {173,125,133},{181,135,141},{190,144,148},{197,149,150},
       {201,143,144},{199,126,136},{183,109,114},{143,95,101}},
      {{172,123,137},{163,119,128},{157,113,123},{159,117,126},
       {165,124,131},{173,130,136},{182,136,143},{188,140,145},
       {191,132,141},{192,124,135},{181,109,117},{142,92,102}},
      // The indigo escort folds a short tunic over his narrow belt.
      {{158,118,123},{153,114,118},{150,110,115},{151,110,118},
       {158,119,123},{165,126,129},{173,130,134},{182,137,139},
       {190,134,136},{189,121,129},{174,104,114},{137,87,99}},
      // The ochre guard has a heavily quilted doublet.
      {{202,161,165},{199,158,160},{195,152,159},{197,152,160},
       {202,151,162},{204,157,163},{212,164,168},{218,164,169},
       {219,154,166},{208,137,147},{191,118,127},{148,99,113}}
     };
     // Keep a consistent armhole across locations. Each garment has
     // its own graded ease over hip, diaphragm, chest and yoke (mm).
     static const signed char easeMM[8][4][3]={
      {{0}}, // Zayd
      {{22,20,14},{32,31,19},{25,20,21},{11,11,12}}, // Harith
      {{5,3,5},{3,4,4},{-13,-9,-6},{-6,-2,-4}}, // Zahra
      {{0}}, // Nadir
      {{16,9,13},{19,17,18},{6,6,5},{-8,5,1}}, // Safiya
      {{0}}, // Bashir
      {{0}}, // Khalid
      {{15,10,10},{16,13,11},{13,11,12},{10,7,11}} // Zahir
     };
     int cutID=river?(id<=1?id:model==5?3:2):model==3?1:model==5?3:model==6?2:0;
     const short *fit=rib[cutID][j-11];
     float high=relief(y-.814f,.223f);
     V support=v((fit[0]*.001f+.011f*z*z)*x,
                 heights[j]-.017f*high*x*x,
                 (fit[z>0?1:2]*.001f+.012f*x*x)*z);
     if(!river){
      int k=(j-11)/4;
      V a=v(easeMM[model][k][0]*x,0,easeMM[model][k][z>0?1:2]*z);
      V b=v(easeMM[model][k+1][0]*x,0,easeMM[model][k+1][z>0?1:2]*z);
      support=along(support,between(a,b,((j-11)%4)*.25f),.001f);
     }
     float load=ease(j,10,13)*(1.f-ease(j,21,23));
     float cut=load*(.67f+.18f*ease(j,14,18));
     bind=between(bind,support,cut);
     bind.y+=.006f*x*winding*load;
     // Carry the sleeve load into the side panel, releasing the
     // opposite side as the sword-side shoulder protracts.
     float reach=clamp(15*dot(clavicle[x>0],fw),-1,1);
     float roll=reach*load*x*x*(1.f-ease(j,18,21));
     bind.z+=.015f*roll;
     bind.y+=.009f*roll*z;
     bind.x-=.007f*roll*x*z;
    }
   }
   // Broad, cloth-space occlusion. Shape two moving shoulder blades
   // around a quiet spine and pull out diagonal folds on the loaded side.
   if((!id||nadir)&&j>=13&&j<=22){
    // Sweep the side seam from the latissimus to the point of the hip.
    float load=clamp(dot(clavicle[x>0],fw)*21,-1,1);
    float reach=pulse(y,.38f,.7f,.96f)*side;
    bind.x+=x*(.006f*reach-.007f*pulse(y,.28f,.48f,.62f));
    bind.z+=reach*(.010f*load-.008f*rear);
    bind.y+=reach*(.019f*load-.026f*side);
   }
   float shade=1;
   if(j>=13&&j<=22){
    float engage=clamp(14*dot(clavicle[x>0],fw),-1,1);
    float shoulder=relief(y-.688f,.251f);
    float blade=shoulder*rear*relief(side-.52f-.095f*engage,.46f);
    float hollow=rear*relief(side,.39f)*pulse(y,.18f,.54f,.95f);
    float waist=relief(y-.308f,.214f);
    float draw=sinf(36*y-5*side+3*winding*x+engage*side);
    bind.z+=.010f*hollow-.021f*blade;
    bind.x+=x*(.012f*blade-waist*.010f);
    bind.y+=blade*.011f*engage;
    if(shell){
     // Lap the three rib plates on the same skin as the coat.
     // The central keel dips below the flexible side gussets.
     static const float lip[]={0,.008f,-.004f,.011f,-.004f,.013f,.009f,.005f,0,0};
     float arch=ease(j,13,16)*(1-ease(j,19,22));
     float keel=z*z*(1-side*.75f);
     float lift=lip[j-13]*(1-.55f*underarm);
     bind.x+=x*(lift+.010f*arch-.008f*waist);
     bind.z+=z*(lift+.010f*keel*arch);
     bind.y+=arch*((.022f*underarm)-keel*(id?.042f:.068f));
     shade*=1+lift*16-.08f*keel;
    }
    bind.z+=draw*waist*z*.007f;
    shade+=.45f*blade-.19f*hollow-.16f*waist+.145f*waist*draw;
    shade-=.29f*underarm*relief(y-.624f,.26f);
   }else if(j<=5){
    shade=.85f+.21f*sinf(flute-.82f*lower)-.34f*ease(j,2,5);
   }else shade=.79f+.13f*cosf(3*a-.61f*j)+.08f*front;
   light[j][k]=shade;
   V p=clothSkin(bones[j],bind);
   if(j>=17)p=along(p,clavicle[x>0],.68f*underarm*pulse(y,.59f,.85f,.99f));
   if(j<=5){
    p=along(p,pelvis,.079f*billow*lower*x);
    p=along(p,fw,-.087f*billow*freeEdge);
    p=along(p,swing,freeEdge*(.41f+.53f*rear+.34f*side));
    p=along(p,rt,freeEdge*(.019f*sinf(2*a+phase)+.041f*run*sinf(beat-.9f)));
    p=along(p,fw,-freeEdge*spring*(id?.065f:.028f)*rear);
    if(hang>0){
     // Carry weight from the seat into a vertical fall. Reserve a small
     // ease over the seat, then gather the tip under that curve. Let
     // the inertial guide drive the free section, with a fraction of
     // the displacement applied halfway down to break the rigid line.
     float bend=4.f*lower*(1.f-lower);
     // A heavier double fold below the two ends of the sash.
     float pleat=.022f*sinf(5.f*a+.84f*bend+5.f*dot(swing,pelvis))*lower;
     pleat-=.013f*lower*relief(side-.6f,.22f);
     float sx=.199f+.018f*bend+.005f*lower+pleat;
     float sz=.156f+.036f*bend+.016f*lower+pleat;
     V q=along(along(hip,pelvis,x*sx),spine.root.z,z*sz);
     q.y=hip.y-lower*(drop+tail)+.008f*bend;
     V drag=along(swing,lag,.24f);
     drag.y=clamp(drag.y,-.019f,.026f);
     q=along(q,drag,.71f*freeEdge);
     q.y+=freeEdge*dot(drag,drag)*1.15f;
     p=between(p,q,hang*ease(lower,.01f,.42f));
     groove*=1.f-.88f*hang;
    }
   }
   if(j<=12){
    p.y=max(.027f+.005f*j,p.y);
    float crease=max(0.f,groove)*lower;
    p=along(p,ray,crease);
    float foldDepth=tuck>0&&j<=4?.008f*tuck*(.5f+.5f*sinf(11*a+1.8f*lower+phase*.26f)):0;
    p=fittedHem(id,hip,p,(cheap?.011f:.006f)+crease*.91f+foldDepth,j);
   }
   V hint=add(mul(bones[j].x,x),mul(bones[j].z,z));
   grid[j][k]=(RobePoint){p,hint,4*u,-(heights[j]-lower*tail)*3.12f};
  }
 }
 if(!id&&river&&state==FINALE&&sectors==16)saddleFold(grid,hip,pelvis,spine.root.z);
 float shaped=courtKnee(grid,id,hip,pelvis,spine.root.z);
 // Area tangents prevent highlights popping from one ring to the next.
 for(int j=0;j<ROWS;j++)for(int k=0;k<=sectors;k++){
  V side=sub(grid[j][(k+1)%sectors].p,grid[j][(k+sectors-1)%sectors].p);
  V riseDir=sub(grid[min(j+1,ROWS-1)][k].p,grid[max(0,j-1)][k].p);
  V n=unit(cross(riseDir,side)),hint=grid[j][k].n;
  grid[j][k].n=unit(between(hint,n,dot(hint,n)<0?.08f:.82f));
 }
 for(int k=0;k<sectors;k++){
  int front=min(k,sectors-1-k),side=abs(front-sectors/4);
  for(int j=1;j<ROWS;j++){
   RobePoint a=grid[j-1][k],b=grid[j-1][k+1],c=grid[j][k+1],d=grid[j][k];
   if(cheap&&dot(add(a.n,b.n),sub(eye,a.p))<-1.f)continue;
   int facing=front==1||front==sectors/2-2;
   int color=field,mat=246;
   int lining=dye(field,.54f);
   if(j<=5){
    if(front==0||front==sectors/2-1){
     if(j<4)continue;
     color=lining;
    }else if(facing||j==2){
     mat=!id?237:silk&&ch==1?239:242;
     color=dye(field,1.09f);
    }else{
     color=dye(field,.83f+.14f*sinf(TAU*5*k/sectors));
     mat=242;
    }
    if(j==1){color=dye(trim,.64f);mat=255;}
    if(id==1&&state!=LESSON){
     // Individual coats share the combat simulation. Only the design
     // and facing width of each panel differ, preserving knee clearance.
     int border=front==1||front==sectors/2-2;
     int accentShade=((int[]){0x9b3722,0xc76b79,0xa0b5b3,0x78cbbb,
                               0xa66a29,0x615383,0xc27e33})[ch];
     int material=((int[]){241,239,240,242,241,237,239})[ch];
     if(j==1){color=0x9f623b;mat=241;}
     else if(j==2||border){color=accentShade;mat=material;}
     else if(front!=0&&front!=sectors/2-1){
      color=dye(field,.88f+.11f*cosf(k*TAU*5/sectors));mat=242;
     }
    }
    if(!id){
     if(j==1){color=0xa56d3e;mat=241;}
     else if(facing||j==2){color=0x5c2333;mat=239;}
     else if(front==0||front==sectors/2-1){color=0x17223d;mat=242;}
     else {color=dye(front>=sectors/4?0x192d48:0x84644e,.92f+.062f*cosf(TAU*6*k/sectors));mat=242;}
    }
   }else if(j<=12){
    mat=242;
    color=dye(accent,((float[]){.49f,.84f,.68f,.62f,.86f,1.f,.48f})[j-6]);
    if(j==9){mat=241;color=0x351d17;}
    if(!id){
     if(j==9){mat=241;color=0x322021;}
     else if(j==8||j==10){mat=241;color=0x9d642f;}
    }
   }else if(j<=22){
    int panel=front<sectors/9;
    color=dye(field,side<sectors/10?.66f:1.f);
    mat=242;
    if(!id){
     if(j>19||front>=sectors*3/8){color=0x243859;mat=241;}
     else if(panel&&j>=15){color=0x213463;mat=237;}
    }else if(!silk&&ch!=5){
     if(j>=15&&j<=20&&(ch!=2||panel)){mat=240;color=ch==4?0x89643c:0x675342;}
     else{mat=241;color=dye(field,.79f);}
    }else if(panel&&j>14){
     color=accent;mat=ch==1?239:ch==3?237:242;
    }
    if(j==13)color=lining;
   }else{color=dye(accent,.61f);mat=242;}
   if(nadir){
    if(j==1){color=0x617578;mat=241;}
    else if(j<=5){
     color=facing||j==2?0x508782:front>=sectors/4?0x184b4a:0x175d55;
     mat=facing||j==2?237:242;
    }else if(j>13&&j<=22){color=side<=1?0x133532:0x21524c;mat=241;
     if(front>sectors/4&&j>=16+(front<sectors*3/8)&&j<=20){
      mat=240;color=j==20?0x789694:j==16?0x385454:0x496366;
     }
    }
   }
   if(!id&&river){
    if(j<=5&&j>2&&!facing&&front>=sectors/4&&front!=sectors/2-1){color=0x14345a;mat=242;}
    if(j>13&&j<22){color=side<=1?0x26364c:0x22436b;mat=241;}
   }
   // Recess the waist behind the sash, and the cloth that turns
   // below the corselet. Carry the tension creases under the arms.
   if(!id&&j>13&&j<21&&front>=sectors*3/8){color=0x324f76;mat=242;}
   if(shell&&j>=14&&j<=20){
    int gusset=abs(2*front+1-sectors/2)*6<=sectors&&j>=17;
    if(gusset){mat=240;color=0x373838;}
    else{
     int steel=!id?0x465d75:nadir?0x336763:id>1?dye(field,.77f):field;
     mat=241;
     color=dye(steel,((float[]){.73f,.49f,1,.58f,1.08f,1.18f,.92f})[j-14]);
     // Brass binding on the upper lip, worn steel on the lower.
     if(j==16||j==18){
      V p=along(d.p,d.n,.002f),q=along(c.p,c.n,.002f);
      V n=unit(add(c.n,d.n));
      V line=mul(unit(cross(n,sub(q,p))),j==18?.0046f:.0032f);
      int alloy=j==18&&!id?0xd69f54:nadir?0x849e94:id?0xb08a59:0x778295;
      plane(sub(p,line),add(p,line),add(q,line),sub(q,line),n,alloy,255);
     }
    }
   }
   if(j==5||j==13||j==12||j==22)color=dye(color,.67f);
   if(j>=15&&j<22&&side<=1)color=dye(color,.75f);
   int rounded=shaped>0&&j>=2&&j<=5&&k<3;
   RobePoint middle={0};
   if(rounded){
    middle=bendCourse(grid,j,k,knees[1][1],k?shaped:0);
    RobePoint other=bendCourse(grid,j,k+1,knees[1][1],k<2?shaped:0);
    robePatch(a,b,other,middle,color,mat);
    robePatch(middle,other,c,d,color,mat);
   }else{
    // Shared vertex values preserve smooth shading at the sector seams.
    int ca=loomDye(color,min(1.26f,light[j-1][k])),cb=loomDye(color,min(1.26f,light[j-1][k+1]));
    int cc=loomDye(color,min(1.26f,light[j][k+1])),cd=loomDye(color,min(1.26f,light[j][k]));
    #define SEW(q,col) put(q.p,q.n,col,mat,q.u,q.vv)
    SEW(a,ca);SEW(b,cb);SEW(c,cc);SEW(a,ca);SEW(c,cc);SEW(d,cd);
    #undef SEW
   }
   // Couched thread at the facing and the two seams of the galloon.
   // Sew along each triangle edge so it remains attached on raised knees.
   if(!id&&((j==2&&front>0&&front<sectors/2-1)||(facing&&j>=3&&j<=5))){
    V p=along(d.p,d.n,.003f),q=along(c.p,c.n,.003f);
    V n=unit(add(c.n,d.n));
    if(j!=2){
     int first=k<sectors/2?front==1:front!=1;
     RobePoint lo=first?b:a,hi=first?c:d;
     p=along(lo.p,lo.n,.003f);q=along(hi.p,hi.n,.003f);n=unit(add(lo.n,hi.n));
    }
    V line=mul(unit(cross(n,sub(q,p))),.0036f);
    plane(sub(p,line),add(p,line),add(q,line),sub(q,line),n,0xbe8643,255);
   }
   // Narrow continuous edge on the coat opening.
   if(j<=3&&(front==1||front==sectors/2-2)){
    int border=k<sectors/2?front==1?k:k+1:front==1?k+1:k;
    RobePoint l=grid[j-1][border],r=grid[j][border];
    V edge=mul(unit(cross(l.n,up)),.0017f);
    V p=along(l.p,l.n,.002f),q=along(r.p,r.n,.002f);
    if(rounded&&k==1){
     V h=along(middle.p,middle.n,.002f);
     plane(sub(p,edge),add(p,edge),add(h,edge),sub(h,edge),l.n,trim,255);p=h;
    }
    plane(sub(p,edge),add(p,edge),add(q,edge),sub(q,edge),l.n,trim,255);
   }
   if(state==STUDY&&(j==22||j==23)){
    rod(along(d.p,d.n,.001),along(c.p,c.n,.001),.0023,j==22?0x9c622a:trim);
    if((k&1)==0&&j==22){
     V mid=between(c.p,d.p,.5);
     V n=unit(add(c.n,d.n));
     tube(mid,along(mid,n,.004),.0045,.0028,trim,6);
    }
   }
   if(!front&&j>=13&&j<=22&&!k&&silk){
    RobePoint l=k?b:a,r=k?c:d;
    V w=mul(rt,.0027f),p=along(l.p,l.n,.002f),q=along(r.p,r.n,.002f);
    plane(sub(p,w),add(p,w),add(q,w),sub(q,w),l.n,trim,255);
   }
  }
 }
 V waist=along(between(grid[8][0].p,grid[9][0].p,.5f),fw,.004f);
 tube(waist,along(waist,fw,.011f),.043f,.037f,0x543320,10);
 inlay(along(waist,fw,.012f),fw,rt,.039f,trim);
 // The knot and two tails are sampled on the fitted lower panels so
 // they share the same knee displacement and the same hem clearance.
 if(!id||(!cheap&&id==1&&(ch==1||ch==3||ch==5))){
  int l=sectors-sectors/6;
  V knot=along(grid[9][l].p,grid[9][l].n,.018f);
  // A wrapped knot with a pinched centre. Both sides of the wrap
  // twist into the two free folds below the belt.
  V normal=grid[9][l].n,tangent=unit(cross(normal,up));
  RobePoint last[7],section[7];
  int slices=state==FINALE?10:fine?16:7;
  for(int i=0;i<=slices;i++){
   float a=TAU*i/slices;
   loop(k,7){
    float y=(k-3)/3.f;
    float dr=((float[]){0,.037f,.046f,.041f,.048f,.035f,0})[k];
    float angle=a+.62f*y;
    float fold=.96f+.09f*sinf(3*angle+1.3f*y);
    V ray=along(mul(normal,.78f*cosf(angle)),tangent,sinf(angle));
    V ctr=along(rise(knot,.047f*y),tangent,-.013f*y);
    V p=along(ctr,ray,dr*fold);
    V n=unit(rise(ray,y*y*y*1.65f));
    section[k]=(RobePoint){p,n,i/(float)slices,.54f*y};
    if(i&&k)robePatch(last[k-1],section[k-1],section[k],last[k],
                      dye(accent,k==3||k==4?.83f:1.f),242);
   }
   memcpy(last,section,sizeof section);
  }
  for(int h=0;h<2;h++){
   RobePoint prevL,prevR;
   for(int j=9;j>=h*2;j--){
    float down=1-j/9.f;
    float u=l+down*(h?.82f:-.47f)+.25f*sinf(phase+3*down)*down;
    if(!id)u+=down*down*clamp(dot(drapeSample(&skirt,l/(float)sectors),tangent)*4,-.37f,.37f);
    int idx=(int)u;
    RobePoint a=grid[j][idx],b=grid[j][idx+1];
    V n=unit(between(a.n,b.n,u-idx));
    V c=along(between(a.p,b.p,u-idx),n,(h?.031f:.019f)+.012f*down);
    V e=mul(unit(cross(n,up)),(.031f+.032f*down)*(h?.72f:1));
    e=along(e,n,down*.017f*sinf(phase+down*6+h));
    if(!j||j==2*h)c=rise(c,.012f+.027f*h);
    RobePoint left={sub(c,e),n,0,down},right={rise(add(c,e),.03f*down),n,.25f,down};
    if(j<9){
     // Lower tails roll away from the light as they twist.
     float light=(h?.95f:.76f)+.17f*sinf(7*down+h+.72f*phase);
     robePatch(prevL,prevR,right,left,dye(accent,light),242);
     if(fine)rod(prevL.p,left.p,.0017f,trim);
    }
    prevL=left;prevR=right;
   }
  }
 }
 // A fitted baldric, biased from the left hip to the opposite clavicle.
 if(!id||nadir){courtSurcoat(grid,sectors,nadir,fine); if(nadir)riverCape(grid,sectors,fw,rt,spring,fine);}
 
 else if(!id||(id==1&&!cheap&&!silk&&ch!=4)){
  if(id){if(ch!=5)cuirass(grid,sectors,id,ch,trim,fine);}
  
 }
 if(!nadir&&id==1&&!silk&&ch!=4&&ch!=0&&ch!=6){
  V oldL=zero,oldR=zero;
  for(int j=11;j<=21;j++){
   float t=(.001f*block[j].level-.169f)/.765f;
   float u=sectors*(1.f+(.300f*t-.156f)*(ch==5?1.f:-1.f));
   int l=(int)u%sectors;float x=u-floorf(u);
   RobePoint a=grid[j][l],b=grid[j][l+1];
   V n=unit(between(a.n,b.n,x)),p=along(between(a.p,b.p,x),n,(id&&cheap)?.010f:.022f);
   V edge=rise(mul(unit(cross(n,up)),id?.03f:.036f),id?.018f:-.022f);
   V left=sub(p,edge),right=add(p,edge);
   if(j>11){
    robePatch((RobePoint){oldL,n,0,t-.11f},(RobePoint){oldR,n,.13f,t-.11f},
      (RobePoint){right,n,.13f,t},(RobePoint){left,n,0,t},0x2b1c1a,241);
    if(fine){
     rod(oldL,left,.0017f,0xad7137);rod(oldR,right,.0017f,0xad7137);
     // Recessed gilt stitches and paired bronze strap keepers.
     if(j==20||j==15)rod(left,right,.003f,trim);
     for(int side=0;side<2;side++){
      float u=side?.89f:.11f;
      V a=between(oldL,oldR,u),b=between(left,right,u);
      for(int h=0;h<3;h++){
       V p=between(a,b,h/3.f),q=between(a,b,(h+.49f)/3.f);
       rod(p,q,.00096f,0xc39058);
      }
     }
    }
   }
   if(j==17){
    tube(p,along(p,n,.006f),.038f,.034f,0x623c22,12);
    inlay(along(p,n,.007f),n,unit(cross(n,up)),.033f,trim);
    tube(along(p,n,.011f),along(p,n,.013f),.009f,.006f,jewel,7);
   }
   oldL=left;oldR=right;
  }
 }

 if(!id||(id==1&&state!=LESSON)){
  coatLeaves(grid,sectors,model,fine);
  if(model==5||model==1)mirrorPlate(grid,sectors,model,fine);
 }
 if(id==1&&state!=LESSON&&!nadir)foldedYoke(grid,sectors,ch,accent,trim,fine);
 if(!nadir&&(!cheap||!id))hipLames(grid,sectors,id,fine);
 ridingMantle(grid,sectors,id,fw,rt,fine,spring);
 mantle(id,neck,fw,rt,pelvis,field,trim,fine);
}
static void armor(int id,V hip,V neck,V fw,V rt,int metal,int gold,int cloth){
 if(!id)courtCoat(id,hip,neck,fw,rt,0x283d69,0x991832,0xe3a957,0x239892,0);
}
