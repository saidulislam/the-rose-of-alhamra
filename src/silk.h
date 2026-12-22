// Simulate the scarf centreline in world space. Keep a circular envelope
// around each link, large enough to contain both selvages and their twist.
enum {LINKS=20};
static V ribbon[LINKS+1],oldRibbon[LINKS+1],selvage[LINKS+1];
static float halfSilk(int j){return .056f+.059f*ease(j,0,6)+.006f*ease(j,9,16)-.025f*ease(j,15,20);}
static V silkProject(V p,int link){
 float r=halfSilk(link);
 loop(m,actors){
  int id=ids[m];Volume *h=hull[id];
  V off=sub(p,figure[id].neck);if(dot(off,off)>7.5f)continue;
  if(dot(off,off)<1.7f){
   for(int k=0;k<CONTACT_HULL;k++){
    // The padded sword hull exaggerates the back by up to 12 cm.
    // Use the coat surface there, retaining arm, leg and weapon tests.
    if(!id && k<18 && (k<=5 || link<13))continue;
    V away=sub(p,h[k].center);
    p=add(p,pushOut(away,h[k].radius+r+.006f,mul(figure[id].chestDir,-1)));
   }
  }
  if(state==FREE)continue;
  Pose *s=&figure[id].hand;
  V d=sub(p,bladePoint(*s,interval(s,p)));
  p=add(p,pushOut(d,r+.067f,s->side));
 }
 p.y=max(p.y,r+.016f);
 return p;
}
static void weave(){
 static int valid,stamp,was;
 Figure*g=figure;
 // Start inside the rear fold of the shawl. A bias-cut end follows
 // the curvature of the upper back and falls clear of the belt.
 V back=mul(g->chestDir,-1),side=g->crossDir;
 V pin=along(along(rise(g->neck,-.006f),back,.115f),side,-.012f);
 const float step=.042f;
 V rest[LINKS+1];rest[0]=pin;
 for(int i=1;i<=LINKS;i++){
  float u=(float)i/LINKS,y=step*i;
  V spine=between(g->neck,g->hip,clamp(y/.61f,0,1));
  float depth=.127f+.137f*(1-expf(-16*y))-.035f*ease(y,.26f,.48f)+.098f*ease(y,.51f,.91f);
  V surface=along(along(spine,back,depth),side,-.019f-.098f*sinf(u*2.52f)+u*.014f*sinf(frame*.034f-u*4));
  surface.y=pin.y-y+.023f*ease(i,0,3);
  rest[i]=along(rest[i-1],unit(sub(surface,rest[i-1])),step);
 }
 int ticks=frame-stamp;
 if(valid&&(state==PAUSE||(!ticks&&was==state&&len(sub(pin,ribbon[0]))<.00001f)))return;
 int reset=!valid||ticks<=0||ticks>6||was!=state||age<2||len(sub(pin,ribbon[0]))>.57f;
 // Isolated skipped presentations preserve momentum instead of
 // snapping the trailing edge to a ruler-straight profile.
 int steps=reset?1:ticks;
 static V flow,priorBack;
 if(reset){flow=zero;priorBack=back;}
 if(state==FREE)actors=0;
 if(reset){
  for(int i=0;i<=LINKS;i++){
   V p=rest[i];
   ribbon[i]=oldRibbon[i]=p;
  }
 }
 valid=1;stamp=frame;was=state;
 V carry=mul(sub(pin,ribbon[0]),1.f/steps);
 // Advance skipped presentations at the same fixed 60 Hz step. Do not
 // multiply the previous velocity by the number of frames skipped.
 loop(tick,steps){
  oldRibbon[0]=ribbon[0];
  ribbon[0]=along(pin,carry,tick+1-steps);
  flow=between(flow,carry,.18f);
  float travel=ease(len(flow),.014f,.098f);
  // A rapid pivot carries the gathered fabric across the shoulders.
  // Rotate the old position as well to keep contact from launching it.
  float yawStep=atan2f(-dot(priorBack,side),dot(priorBack,back))/(steps-tick);
  float swing=sinf(yawStep),turn=cosf(yawStep);
  priorBack=add(mul(priorBack,turn),mul(cross(up,priorBack),swing));
  V delta[LINKS+1];delta[0]=carry;

  for(int j=1;j<=LINKS;j++){
   float u=(float)j/LINKS,phase=(frame+tick+1-steps)*.092f-u*6.3f;
   V p=ribbon[j],vel=capped(sub(p,oldRibbon[j]),.063f);
   V offset=sub(p,oldRibbon[0]);offset.y=0;
   V spin=add(mul(offset,turn-1),mul(cross(up,offset),swing));
   float slip=ease(u,.08f,.94f);
   delta[j]=add(mul(carry,.92f-.34f*slip),mul(spin,1-.56f*slip));
   V base=add(p,delta[j]);
   oldRibbon[j]=base;
   V tangent=unit(sub(p,sub(ribbon[j-1],delta[j-1])));
   V normal=unit(cross(reset?side:selvage[j],tangent));
   // Normal drag responds to the fabric's world velocity. The
   // integrator stores velocity relative to the moving shoulders.
   float pressure=dot(add(vel,delta[j]),normal);
   V force=mul(normal,clamp(-.09f*pressure,-.003f,.003f));
   force=along(force,side,u*(.00028f+.0016f*travel)*sinf(phase));
   force=along(force,back,.00028f+.0012f*travel);
   force.y+=-.002725f+.00024f*cosf(phase);
   force=along(force,sub(rest[j],base),.007f+.017f*(1-u));
   float turnDrag=clamp(fabsf(yawStep)*3.f,0.f,1.f);
   float foldWave=slip*clamp(fabsf(pressure)*32.f,0.f,1.f);
   force=along(force,normal,.0011f*foldWave*sinf(phase*1.6f));
   ribbon[j]=add(add(base,force),mul(vel,.876f+.047f*slip-.046f*travel-.14f*turnDrag));
  }
  for(int pass=0;pass<5;pass++){
   // Alternating stretch and bend constraints. The sewn end is fixed.
   for(int j=LINKS;j>1;j--){
    V d=sub(ribbon[j],ribbon[j-1]);
    V shift=mul(d,.5f*(1-step/max(.0001f,len(d))));
    ribbon[j]=sub(ribbon[j],shift);
    ribbon[j-1]=add(ribbon[j-1],shift);
   }
   for(int j=1;j<=LINKS;j++){
    V q=ribbon[j];
    if(j<LINKS)q=between(q,between(ribbon[j-1],ribbon[j+1],.5f),.29f);
    V d=unit(sub(q,ribbon[j-1]));
    float u=(float)j/LINKS;
    // Ease out of the seam, with a long free section. Momentum lifts
    // the fabric while travelling. At rest it settles against the coat.
    float fit=.83f*(1-ease(j,0,5))+.008f*(1-u);
    V toward=unit(sub(rest[j],ribbon[j-1]));
    d=unit(between(d,toward,fit));
    // Transport the tangent down the strip. During a sudden reversal
    // the old free end can sit on top of the clasp. Keep the next link
    // in a cone so the surface cannot fold through itself in one step.
    if(j>1){
     V prior=unit(sub(ribbon[j-1],ribbon[j-2]));
     float turn=dot(d,prior);
     if(turn<.924f){
      V bend=along(d,prior,-turn);
      if(dot(bend,bend)<.0001f)bend=along(back,prior,-dot(back,prior));
      d=add(mul(prior,.924f),mul(unit(bend),.3824029f));
     }
    }
    // Limit upward folds during a dash or the cloth can accordion
    // around the collar when a strike ends in a deep crouch.
    float drop=.49f-.31f*travel;
    if(j>3 && d.y>-drop){
     V h=v(d.x,0,d.z);
     if(dot(h,h)<.0001f)h=back;
     d=rise(mul(unit(h),sqrtf(1-drop*drop)),-drop);
    }
    V pt=along(ribbon[j-1],d,step);
    float gap=dot(sub(pt,rest[j]),back);
    if(gap<-.004f)pt=along(pt,back,-.004f-gap);
    ribbon[j]=silkProject(pt,j);
   }
  }
 }
 float roll=clamp(dot(flow,side)*3,-.28f,.28f);
 V previous=side;
 loop(j,LINKS+1){
  V tangent=unit(sub(ribbon[min(j+1,LINKS)],ribbon[max(0,j-1)]));
  float free=ease(j,4,20);
  V local=sub(ribbon[j],oldRibbon[j]);
  float flutter=clamp(dot(local,side)*6.f,-.32f,.32f);
  float twist=.135f*sinf(j*.38f)+(.018f+.113f*free)*sinf(frame*.032f-j*.29f)
      +free*(1.63f*roll+flutter+clamp(dot(local,back)*5.f,-.22f,.22f));
  V aim=along(side,cross(tangent,side),twist);
  V across=between(previous,aim,.34f);
  // Angular momentum at the free edge lags the shoulder. Reject an
  // inverted basis when a cut swings the whole upper body around.
  if(!reset&&dot(across,selvage[j])>.45f*halfSilk(j))
   across=between(across,unit(selvage[j]),.52f*j/LINKS);
  across=along(across,tangent,-dot(across,tangent));
  if(dot(across,across)<.004f)across=g->crossDir;
  previous=unit(across);selvage[j]=mul(previous,halfSilk(j));
  if(testing&&j)loop(m,actors){
   Pose*s=&figure[ids[m]].hand;
   loop(h,3)loop(k,3){
    V a=along(ribbon[j-1],selvage[j-1],h-1),b=along(ribbon[j],selvage[j],h-1);
    V c=between(a,b,.5f*k);
    float gap=len(sub(c,bladePoint(*s,interval(s,c))))-.024f;
    silkChecks++;if(gap<0){silkHits++;printf("silkHit %d j%d k%d id%d\n", frame,j,k,ids[m]);}silkMin=min(silkMin,gap);
   }
  }
 }
}
// Fold crests sit off the shoulder line. Bind only the exposed seam.
static void shawl(V neck,V fw,V rt){
 // A bias cut, gathered on the sword side. Follow a continuous section
 // through the rolls and compute the normals from the woven surface.
 int detail=state==STUDY?3:state==FINALE||state==FREE?2:1;
 int steps=detail==3?54:detail==2?24:18,rows=12*detail;
 // The crossing folds tighten on the leading clavicle. Each course
 // runs diagonally across the collar instead of stacking level rings.
 float pull=clamp(dot(sub(tailorPose.hand,neck),rt)*2.f,-.86f,.86f);
 float riseArm=ease(tailorPose.hand.y-neck.y,-.41f,.03f);
 float breath=.0036f*sinf(.037f*frame);
 // The lower seam sits inside the gorget. The top two rolls are
 // supported by the collar, keeping the scarf off the breastplate.
 static const float h[]={-.062,-.047,-.032,-.025,-.018,-.012,-.004,.004,.010,.020,.030,.038,.037};
 static const float w[]={.065,.094,.110,.113,.110,.123,.122,.111,.116,.111,.103,.090,.047};
 // The folds have a fixed cross-section. Sample that section once
 // at each resolution. The pull, lift, breath and normals stay live.
 typedef struct {float height,dip,width;int col;} Collar;
 static Collar profiles[3][55][37];
 static int ready[3];
 int prepare=!ready[detail-1];
 ready[detail-1]=1;
 RobePoint prev[37],now[37];
 for(int i=0;i<=steps;i++){
  float a=i*TAU/steps,c=cosf(a),s=sinf(a);
  V points[37];
  for(int j=0;j<=rows;j++){
   int k=min(j/detail,11);
   float t=(float)j/rows,b=(float)j/detail-k;
   #define CR(x) (x[k]+.5f*b*(x[k+1]-x[max(0,k-1)]+b*(2*x[max(0,k-1)]-5*x[k]+4*x[k+1]-x[min(12,k+2)]+b*(3*(x[k]-x[k+1])+x[min(12,k+2)]-x[max(0,k-1)]))))
   Collar *point=&profiles[detail-1][i][j];
   if(prepare){
   float pleat=sin(8*a+6*t+.6f*cosf(a*3));
   float ripple=.009f*sinf(3*a+t*4)+.007f*sinf(5*a-t*5)+.004f*pleat;
   float dip=(.016f-.006f*t)*c+.006f*sinf(1.3f+2*a+5*t)+.004f*sinf(a-t*2);
    // The neckline seam is held by the knot over the right
    // clavicle. A slack diagonal loop hangs below the chin.
    float looped=(1.f-ease(t,.46f,.95f))*max(c,0.f);
    point->height=CR(h)+.0028f*pleat-looped*(.027f+.026f*s)
       +.009f*s*(1.f-t)+.007f*sinf(a+.45f+5.f*t);
    point->dip=dip+.011f*s*(1-2*t);
    point->width=CR(w)+ripple*.48f+.0031f*sinf(37*t+3*a)
        +.042f*looped+.008f*(1-t)*s*s;
    int crease=j==4*detail||j==7*detail;
    float ao=.46f+.52f*sinf(t*PI);
    ao*=.92f+.08f*sinf(3*a+13*t);
    point->col=crease?0x4a1020:dye(0x781629,ao);
   }
   float y=point->height-(point->dip-.006f*pull*s-.008f*s*riseArm-breath);
   // Compress a roll under the raised jaw and feed the slack to
   // the opposite shoulder. Keep the neck opening and pinned edge.
   float free=pulse(t,.04f,.51f,.99f);
   float bias=.014f*s+.009f*sinf(a*2.f+t*3.6f);
   y+=free*(bias-.005f*c+.004f*pull*s);
   float width=point->width+free*(.012f*s+.006f*c*riseArm-.005f*pull*c);
   points[j]=armorAt(neck,fw,rt,width*s,y,(width*.83f+.012f)*c);
   #undef CR
  }
  for(int j=0;j<=rows;j++){
   V ray=add(mul(fw,c),mul(rt,s*.8f));
   V edge=sub(points[min(rows,j+1)],points[max(0,j-1)]);
   V n=unit(rise(mul(ray,edge.y),-dot(ray,edge)));
   float t=(float)j/rows;
   now[j]=(RobePoint){points[j],n,(float)i*5/steps,t};
   if(i&&j){
    int col=profiles[detail-1][i][j].col;
    robePatch(prev[j-1],now[j-1],now[j],prev[j],col,j<=detail*2?236:j>9*detail?246:242);
   }
  }
  memcpy(prev,now,(rows+1)*sizeof(RobePoint));
 }
}
// Both ends share a folded back. The shorter return lies on the
// outside of the longer panel. Its camber opens as the air catches it.
static void silkTail(){
 enum {COLS=12};
 static const float bias[COLS+1]={-1,-.945f,-.81f,-.63f,-.42f,-.20f,.01f,.22f,.42f,.63f,.81f,.945f,1};
 V outer[LINKS+1];
 loop(j,LINKS+1){
  V warp=sub(ribbon[min(j+1,LINKS)],ribbon[max(0,j-1)]);
  outer[j]=unit(cross(warp,selvage[j]));
 }
 // Round off the gold-bound corners and cut the bottom on a shallow
 // diagonal. Shorten the warp before sampling the curve so the tips
 // remain inside the same contact envelope as the simulation.
 for(int fold=0;fold<2;fold++){
  int rows=fold?14:LINKS,cols=fold?6:COLS;
  RobePoint cloth[LINKS+1][COLS+1];
  for(int j=0;j<=rows;j++){
   float t=(float)j/rows,loose=ease(t,.27f,1.f);
   V drift=sub(ribbon[j],oldRibbon[j]);
   float air=clamp(len(drift)*13.f,0.f,1.f);
   float load=clamp(dot(drift,outer[j])*14.f,-1.f,1.f);
   float wave=.58f*sinf(7.6f*t)+(.05f+.37f*air)*sinf(7.6f*t-.065f*frame);
   float curl=.37f*sinf(10*t)+(.06f+.41f*air)*sinf(10*t-.107f*frame)-.43f*load;
   for(int k=0;k<=cols;k++){
    float b=bias[fold?((int[]){0,1,4,6,8,11,12})[k]:k];
    float end=.15f+b*b*.82f+2.3f*max(0,b)+.22f*cosf(b*6);
    if(fold)end=b*b*(1.17f-.61f*b)-.48f*b+.14f;
    float f=clamp(j-end*ease(t,.51f,1.f),0.f,(float)rows);
    int i=min((int)f,LINKS-1);
    float u=f-i;
    V p=between(ribbon[i],ribbon[i+1],u);
    V normal=unit(between(outer[i],outer[i+1],u));
    V width=between(selvage[i],selvage[i+1],u);
    float x=fold?.21f+.49f*t+.046f*wave*loose+b*(.47f-.14f*loose):b;
    if(fold)x+=loose*clamp(dot(sub(ribbon[i],oldRibbon[i]),unit(width))*10.f,-.25f,.25f);
    // Folds fan out from the pin and soften along the free edge.
    // The hollows retain a little of the dark madder dye in full sun.
    float h=f/(float)LINKS;
    float crest=sinf(7.5f*x+.95f*sinf(5*h+x)+.45f*h*wave);
    float ripple=cosf(4.1f*x-5.4f*h+.68f);
    float depth=(.008f+.009f*(1-h))*crest+.010f*ripple;
    depth+=h*(.008f+.013f*air)*curl*x*x;
    if(fold)depth+=.029f+.013f*(1-b*b)+loose*(.012f+.014f*wave+.024f*air);
    p=along(along(p,width,x),normal,depth);
    p.y=max(p.y,.025f);
    cloth[j][k]=(RobePoint){p,normal,(b+1)*.53f,3.8f*f/LINKS};
   }
  }
  for(int j=0;j<=rows;j++)for(int k=0;k<=cols;k++){
   RobePoint *here=&cloth[j][k];
   V weft=sub(cloth[j][min(cols,k+1)].p,cloth[j][max(0,k-1)].p);
   V warp=sub(cloth[min(rows,j+1)][k].p,cloth[max(0,j-1)][k].p);
   V n=unit(between(unit(cross(warp,weft)),here->n,.28f));
   if(dot(n,sub(eye,here->p))<0)n=mul(n,-1);
   here->n=n;
   if(!j||!k)continue;
   int tape=k==1||k==cols,lining=!fold&&(k==2||k==cols-1);
   int border=j==rows-1||lining;
   int color=tape?0xc18b52:border?0x681830:fold?0x972138:0x781228;
   if(j==rows)color=tape?0xb07946:0x8a1928;
   float light=(.70f+.27f*ease(j,0,6))*(.91f+.16f*cosf(18.f*k/cols-.22f*j));
   if(!fold&&j>rows-5&&j<rows-1&&!tape&&((j+k)%3==0))color=0xbc8053;
   if(!fold)light*=1.f-.18f*ease(k,6,10)*(1-ease(j,11,15));
   RobePoint a=cloth[j-1][k-1],b=cloth[j][k-1],c=*here,d=cloth[j-1][k];
   robePatch(a,b,c,d,dye(color,light),tape?246:border?242:246);
   // A fine line of ochre thread outlines the claret hem. The braid
   // follows the curved bias instead of a straight gold end cap.
   if(j==rows-1&&!tape){
    V l=along(b.p,b.n,.001f),r=along(c.p,c.n,.001f);
    plane(l,r,between(r,d.p,.14f),between(l,a.p,.14f),n,0xd6a55d,255);
   }
  }
 }
}
