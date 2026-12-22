// Enemy tailoring. Each ring shares its circumference with the next to avoid
// holes at the shoulder, belt and hem during torso recoil.
typedef struct{V p,n;float u,vv;} GuardPoint;
static void guardPatch(GuardPoint a,GuardPoint b,GuardPoint c,GuardPoint d,int color,int mat){
 #define GUARD_PUT(q) put((q).p,(q).n,color,mat,(q).u,(q).vv)
 GUARD_PUT(a);GUARD_PUT(b);GUARD_PUT(c);GUARD_PUT(a);GUARD_PUT(c);GUARD_PUT(d);
 #undef GUARD_PUT
}
static void guardStone(V center,V f,V r,float size,int trim,int gem){
 V tip=along(center,f,size*.24f),last=rise(center,size);
 for(int i=1;i<=12;i++){
  float a=TAU*i/12,rad=size*(i%2?.56f:1.f);
  V q=rise(along(center,r,rad*sinf(a)),rad*cosf(a));
  put(last,f,trim,255,0,0);put(q,f,trim,255,0,0);put(tip,f,0x986132,255,0,0);
  last=q;
 }
 tube(tip,along(tip,f,size*.14f),size*.29f,size*.21f,gem,6);
}
// Two windings over a fitted cap. The fold edges turn in under the
// previous layer. Both hem and crest follow the same tilted head frame.
static void guardWrap(V head,V fw,V rt,int look,int sash,int field,int gold,int fine){
 int arcs=state==STUDY?88:fine?28:12;
 int rows=state==STUDY?32:fine?12:8;
 int linen=look==1?0xb4685e:look==3?0x448b8c:look==8?0xd6b983:look==5?0x40536d:0x587392;
 float height=look==1?.203f:look==5?.156f:look==3?.177f:.159f;
 float bias=look==3?-1:1;
 GuardPoint prev[33];
 for(int layer=0;layer<3;layer++){
  for(int i=0;i<=arcs;i++){
   float u=(float)i/arcs,a=TAU*u,x=sinf(a),z=cosf(a);
   V ray=add(mul(fw,z),mul(rt,x));
   float hem=.016f+.026f*z+.008f*bias*x+.003f*cosf(4*a+look);
   float lean=.5f+.41f*x*bias+.073f*sinf(3*a+.63f*look);
   float lift=layer==1?lean:1-lean;
   float start=.37f*lift-.034f-.099f*max(z,0.f);
   float end=.509f+.39f*lift+.055f*sinf(3*a+layer+look);
   GuardPoint cur[33];
   for(int j=0;j<=rows;j++){
    float t=(float)j/rows,v=layer?start+(end-start)*t:t*(2-t);
    float cap=sqrtf(max(0.f,1-v*v*v*v));
    float y=hem+(height-hem)*v;
    float radius=(.109f+.004f*sinf(v*PI)+.003f*sinf(2*a+v))*cap;
    if(!layer){
     float wrinkle=.0036f*sinf(29*v+3*x+1.3f*cosf(3*a));
     radius+=wrinkle*cap-.042f*(1-ease(t,0,.064f));
     y+=cap*v*(wrinkle+.013f*x*bias+.004f*cosf(3*a));
    }else{
     float roll=ease(t,0,.094f)*(1-ease(t,.89f,1));
     float pleat=t+.056f*sinf(3*a+layer)*sinf(t*PI);
     float g=(pleat-.28f-.121f*cosf(2*a+look))*21;
     float h=(pleat-.67f-.093f*sinf(3*a+layer))*24;
     float relief=.005f/(1+g*g)+.004f/(1+h*h);
     float ridge=.00136f*sinf(31*pleat+3*sinf(4*a+t))+.0008f*sinf(61*pleat+2*x);
     radius+=roll*(.0087f*layer+ridge-relief)-(.009f+.018f*(1-ease(v,0,.21f)))*(1-roll);
     y-=.0051f*sinf(PI*t)*cosf(2*a+layer);
    }
    V pos=along(along(rise(head,y),fw,-.009f+z*.009f*cap),ray,radius);
    pos=along(pos,rt,v*v*(look==1?-.025f:.014f));
    cur[j]=(GuardPoint){pos,ray,u*6,t*.87f};
    if(!j)continue;
    V tangent=sub(pos,cur[j-1].p);
    V n=unit(cross(tangent,cross(ray,up)));
    cur[j].n=n;
    if(j==1)cur[0].n=n;
    else cur[j-1].n=unit(add(n,cur[j-1].n));
   }
   if(!layer)cur[rows].n=up;
   if(i)for(int j=1;j<=rows;j++){
    float t=(float)j/rows;
    int edge=layer==2&&j==(rows==32?5:rows==12?2:1);
    int c=!layer?field:layer==1?(t<.32f?linen:sash):t>.77f?dye(sash,.83f):linen;
    if(layer==2&&look!=1)c=t>.27f?sash:linen;
    if(edge)c=dye(gold,.64f+.091f*sinf(i*.71f));
    if(look==1&&!edge)c=dye(c,.88f);
    guardPatch(prev[j-1],cur[j-1],cur[j],prev[j],c,edge?255:246);
   }
   memcpy(prev,cur,(rows+1)*sizeof(GuardPoint));
  }
 }
}
// Carry the jaw into the collar with a shadowed throat and a higher
// rear collar, so that head pitch does not expose an open cylinder.
static void guardNeck(V neck,V fw,V rt,V nape,int look,int field,int sash,int gold,int fine){
 int count=state==STUDY?36:fine?16:9;
 int pigment=look==2||look==3?0x8b513a:look==1||look==5?0xb97354:0x9e654c;
 Vertex prev[14];
 for(int i=0;i<=count;i++){
  float u=(float)i/count,a=TAU*u,x=sinf(a),z=cosf(a);
  V radial=add(mul(fw,z),mul(rt,x));
  Vertex ring[14];
  loop(j,14){
   float t=j/8.f;
   float cord=.0039f/(1+75*(fabsf(x)-.23f-.59f*t)*(fabsf(x)-.23f-.59f*t))*max(0.f,z);
   float radius=(look==1||look==3?.059f:.064f)+.012f*(1-ease(t,0,.41f))+.008f*ease(t,.6f,1)+cord;
   V center=between(rise(neck,-.015f),along(nape,up,.037f),t);
   V normal=unit(rise(radial,.18f-.51f*t));
   // The jaw casts its deepest shadow just above the collar at
   // the front. A turning jaw leads the tether to the clavicle.
   float plane=dot(radial,lastHeadF);
   float pocket=ease(plane,-.48f,.81f);
   float shade=.88f-(.37f+.25f*pocket)*ease(t,.17f,.68f)+cord*11;
   radius+=ease(t,.42f,.87f)*(.004f+.004f*pocket);
   int color=dye(pigment,shade);
   if(j>=9){
    float b=((float[]){0,.36f,.81f,.95f,1})[j-9];
    float seam=.058f-.034f*z+.005f*x+.005f*sinf(4*a+.8f);
    center=rise(neck,-.023f+b*(seam+.023f));
    radius=.103f-.027f*b+.004f*sinf(4*a+b)-.011f*ease(b,.94f,1.f);
    normal=unit(rise(radial,.26f+.83f*ease(b,.6f,1)));
    color=j==13?dye(field,.53f):j==12?dye(sash,.75f):field;
   }
   ring[j]=(Vertex){along(center,radial,radius),normal,{color>>16,color>>8,color,j<9||j==13?255:246},3*u,t};
   if(!i||!j||j==9)continue;
   Vertex patch[]={prev[j-1],ring[j-1],ring[j],prev[j]};
   if(j==13)loop(k,4)patch[k].c[3]=255;
   if(j==12&&state==STUDY){
    rod(ring[j].p,prev[j].p,.0013f,dye(gold,.73f));
   }
   data[num++]=patch[0];data[num++]=patch[1];data[num++]=patch[2];
   data[num++]=patch[0];data[num++]=patch[2];data[num++]=patch[3];
  }
  memcpy(prev,ring,sizeof ring);
 }
}
typedef struct {int look,silk,sash,jewel,field;} UniformDye;
static UniformDye uniformFor(int id){
 int captain=id==1,look=state==LESSON?8:captain?ch:7+mob[id].type;
 int silk=look==1||look==3||look==8;
 const int palette[]={0x9e3827,0xb44364,0x375985,0x15867a,0xb98648,0x644771,0x97152e,0x872931,0x99753d,0x546683};
 int sash=state==LESSON?0xf1dfb2:palette[look],jewel=look==2||look==3?0x38c6c2:look==1?0xc583f9:0xa92b24;
 const int coats[]={0x471e22,0x48203b,0x223752,0x195059,0x573024,0x191b2f,0x651831,0x402322,0x484032,0x213148};
 int field=state==LESSON?0x4d616f:coats[look];
 if(mob[id].hurt>10&&state==PLAY)field=0x854339;
 return (UniformDye){look,silk,sash,jewel,field};
}
static int receiveCostume(int id,int sleeves);
static void rivalCoat(int id,UniformDye u);
// Both the worker and main thread draw an escort. Compute its gaze
// once on the simulation pose before publishing the costume job.
typedef struct {int stamp,tick,chapter;float offset;} EscortLook;
static EscortLook escortLook[N+1];
static void trackEscort(int id,V fw){
 EscortLook *prev=&escortLook[id];
 float gap=wrap(yaw(sub(hero.p,mob[id].p))-yaw(fw));
 float want=mob[id].hp?.72f*clamp(gap,-.52f,.52f)*(1-ease(fabsf(gap),1.55f,2.97f))+.4f*balance[id].neck:0;
 int dt=frame-prev->stamp;
 if(prev->chapter==ch&&age>1&&dt>=0&&dt<=3&&age-prev->tick==dt){
  float delta=want-prev->offset;
  want=prev->offset+clamp(delta*(dt==1?.26f:.45f),-.042f*dt,.042f*dt);
 }
 *prev=(EscortLook){frame,age,ch,want};
}
static void enemy(int id,V hip,V neck,V fw,V rt,int metal,int gold,int cloth){
 int fine=state==STUDY||state==FINALE||state==TRUCE;
 UniformDye u=uniformFor(id);
 int captain=id==1,look=u.look,silk=u.silk,crown=look==6;
 int helm=look==0||look==2||look==4||look==7;
 int field=u.field,sash=u.sash,jewel=u.jewel;
 V head=along(rise(neck,.16f),fw,.016f);
 // Yaw is shared by face, headdress and ornaments. Looking into
 // the attack keeps the eyes level as the torso loads and recoils.
 float turn=state==FINALE?0:.024f*sinf(frame*.024f+id);
 if(state==PLAY&&id>1)turn+=escortLook[id].offset;
 else if(state==PLAY&&mob[id].hp){
  float diff=wrap(yaw(sub(hero.p,mob[id].p))-yaw(fw));
  turn+=clamp(diff,-.52f,.52f)*.72f*(1-ease(fabsf(diff),1.55f,2.97f))+.40f*balance[id].neck;
 }else if(state==FINALE){
  float diff=wrap(yaw(sub(cuePosition(0,age),cuePosition(1,age)))-yaw(fw));
  float t=age-cuts[cut].hit;
  turn+=clamp(diff,-.48f,.48f)*(1-ease(t,0,17))+.26f*pulse(t,0,9,36);
 }else if(state==STUDY)turn=(wide?.068f:.024f)*sinf(frame*.02f);
 V gaze=dir(yaw(fw)+turn),perp=cross(gaze,up);
 enemyFace(id,head,gaze,perp,fw);
 int fitted=escortFace?0:receiveCostume(id,0);
 if(fitted==2)return; // The worker also fitted the neck and helmet.
 if(!fitted)rivalCoat(id,u);
 // Fit the nape to the same tilted skull that carries the face.
 V scalp=unit(cross(lastHeadR,lastHeadF)),nape=along(along(head,scalp,-.059f),lastHeadF,-.021f);
 guardNeck(neck,fw,rt,nape,look,field,sash,gold,fine);
 // Escorts and lesson figures keep the simple cowl. Named rivals
 // use the folded yoke bound to the actual posed coat in courtCoat.
 if((!captain||state==LESSON)&&(!cheap||captain)){
  int rows=fine?40:captain?20:12;
  // The collar is fixed to the neck. Its lower corners ride the
  // same clavicle translation as the moving shoulder caps.
  V advance[2];
  loop(q,2){
   V socket=along(rise(neck,-.097f),rt,q?.192f:-.192f);
   advance[q]=sub(armRoot(socket,gripWrist(tailorPose,q),fw),socket);
  }
  GuardPoint prev[5];
  for(int i=0;i<=rows;i++){
   float t=i/(float)rows,a=TAU*t,x=sinf(a),z=cosf(a);
   V ray=add(mul(fw,z),mul(rt,x));
   GuardPoint row[5];
   float back=max(0.f,-z);
   int pattern=look-7;
   float cape=((float[]){.077f,.139f,.06f})[pattern];
   float breadth=((float[]){.098f,.12f,.12f})[pattern];
   float shoulder=back*back*cape;
   float flap=cosf(7*a+.35f*sinf(frame*.049f+id));
   float wind=back*clamp(mob[id].speed,0,1);
   float drop=.10f+.033f*z+.038f*max(0,z)*fabsf(x)+shoulder;
   drop+=.017f*flap*back-.057f*wind;
   float shoulderWeight=ease(fabsf(x),.49f,.965f);
   drop+=shoulderWeight*max(0,.071f-drop);
   loop(j,5){
    float d=((float[]){1,.953f,.704f,.45f,0})[j];
    float neckR=.107f+.011f*sinf(a*3+j*.68f);
    float full=neckR+d*breadth+back*d*.026f*flap;
    float tuck=.014f*sinf(5*a+2*d)+.007f*sinf(9*a-3*d);
    full+=d*tuck;
    V w=along(along(neck,rt,x*full),fw,z*(neckR+d*(.104f+.046f*back+.057f*wind+tuck)));
    w=along(w,rt,.026f*back*d*sinf(frame*.04f+a));
    w=rise(w,.04f-d*drop-.008f*x*(j%2?-1:1));
    w=along(w,advance[x>0],.59f*d*shoulderWeight);
    V n=unit(along(rise(ray,.42f+.41f*d-.52f*back*d),cross(ray,up),-.32f*d*cosf(5*a+2*d)));
    row[j]=(GuardPoint){w,n,t*3,d*.47f};
    if(i&&j){
     int edge=j==1&&(captain||silk);
     int color=edge?dye(gold,.68f):j==3?field:j==2&&silk?dye(field,.82f):dye(sash,j==4?.64f:.81f);
     int material=edge?255:246;
     guardPatch(prev[j-1],row[j-1],row[j],prev[j],color,material);
     if(captain&&j==2&&silk){
      V p=along(prev[j].p,prev[j].n,.004f),q=along(w,n,.004f);
      plane(p,q,rise(q,.005f),rise(p,.005f),n,gold,255);
      if(fine&&i%2==0)guardStone(p,n,unit(cross(n,up)),.011f,gold,jewel);
     }
    }
   }
   memcpy(prev,row,sizeof row);
  }
 }
 int headStart=num;
 fw=gaze;rt=perp;
 // Headgear sits above the eyebrows. Keep cheek guards to the rear.
 int sectors=state==STUDY?64:fine?28:cheap?12:18;
 if(!helm&&!crown)guardWrap(head,fw,rt,look,sash,field,gold,fine);
 else{
  // Close the lining inside the skull. The rim slopes from the brow
  // down behind the ears and the outer plate meets the coronet.
  static const float heights[]={.025,.025,.028,.032,.038,.043,.062,.077,.100,.121,.139,.153,.164,.170};
  static const float widths[]={.073,.094,.105,.111,.113,.113,.115,.118,.116,.110,.098,.081,.052,0};
  float point=look==2?.077f:look==0?.047f:look==4?.088f:look==6?.039f:.03f;
  GuardPoint prev[14];
  for(int k=0;k<=sectors;k++){
   float u=(float)k/sectors,a=TAU*u,z=cosf(a),x=sinf(a);
   V ray=add(mul(fw,z),mul(rt,x));
   GuardPoint cur[14];
   loop(j,14){
    float t=j/13.f,fold=cosf(14*a+.31f*t);
    float h=heights[j]+(.018f*z-.008f)*(1-ease(t,.32f,.67f))+point*ease(t,.59f,1);
    float radius=widths[j]+(helm?.0013f:.003f)*fold*pulse(t,.38f,.74f,1);
    V at=along(along(rise(head,h),fw,-.007f+.006f*z*(1-ease(t,.67f,1))),ray,radius);
    V norm=unit(rise(along(ray,cross(ray,up),.14f*sinf(14*a)*sin(PI*t)),j<=2?-1.f:j<=5?-.17f:.08f+2.4f*ease(t,.65f,1)));
    cur[j]=(GuardPoint){at,norm,u*4,t};
    if(k&&j){
     int edge=j==4||j==6;
     int color=edge?dye(gold,j==4?.81f:.61f):helm?0x4c5057:j<6?field:sash;
     if(look==4&&j>6){
      float flute=cosf(8.f*TAU*(k-.5f)/sectors);
      color=dye(0x916039,.74f+.22f*flute);
      if(fine&&k%(sectors/8)==0)rod(cur[j-1].p,cur[j].p,.0019f,0xc9904b);
     }
     guardPatch(prev[j-1],cur[j-1],cur[j],prev[j],color,edge?255:helm?241:246);
    }
   }
   memcpy(prev,cur,sizeof cur);
  }
 }
 if((captain||fine)&&!crown){
  V setting=along(rise(head,.083f),fw,helm?.119f:.134f);
  tube(along(setting,fw,-.040f),setting,.009f,.016f,dye(gold,.72f),12);
  if(fine){
   V root=along(setting,fw,-.004f);
   tube(root,setting,.017f,.016f,dye(gold,.51f),14);
   brooch(setting,fw,rt,up,.026f,0);
   tube(setting,along(setting,fw,.005f),.009f,.0075f,gold,12);
   tube(along(setting,fw,.005f),along(setting,fw,.010f),.0075f,.0035f,jewel,9);
  }else guardStone(setting,fw,rt,.024f,gold,jewel);
 }
 if(crown){
  // The tiara springs from a continuous band, set over the coif.
  float radius=.124f;
  V last=fw;
  V crownBase=along(head,fw,-.006f);
  for(int i=1;i<=sectors;i++){
   V next=add(mul(fw,cosf(TAU*i/sectors)),mul(rt,sinf(TAU*i/sectors)));
   V a=along(rise(crownBase,.071f),last,radius),b=along(rise(crownBase,.071f),next,radius);
   V n=unit(add(last,next));
   guardPatch((GuardPoint){a,n,i*.25f,0},(GuardPoint){b,n,(i+1)*.25f,0},
    (GuardPoint){rise(b,.027f),n,(i+1)*.25f,.25f},(GuardPoint){rise(a,.027f),n,i*.25f,.25f},0x7b4226,242);
   if(fine){rod(a,b,.0025f,gold);rod(rise(a,.027f),rise(b,.027f),.0025f,gold);}
   last=next;
  }
  for(int i=-3;i<=3;i++){
   float a=.45f*i;
   V normal=add(mul(fw,cosf(a)),mul(rt,sinf(a)));
   V tangent=cross(normal,up);
   V root=along(rise(crownBase,.085f),normal,radius);
   V tip=along(rise(root,.085-.014*abs(i)),normal,-.014);
   V mid=along(between(root,tip,.38),normal,.012f);
   V l=along(mid,tangent,.023),r=along(mid,tangent,-.023);
   plane(root,l,tip,r,normal,0x7b4929,255);
   if(fine){rod(l,tip,.0022,gold);rod(r,tip,.0022,gold);
    rod(root,l,.0018,gold);rod(root,r,.0018,gold);}
   if(fine||!i)guardStone(along(mid,normal,.002),normal,tangent,.015,gold,jewel);
  }
 }
 // Two officers wear dyed horsehair crests. Tapered overlapping
 // ribbons arc back from the brass socket with subdued inertial swing.
 if(captain&&look==4){
  V tip=along(rise(head,.247f),fw,-.007f);
  tube(tip,rise(tip,.021f),.041f,.023f,0xcd9252,12);
  tube(rise(tip,.021f),rise(tip,.049f),.023f,.002f,0xc98d3e,9);
 }
 if(captain&&(look==0||look==2||look==3)){
  float height=look==0?.196f:look==2?.247f:.191f;
  V socket=along(rise(head,height-.026),fw,-.027);
  if(look==3)socket=along(along(rise(head,.119f),rt,-.079f),fw,.055f);
  // Narrow, dark socket with a pair of turned brass lips. A cluster of
  // horsehair bends around it and falls in clumps of unequal length.
  tube(socket,rise(socket,.031f),.019f,.013f,dye(gold,.47f),9);
  if(fine){
   loop(i,2){V foot=rise(socket,.005f+.021f*i);
    tube(foot,rise(foot,.004f),.020f-.004f*i,.019f-.004f*i,dye(gold,.86f),12);}
  }
  V stem=rise(socket,.029f);
  int close=state==STUDY,count=close?44:fine?16:6,n=close?17:fine?10:6;
  float spread=look==3?-.093f:look==2?.075f:.005f;
  int dye0=look==3?0x136f68:look==2?0x193755:0x8a2c24;
  float sway=.013f*sinf(frame*.061f+look)+.007f*sinf(frame*.042f);
  for(int strand=0;strand<count;strand++){
   GuardPoint prev[2];
   float k=(strand*23%count)/(float)(count-1)-.5f;
   float depth=sinf(strand*13.226f+look),drift=cosf(strand*5.179f+.27f);
   float reach=.214f+.032f*depth+.028f*drift;
   float arc=(look==3?.099f:look==0?.126f:.16f)+.012f*drift;
   float fall=.201f+.066f*k+.034f*depth;
   float gloss=.70f+.19f*drift+.08f*depth;
   for(int j=0;j<=n;j++){
    float t=j/(float)n,u=t*t,volume=t*(2.f-t);
    float sweep=u*(reach+sway*t)+.009f*depth*(1-u);
    float bend=arc*sinf(t*2.52f)-u*fall;
    V p=along(rise(stem,bend),fw,-sweep);
    float split=.019f+.076f*volume;
    p=along(p,rt,spread*t+k*split+u*(.009f*drift+sway+.004f*sinf(9*t+depth*2)));
    V side=unit(rise(along(rt,fw,k+.44f*drift),-.21f*depth));
    V normal=unit(rise(along(fw,rt,k*.8f+.21f*depth),t*2.f));
    float width=(close?.0045f:fine?.008f:.016f)*(.46f+1.04f*sinf(t*2.2f))*(1-.979f*ease(t,.63f,1.f));
    GuardPoint cur[2];
    loop(h,2)cur[h]=(GuardPoint){along(p,side,(h?1:-1)*width),normal,(float)h,t};
    int col=dye(dye0,gloss*(.67f+.39f*sinf(2.85f*t))+.18f*pulse(t,.09f,.41f,.56f));
    if(j)guardPatch(prev[0],prev[1],cur[1],cur[0],col,255);
    memcpy(prev,cur,sizeof cur);
   }
  }
 }
 if(captain&&look==5){
  // Khalid's polished half-mask picks up a narrow edge of the key.
  // Its central ridge leaves both eye sockets open.
  int steps=fine?28:10;
  V prev[3]={0};
  loop(i,steps+1){
   float k=(float)i/steps,a=2.84f*(k-.5f),x=sinf(a),z=cosf(a);
   V n=add(mul(fw,z),mul(rt,x));
   float bridge=expf(-32*x*x);
   V p[3]={
    rise(along(head,n,.107f+.029f*bridge),-.026f+.016f*bridge-.011f*fabsf(x)),
    rise(along(head,n,.113f+.027f*bridge),-.066f-.008f*bridge),
    rise(along(head,n,.092f+.016f*bridge),-.153f+.068f*fabsf(x))};
   if(i){
    loop(j,2)guardPatch((GuardPoint){prev[j],n,2*k-2.f/steps,j*.5},(GuardPoint){p[j],n,2*k,j*.5},
     (GuardPoint){p[j+1],n,2*k,.5f+j*.5f},(GuardPoint){prev[j+1],n,2*k-2.f/steps,.5f+j*.5f},0x98adbe,248);
    rod(prev[0],p[0],.003f,0xbdd7e8);
    if(fine)rod(prev[2],p[2],.0026f,gold);
   }
   if(i==steps/2)rod(p[0],p[2],.003f,gold);
   memcpy(prev,p,sizeof prev);
  }
 }
 if(captain&&(look==1||look==3||look==2)){
  // Paired temple clasps, a short amber drop or a crescent of pearls.
  for(int side=-1;side<=1;side+=2){
   V temple=along(along(rise(head,.052f),rt,side*.103f),fw,.052f);
   float sway=.009f*sinf(frame*.076f+side);
   int pieces=look==3?5:look==1?3:1;V old=temple;
   loop(j,pieces){
    V p=along(rise(temple,-.024f*(j+1)),fw,sway*(j+1)/pieces);
    rod(old,p,.0019f,gold);
    tube(rise(p,.008f),p,.003f,.009f,look==1?gold:0xd8ecff,6);
    tube(p,rise(p,-.008f),.009f,.003f,j==pieces-1?jewel:gold,6);
    old=p;
   }
  }
 }
 int veilStart=num;
 if(helm||silk||look==5||look==9||look==6){
  // Drape mail or silk along the sides and back, never over the face.
  int panels=fine?38:10;
  int clothVeil=!helm;
  GuardPoint prev[5];
  for(int i=0;i<=panels;i++){
   float u=(float)i/panels,start=look==6?1.45f:1.20f;
   float a=start+(TAU-2*start)*u;
   V n=add(mul(fw,cosf(a)),mul(rt,sinf(a)));
   GuardPoint row[5];
   float back=max(0,-cosf(a)),drop=clothVeil?.224f+.175f*back:.168f+.06f*back;
   if(look==1||look==3)drop+=.122f*back+.044f*sinf(a*4);
   if(look==5)drop-=.073f;
   if(look==6)drop=.142f+.076f*back;
   float swing=sinf(frame*.061f+id+TAU*u)*.022f;
   loop(j,5){
    float y=j==4?1:j*.316f;
    float radius=.102f+.015f*ease(y,0,.37f)+y*(.012f*sinf(9*a)+(clothVeil?.027f+.068f*back:.016f));
    if(look==6)radius=.104f+.005f*sinf(12*a+1.9f*y)+.006f*y+.017f*back*y;
    V p=along(rise(head,.064f-drop*y),n,radius);
    p=along(p,rt,y*y*swing*(look==6?.24f:1));
    row[j]=(GuardPoint){p,unit(along(n,rt,.19f*cosf(a*9))),u*2,y};
    if(i&&j)guardPatch(prev[j-1],row[j-1],row[j],prev[j],j==4?dye(gold,.72f):look==6?field:clothVeil?sash:0x978e80,j==4?255:clothVeil?242:248);
    if(fine&&j&&(!i||i==panels))rod(row[j-1].p,p,.0025,gold);
   }
   memcpy(prev,row,sizeof row);
  }
 }
 // Transport helmet, mask and clasps rigidly with the rendered face.
 // The free ends of the veil inherit less pitch than the crown.
 V pitch=sub(lastHeadF,gaze),roll=sub(scalp,up),turnSide=sub(lastHeadR,perp);
 for(int i=headStart;i<num;i++){
  Vertex *pt=&data[i];V delta=sub(pt->p,head);
  float stiffness=i<veilStart?1.f:ease(delta.y,-.24f,.045f);
  V d=add(add(mul(pitch,dot(delta,gaze)),mul(roll,delta.y)),mul(turnSide,dot(delta,perp)));
  pt->p=along(pt->p,d,stiffness);
  pt->n=add(add(mul(lastHeadF,dot(pt->n,gaze)),mul(scalp,pt->n.y)),mul(lastHeadR,dot(pt->n,perp)));
 }
}
