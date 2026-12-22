// Local highlights from the current blade bind, solved after both wrists.
// Only actors receive the close key. Background architecture keeps its bake.
static V strikePoint;
static float keyStrength;
// Follow the same threat as the guard prompt. Let the reflection build
// through the tell, then fall away as the blade passes the player.
static float strikeLoad(int id){
 if(!id)return 0;
 Actor *a=mob+id;
 if(!a->wind)return ease(a->atk,10,17);
 return ease(steelWind(a)-a->wind,0,9)*(.62f+.38f*(1-ease(a->wind,4,19)));
}
static int litOpponent;
static float strikeWarmth;
// Tint just the submitted sleeve, glove and weapon vertices. Both
// material passes keep their original texture, glints and depth tests.
static void lightGrip(int first,int steel){
 if(strikeWarmth<=0)return;
 V grip=figure[litOpponent].hand.hand;
 V sight=unit(sub(eye,grip));
 for(int i=first;i<num;i++){
  Vertex *q=data+i;
  float edge=1.f-min(1.f,fabsf(dot(q->n,sight)));
  float weight=.29f+.71f*edge*edge;
  if(!steel){
   V d=sub(q->p,grip);
   weight*=max(.12f,1.f-2.65f*dot(d,d));
  }else weight=.36f+.64f*weight;
  float k=strikeWarmth*weight;
  q->c[0]=min(255.f,q->c[0]+176.f*k);
  q->c[1]=min(255.f,q->c[1]+k*(91.f-.32f*q->c[1]));
  q->c[2]+=k*(24.f-.57f*q->c[2]);
 }
}
static void actorKey(int on){
 V tint=zero;
 keyStrength=0;strikePoint=zero;
 if(on){
  litOpponent=state==PLAY?threatId():0;
  strikeWarmth=strikeLoad(litOpponent)*(calm?.52f:1.f);
  const V grades[]={v(1,.52,.22),v(.7,.54,1),v(.42,.83,1),v(.43,1,.91),v(.95,.68,.35),v(.69,.63,1),v(1,.54,.25)};
  tint=state==STUDY?v(.30,.165,.079):mul(grades[ch],state==FINALE?.31f:state==PLAY?.193f:state==FREE?.155f:.089f);
  if(state==TRUCE){
   float reply=glassAnswer(zero);
   tint=add(v(.175f,.151f,.224f),mul(v(.08f,.42f,.55f),reply));
   strikePoint=v(0,1.57f,0);
   keyStrength=.63f*reply;
  }else if(state==FINALE){
   int contact=age>=63&&cut==6?63:age>=41&&(cut==3||cut==6)?41:firstBind();
   int t=age-contact,h=age-cuts[cut].hit;
   if(cut<7&&t>=0&&t<11){
    strikePoint=frame-sprayFrame==t?hotSteel:meetAt(contact);
    keyStrength=1-ease(t,0,11);
   }else if(h>=0&&h<10){
    strikePoint=finishContact();keyStrength=.82*(1-ease(h,0,10));
   }
  }else if(state==PLAY&&lockedSteel.ready&&lockedSteel.id){
   int t=frame-lockedSteel.begin;
   if(t>=0&&t<9){strikePoint=frame-sprayFrame==t?hotSteel:lockedSteel.meet;keyStrength=.94f*(1-ease(t,0,9));}
  }
  if(state==PLAY&&burstCount&&keyStrength<.01f){
   Emission e=burstLog[(burstCount-1)%6];int t=frame-e.tick;
   if(t>=0&&t<8){strikePoint=e.p;keyStrength=.61f*e.force*(1-ease(t,0,8));}
  }
  // A narrow kick on the metal, falling off before the recovery.
  keyStrength*=calm||assist?.24f:.72f;
 }
 loop(i,2){
  bindMode(i-1);
  
  if(i&&on){
   // Reuse the two leading actors' poses for the local penumbrae.
   // Inactive slots sit out of range below the floor.
   V head[2],hand[2],chest[2];
   loop(j,2){
    int id=j&&state==FINALE?fallen:j;
    Figure *g=figure+id;
    head[j]=hand[j]=chest[j]=v(0,-32,0);
    if(g->active){
     head[j]=along(rise(g->neck,.127f),g->chestDir,.026f);
     hand[j]=g->hand.hand;
     chest[j]=between(g->hip,g->neck,.69f);
    }
   }
   glUniform3fv(fieldPass?fieldHead:headLoc,2,&head[0].x);
   glUniform3fv(fieldPass?fieldGrip:handLoc,2,&hand[0].x);
   glUniform3fv(fieldPass?fieldChest:chestLoc,2,&chest[0].x);
  }
  glUniform4f(i&&fieldPass?fieldFlash:flashLoc[i],strikePoint.x,strikePoint.y,strikePoint.z,keyStrength);
  glUniform3f(i&&fieldPass?fieldRim:rimLoc[i],tint.x,tint.y,tint.z);
 }
}
// Oriented, feathered contact shadows. Project joints along the sunlight.
// A lifted heel leaves a wider, fainter shadow than the supporting foot.
static V projectFloor(V q){return v(q.x-q.y*.56f,.035f,q.z+q.y*.42f);}
static void penumbra(V p,V a,V b,int alpha,int n){
 if(alpha<2)return;
 V last=add(p,a);
 loop(j,n){
  float t=TAU*(j+1)/n;
  V q=along(along(p,a,cosf(t)),b,sinf(t));
  put(p,zero,0x040714,alpha,0,0);
  put(last,zero,0x060916,0,0,0);
  put(q,zero,0x060916,0,0,0);last=q;
 }
}
static void shadeBone(V a,V b,float width,int opacity){
 V x=projectFloor(a),y=projectFloor(b),axis=sub(y,x);
 if(dot(axis,axis)<.0004f)return;
 V d=mul(unit(cross(axis,up)),width);
 V k=along(x,unit(axis),-width*.33f),l=along(y,unit(axis),width*.33f);
 for(int h=-1;h<=1;h+=2){
  V u=along(k,d,h),w=along(l,d,h);
  put(k,zero,0x080914,opacity,0,0);put(l,zero,0x080914,opacity,0,0);put(u,zero,0x080914,0,0,0);
  put(u,zero,0x080914,0,0,0);put(l,zero,0x080914,opacity,0,0);put(w,zero,0x080914,0,0,0);
 }
}
static void groundedShade(int id){
 Figure*g=figure+id;
 if(!g->active)return;
 int fine=state==FINALE||state==PLAY;
 V floor=g->pos;floor.y=.038;
 if(folds[id].weight>.36f){
  V d=folds[id].dir;
  penumbra(floor,mul(d,1.24f),mul(g->rt,.51f),212,20);
  penumbra(along(floor,d,.47f),mul(g->rt,.58f),mul(d,.61f),180,16);
  return;
 }
 penumbra(floor,v(.75,0,0),v(0,0,.67),141-58*min(1.f,g->pos.y),16);
 loop(j,2){
  V foot=bootPos[id][j],toe=bootDir[id][j];toe.y=0;toe=unit(toe);
  float lift=ease(foot.y,.095f,.37f);
  V shadow=along(foot,toe,.064f);shadow.y=.039;
  penumbra(shadow,mul(toe,.304+.11*lift),mul(cross(up,toe),.152+.07*lift),218*(1-lift),12);
  // A boot has two points of support. Preserve a sharp contact under
  // the heel and ball as the broader ambient shadow softens on lift.
  float contact=1-ease(foot.y,.088f,.17f);
  if(contact>.02f){
   V side=cross(up,toe);
   penumbra(along(shadow,toe,-.09f),mul(toe,.091f),mul(side,.083f),151*contact,8);
   penumbra(along(shadow,toe,.068f),mul(toe,.127f),mul(side,.088f),138*contact,8);
  }
  if(fine){
   shadeBone(foot,knees[id][j],.125,91);
   shadeBone(knees[id][j],g->hip,.195,89);
  }
 }
 shadeBone(g->hip,g->neck,.36,129);
 penumbra(projectFloor(rise(g->neck,.135)),v(.22,0,0),v(0,0,.21),124,12);
 if(fine){
  shadeBone(g->neck,g->hand.hand,.154,96);
  shadeBone(g->hand.hand,bladePoint(g->hand,1),.042,102);
 }
}
static void frameShade(void){
 if(state!=FINALE)return;
 // Feather toward the outer corners without another render target.
 int n=32;
 V center=v(480,270,0);
 loop(j,n){
  float a=TAU*j/n,b=TAU*(j+1)/n;
  V da=v(cosf(a)*760,sinf(a)*411,0),db=v(cosf(b)*760,sinf(b)*411,0);
  V l=along(center,da,.32),r=along(center,db,.32),p=add(center,da),q=add(center,db);
  int col=0x050619;
  put(l,zero,col,0,0,0);put(r,zero,col,0,0,0);put(p,zero,col,98,0,0);
  put(r,zero,col,0,0,0);put(q,zero,col,98,0,0);put(p,zero,col,98,0,0);
 }
 flush(5,0);
}
