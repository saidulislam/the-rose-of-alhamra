// The wall and current lock to the cast's heading. Only the tower ring
// centers on its caster. Render and damage use the same three boundaries.
enum { WALL=3, CURRENT, EYE };
static V acrossField;
static float fieldWidth(void){return magicType==WALL?1.13f:magicType==CURRENT?1.27f:2.48f;}
static int inField(V p){
 float d=fabsf(dot(sub(p,rune),acrossField));
 return magicType==WALL?d<fieldWidth():magicType==CURRENT?d>fieldWidth():len(sub(p,rune))>fieldWidth();
}
static int undertow(void){return ch==2&&secondPhase&&spellStep==1&&magicType==2;}
static void fieldStart(void){
 if(magicType==EYE)rune=mob[1].p;
 else if(magicType==WALL||magicType==CURRENT){
  acrossField=unit(cross(sub(hero.p,mob[1].p),up));
  if(len(acrossField)<.9f)acrossField=dir(camYaw+PI/2);
  if(dot(hero.p,acrossField)>0)acrossField=mul(acrossField,-1);
 }
}
static void drift(void){
 if(altitude>.25f||dash||!curse)return;
 if(undertow()&&curse<=48)
  hero.p=along(hero.p,unit(sub(mob[1].p,hero.p)),.034f);
 if(magicType==CURRENT&&curse<=53)
  hero.p=along(hero.p,acrossField,.043f);
}
// Automated play uses the normal eight movement directions. It still has
// to leave the wall, swim against the current and close to the tower.
int aimTo(V);
static int reactToField(void){
 if(magicType==EYE){
  V d=sub(rune,hero.p);
  return len(d)>2.05f?aimTo(d)|((len(d)>4&&!cool)?B:0):0;
 }
 float side=dot(sub(hero.p,rune),acrossField);
 if(magicType==CURRENT)return fabsf(side)>.16f?aimTo(mul(acrossField,-side)):0;
 return fabsf(side)<fieldWidth()+.32f?aimTo(acrossField)|(!cool&&side<.2f?B:0):0;
}
static void fieldArt(float t){
 float w=fieldWidth();
 V base=rise(rune,.075f);
 if(magicType==EYE){
  disc(base,w,JADE,49);
  ring(base,w,.085f,0,TAU,JADE,255,52);
  ring(base,w+.09f,10.f,0,TAU,VIO,blast?135:44,52);
  loop(i,3)ring(base,w+.13f+(1-t)*(4+i*1.1f),blast?.25f:.082f,0,TAU,VIO,210,52);
  return;
 }
 int wall=magicType==WALL;
 V axis=cross(acrossField,up);
 V left=along(base,acrossField,-w),rightEdge=along(base,acrossField,w);
 V a=along(left,axis,-13),b=along(left,axis,13),c=along(rightEdge,axis,13),d=along(rightEdge,axis,-13);
 plane(a,b,c,d,zero,wall?VIO:JADE,54+47*t);
 loop(i,2){
  V l=i?a:d,r=i?b:c,out=mul(acrossField,i?-1:1);
  plane(l,r,along(r,out,.079),along(l,out,.079),zero,wall?VIO:JADE,242);
  if(!wall)plane(l,r,along(r,out,12),along(l,out,12),zero,VIO,blast?140:46);
 }
 if(wall){
  loop(i,24){
   V p=along(base,axis,(i-12)*.54f),q=along(p,axis,.112f);
   float height=blast?3.f:.15f+.86f*t*t;
   plane(p,q,rise(q,height),rise(p,height),zero,VIO,blast?158:92);
  }
 }else{
  loop(i,6){
   V x=along(a,acrossField,2*w*fmodf(t*2+i/6.f,1)),y=along(x,axis,26);
   plane(x,y,along(y,acrossField,.05f),along(x,acrossField,.05f),zero,WHITE,170);
  }
 }
}
