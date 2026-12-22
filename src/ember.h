// One additive pass, depth tested against the combatants. No screen copies,
// render textures, particle integration or calls to the simulation RNG.
static float fleck(unsigned h){
 h^=h>>16;h*=0x7feb352du;h^=h>>15;h*=0x846ca68bu;h^=h>>16;
 return (h&65535)/65535.f;
}
static void ev(V p,int c,float a){put(p,zero,c,clamp((int)a,0,255),0,0);}
static void sheen(V a,V b,V c,V d,int tint,float aa,float ab,float ac,float ad){
 ev(a,tint,aa);ev(b,tint,ab);ev(c,tint,ac);
 ev(a,tint,aa);ev(c,tint,ac);ev(d,tint,ad);
}
static void filament(V a,V b,float thick,int color,float base,float end){
 V w=mul(unit(cross(sub(b,a),view)),thick);
 sheen(sub(a,w),sub(b,w),add(b,w),add(a,w),color,base,end,end,base);
}
static void aura(V p,V dx,V dy,int col,float alpha){
 if(alpha<1)return;
 V a=add(p,dx);
 loop(i,16){
  float theta=(i+1)*(TAU/16);
  V b=along(along(p,dx,cosf(theta)),dy,sinf(theta));
  ev(p,col,alpha);ev(a,col,0);ev(b,col,0);a=b;
 }
}
static void glimmer(V p,float r,int tint,float a){
 aura(p,mul(right,r),mul(top,r),tint,a);
}
// Interpolate in time, using endpoint tangents from neighboring samples.
// Saving the curved edge itself keeps the inner strands on the blade.
static V edgeTrack[N+1][6][3];
static void sampleEdge(int i,Pose poseNow){
 for(int k=5;k>0;k--)loop(j,3)edgeTrack[i][k][j]=edgeTrack[i][k-1][j];
 loop(j,3)edgeTrack[i][0][j]=bladePoint(poseNow,(float[]){.28f,.77f,1.f}[j]);
}
static V edgeAt(int i,int j,int k,float t){
 V a=edgeTrack[i][j][k],b=edgeTrack[i][j+1][k];
 V h=j?edgeTrack[i][j-1][k]:sub(mul(a,2),b);
 V g=j+2<trailLength[i]?edgeTrack[i][j+2][k]:sub(mul(b,2),a);
 V tangent=mul(sub(b,h),.5f),exit=mul(sub(g,a),.5f);
 if(len(tangent)>.9f||len(exit)>.9f)return between(a,b,t);
 return along(along(between(a,b,smooth(t)),tangent,t*(1-t)*(1-t)),exit,-t*t*(1-t));
}
// A continuous envelope at every shared knot avoids bright seams
// when the blade decelerates. Thin foil along the last fifth of the
// edge, with the rear of the wake tapering toward the point.
static float strengthAt(int i,int t){
 int prev=max(t-1,0),next=min(t+1,trailLength[i]-1);
 V d=sub(edgeTrack[i][next][2],edgeTrack[i][prev][2]);
 // Edge-on sweeps project the entire ribbon into a single hot stripe.
 // Use the actual swept area in camera space, then decay in time.
 V blade=unit(sub(edgeTrack[i][t][2],edgeTrack[i][t][0]));
 float facing=fabsf(dot(view,cross(unit(d),blade)));
 float fade=1-ease(t,0.f,trailLength[i]-1);
 float thrust=ease(facing,.05f,.66f);
 return ease(len(d)/(next-prev),.041f,.226f)*fade*(.43f+.57f*thrust)*(.64f+.36f*fade);
}
static void wakeEdge(int i,float gain){
 // The late return to guard is a wrist recovery. Let the wake
 // die with the cutting stroke before the tip turns across the face.
 if(state==PLAY&&!i&&hero.atk)gain*=1-ease(swingTime(),.56f,.79f);
 if(trailLength[i]<2||gain<.015f)return;
 int col=state==FINALE?cuts[cut].col:i?0xff6831:combo==2?0xffb239:0x65cfff;
 float u=strengthAt(i,0)*gain;
 for(int j=0;j<trailLength[i]-1;j++){
  float end=strengthAt(i,j+1)*gain;
  float speed=len(sub(edgeTrack[i][j][2],edgeTrack[i][j+1][2]));
  if(speed>.72f||max(u,end)<.024f){u=end;continue;}
  V c=edgeTrack[i][j][2];
  V a=between(c,edgeTrack[i][j][0],.09f+.45f*u);
  V b=between(c,edgeTrack[i][j][1],.08f+.46f*u);
  int segments=speed>.18f?3:2;float start=u;
  loop(l,segments){
   float t=(l+1.f)/segments,w=start+(end-start)*t;
   V z=edgeAt(i,j,2,t);
   V y=between(z,edgeAt(i,j,1,t),.08f+.46f*w);
   V x=between(z,edgeAt(i,j,0,t),.09f+.45f*w);
   sheen(a,b,y,x,col,0,16*u,16*w,0);
   sheen(b,c,z,y,col,16*u,73*u,73*w,16*w);
   filament(c,z,.0036f,0xffefcc,159*u,159*w);
   filament(b,y,.0019f,col,41*u,41*w);
   a=x;b=y;c=z;u=w;
  }
 }
}
// Ballistic filaments lose energy at the first bounce. Compute the floor
// intersection once from each launch speed. No frame-to-frame drift.
static V metalFlight(V p,V velocity,float t,float hit){
 const float g=.0062f;
 float y=p.y+velocity.y*t-g*t*t;
 if(t>hit){
  float u=t-hit;
  y=.045f+(.0124f*hit-velocity.y)*u*.32f-g*u*u;
  t=hit+.62f*u;
 }
 V q=along(p,velocity,t);q.y=max(.045f,y);return q;
}
static void contactBurst(V p,V axis,int t,int col,float power,int seed,float gain){
 if(t<0||t>32||power<=0)return;
 // One small source instead of an additive burst, overlay star and
 // lens streak stacked at the same point. Let the steel stay visible.
 V light=along(p,view,-.014f);
 V line=unit(axis),across=unit(cross(line,view));
 if(dot(across,across)<.5f)across=right;
 V tangent=unit(cross(view,across));
 float a=gain*min(1.1f,power)*(1-ease(t,0,5));
 if(t<5){
  glimmer(light,.165f*power,col,64*a);
  glimmer(light,.041f*power,0xffedce,184*a);
  aura(light,mul(tangent,.105f*power),mul(across,.005f),0xffecbf,147*a);
  V floor=p;floor.y=.054f;
  aura(floor,v(.47,0,0),v(0,0,.47),col,47*a);
 }
 // Uneven showers peel off in the plane of the blade. Scatter small
 // cold flecks near the bind and launch a few fast hot ones beyond it.
 loop(i,calm?4:power>1.14f?16:10){
  int h=seed*167+i*31;
  float u=fleck(h),v0=fleck(h+1),speed=.036f+.123f*fleck(h+3);
  int end=7+19*fleck(h+4);if(t>=end)continue;
  V d=mul(unit(along(dir(TAU*u),line,i%5?1.12f:-1.46f)),speed*min(1.19f,power));
  d.y+=(v0-.45f)*.159f;
  float bounce=(d.y+sqrtf(d.y*d.y+.0248f*max(0.f,p.y-.045f)))/.0124f;
  float time=t+.58f;
  V q=metalFlight(p,d,time,bounce),tail=metalFlight(p,d,max(0.f,time-.81f),bounce);
  if(q.y<=.045f&&time>bounce+1)continue;
  float alpha=gain*(1-ease(t,end*.23f,end));
  filament(tail,q,.005f,col,0,79*alpha);
  filament(tail,q,.0024f,i%3?0xffe4a6:col,8*alpha,212*alpha);
  if(i%3==0)glimmer(q,.02f,col,89*alpha);
 }
}
static void bloomFloor(V p,float t,float radius,int col,float gain){
 if(t<0||t>=1)return;
 float a=(1-ease(t,.12f,1))*ease(t,0,.14f)*gain, r=radius*t;
 if(a<.001f)return;
 p.y=.065f;
 V last=along(p,dir(0),r),stem=last;
 loop(i,96){
  float f=(i+1)*TAU/96;
  V out=along(p,dir(f),r);
  V petal=along(p,dir(f),r*(.79f+.21f*cosf(8*f)));
  sheen(last,out,between(out,p,.2f),between(last,p,.2f),col,106*a,106*a,0,0);
  filament(last,out,.015f,0xfff9df,168*a,168*a);
  filament(stem,petal,.016f,col,211*a,211*a);
  if(i%6==5){
   V q=rise(out,.17f+.52f*(1-t)*fleck(i));
   filament(out,q,.026f,col,167*a,0);glimmer(out,.11f,col,135*a);
  }
  last=out;stem=petal;
 }
}
// A return travels to the caster. Rift leaves broken plasma at each end.
static void forkEdge(V a,V b,int seed,int tint,float k){
 V side=unit(cross(sub(b,a),view));V before=a;
 loop(j,14){
  float t=(j+1)/14.f;
  V q=along(between(a,b,t),side,.45f*(fleck(seed+j)-.5f)*sinf(PI*t));
  filament(before,q,.031f,tint,70*k,70*k);
  filament(before,q,.009f,tint,245*k,213*k);
  if(j%4==1){
   V c=along(q,side,fleck(seed+j*8)-.5f);
   filament(q,c,.007f,tint,212*k,0);
  }
  before=q;
 }
}
// A mirror shard directly in front of the face or grip should catch
// less light. Use distance to the sight line in world units.
static float shardLight(V p,V subject){
 V ray=sub(p,eye);
 V d=sub(subject,eye);
 float gap=dot(d,d)-dot(ray,d)*dot(ray,d)/max(.01f,dot(ray,ray));
 return ease(gap,.037f,.155f);
}
static void sorceryPass(float gain){
 if(storm){
  float t=(33-storm)/33.f;
  bloomFloor(hero.p,t,4.12f,JADE,gain);
  if(t<.57f)loop(i,8){
   V a=rise(hero.p,.53f),b=rise(along(hero.p,dir(i*PI/4),4.12f*t),.08f);
   forkEdge(a,b,i*65+storm/3,JADE,gain*(1-t*1.75f));
  }
 }
 if(mirrorFlash){
  float t=(26-mirrorFlash)/26.f,k=gain*(1-t);
  V a=rise(hero.p,1.05f),b=rise(mob[1].p,1.14f);
  V f=unit(sub(b,a)),side=cross(f,up),o=along(a,f,.57f);
  V q=between(o,b,ease(t,0,.52f));
  // Keep the moving core small until it clears the casting hand.
  V head=rise(figure[0].neck,.117f),grip=figure[0].hand.hand;
  float clear=shardLight(q,grip);
  glimmer(q,.175f+.147f*clear,JADE,(41+132*clear)*k);
  filament(o,q,.012f,JADE,16*k,(79+76*clear)*k);
  loop(i,26){
   float phi=i*TAU/26+.68f*t;
   V out=add(mul(side,cosf(phi)),mul(up,sinf(phi)));
   V c=along(along(o,out,.61f+t*fleck(i)*1.22f),f,t*fleck(i+76));
   V axis=cross(out,f);
   float h=.128f+.161f*fleck(i+139);
   float shine=k*shardLight(along(c,out,h*.5f),head)*shardLight(c,grip);
   if(shine<.01f)continue;
   V w=mul(axis,.025f*(1-t));
   V tip=along(c,out,h),base=along(c,out,-.036f);
   V mid=along(c,out,.038f);
   ev(base,JADE,6*shine);ev(add(mid,w),0x72fce2,63*shine);ev(tip,WHITE,215*shine);
   ev(base,JADE,48*shine);ev(sub(mid,w),0x9adfff,178*shine);ev(tip,WHITE,235*shine);
   if(i%3==1)filament(mid,tip,.005f,0xedfffd,164*shine,226*shine);
  }
 }
 if(riftFlash){
  float t=(22-riftFlash)/22.f;
  loop(i,3){
   V a=rise(riftFrom,.41f+i*.4f),b=rise(hero.p,1.36f-i*.36f);
   forkEdge(between(a,b,t*t),b,i*43+riftFlash/3,VIO,gain*(1-t));
  }
 }
}
// Fine embers in the fire courts and a boot wake on a slide.
static void airPass(float gain){
 if(ch==0||ch==1||ch==6){
  loop(i,45){
   float t=fmodf(frame*(.0038f+.002f*fleck(53+i))+fleck(5+i),1.f);
   V p=along(zero,dir(TAU*fleck(341+i)),1.4f+4.2f*fleck(232+i));
   p.x+=.6f*sinf(6*t+i);p.y=t*3.5f;
   V d=sub(p,eye);float z=dot(d,view);
   if(z<1.45f||fabsf(dot(d,top))>.55f*z||fabsf(dot(d,right))>z)continue;
   float a=143*gain*sinf(PI*t);
   glimmer(p,.022f,0xff8727,a);
   filament(p,rise(p,.031f),.004f,0xffdd83,a,0);
  }
 }
 if(state==PLAY&&dash&&altitude<.13f){
  float slide=(15-dash)/15.f;
  V side=cross(roll,up);
  loop(i,18){
   float t=slide-.45f*fleck(i);if(t<=0)continue;
   V p=along(hero.p,roll,-min(2.24f*smooth(slide),1.6f*t));
   p=along(p,side,(fleck(i+74)-.5f)*(.52f+t));
   p.y=.06f+t*(1-t)*fleck(i+511);
   float a=74*gain*sinf(PI*slide)*(1-t);
   int c=(ch==2||ch==3)?0x9de9ff:0xffc68e;
   aura(p,mul(right,.10f+.23f*t),mul(top,.05f+.19f*t),c,.36f*a);
   filament(p,along(p,roll,-.14f),.007f,c,2*a,0);
  }
 }
}
// A thin reflection on the camera-facing bevel at grazing angles.
// The light dies away when the broad face can carry its own highlight.
static void glancingEdge(Pose p){
 V sight=unit(sub(eye,bladePoint(p,.5f)));
 float k=1-ease(fabsf(dot(sight,p.side)),.035f,.29f);
 if(k<=.01f)return;
 const Temper *d=steels+p.kind;
 V last=zero;float prev=0;
 for(int j=0;j<=10;j++){
  float t=.1f*j;
  V axis=unit(along(p.axis,p.normal,2*d->curve*t/d->length));
  V across=unit(cross(p.side,axis));
  V pt=along(bladePoint(p,t),across,copysignf(halfEdge(p.kind,t),dot(sight,across)));
  pt=along(pt,sight,.002f);
  float glow=k*(42+96*sinf(PI*t));
  if(j)filament(last,pt,.0028f,0xc3deff,prev,glow);
  last=pt;prev=glow;
 }
}
static void cinderPass(void){
 if(state!=PLAY&&state!=FINALE&&state!=LESSON)return;
 float gain=calm?.24f:assist?.62f:1;
 glBlendFunc(GL_SRC_ALPHA,GL_ONE);
 if(state!=LESSON)airPass(gain);
 if(state==PLAY&&figure[0].active)glancingEdge(figure[0].hand);
 loop(i,count+1)if(figure[i].active&&state!=LESSON)wakeEdge(i,gain);
 if(state==FINALE){
  int since=frame-sprayFrame;
  if(cut!=7&&since>=0&&since<=age&&since<29)
    contactBurst(hotSteel,steelTangent,since,0xff982c,1.04f,cut*41+age-since,gain);
  int t=age-cuts[cut].hit;
  if(t>=0&&t<33){
   int col=cuts[cut].col;
   contactBurst(contactOrigin,dir(cuts[cut].orbit),t,col,1.41f,cut+20,gain);
   if(cut==2||cut==3||cut==4||cut==6)bloomFloor(contactOrigin,t/32.f,2.83f,col,gain);
   if((cut==1||cut==5)&&t>=3&&t<13)loop(k,2){
    V a=cuePosition(0,cuts[cut].hit-7),b=cuePosition(0,cuts[cut].hit+10);
    forkEdge(rise(a,.42f+.27f*k),rise(b,1.37f-.27f*k),k*777+t/3,col,.40f*gain*(1-t/13.f));
   }
  }
 }else{
  if(state==PLAY){
   loop(i,min(burstCount,6)){Emission e=burstLog[i];contactBurst(e.p,e.axis,frame-e.tick,e.tint,e.force,e.tick%91,gain);}
   if(lockedSteel.ready&&lockedSteel.id)contactBurst(hotSteel,steelTangent,frame-sprayFrame,0xff8c22,1.22f,77,gain);
   sorceryPass(gain);
  }
  if(landTime)bloomFloor(landing.p,(13-landTime)/13.f,.88f,0xbcaa93,.53f*gain);
 }
 flush(2,0);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
}
