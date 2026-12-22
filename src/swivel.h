// Track the previous solved arm rather than the individual collision
// iterations. A straight wrist-to-shoulder line alone leaves the elbow
// free to swivel through a half-turn as the target crosses the chest.
typedef struct {
 int stamp,tick,scene,chapter,active;
 V elbow[2],pos,neck;
 float yaw;
} ShoulderTrace;
static ShoulderTrace shoulderTrace[N+1];
static int continuousMotion(int id,V pos){
 const ShoulderTrace *m=shoulderTrace+id;
 int elapsed=frame-m->stamp;
 return state==PLAY&&m->active&&m->scene==state&&ch==m->chapter&&age>=1&&
    elapsed>=1&&elapsed<=2&&age-m->tick==elapsed&&dot(sub(pos,m->pos),sub(pos,m->pos))<.16f;
}
// Limit only abrupt changes of facing. The input direction and hit
// clocks are independent of the rotation through the jacket.
// Rift preserves the impulse of the turn. Never reuse old world-space
// elbows across the jump. Rotate the grip as a unit with the jacket.
static V yawStep(V a,float c,float s){
 return v(c*a.x-s*a.z,a.y,s*a.x+c*a.z);
}
static void riftTurn(Pose *p,V pos,float *alpha,float twist,V *fw,V *rt){
 const ShoulderTrace *m=shoulderTrace;
 int dt=frame-m->stamp;
 if(riftFlash<13||!m->active||m->scene!=PLAY||ch!=m->chapter||dt<1||dt>2||
    age<1||age-m->tick!=dt||hero.atk||guard||dash||leap||hero.hurt||ground[0].time)return;
 float angle=wrap(*alpha+twist-m->yaw);
 float cap=(riftFlash==22?.238f:.335f)*dt;
 if(fabsf(angle)<=cap)return;
 float turn=copysignf(cap,angle)-angle;
 float c=cosf(turn),s=sinf(turn);
 p->hand=add(pos,yawStep(sub(p->hand,pos),c,s));
 p->axis=yawStep(p->axis,c,s);
 p->normal=yawStep(p->normal,c,s);
 p->side=yawStep(p->side,c,s);
 *alpha+=turn;
 *fw=dir(*alpha);*rt=dir(*alpha+PI/2);
}
static void carryChest(int id,V pos,float *alpha,float twist,V *f,V *r,V *neck){
 if(!continuousMotion(id,pos))return;
 const ShoulderTrace *m=shoulderTrace+id;
 float dt=frame-m->stamp;
 float delta=wrap(*alpha+twist-m->yaw);
 float limit=dt*(age<4?.198f:mob[id].atk?.409f:.335f);
 if(fabsf(delta)>limit){
  *alpha+=clamp(delta,-limit,limit)-delta;
  *f=dir(*alpha+twist);*r=dir(*alpha+twist+PI/2);
 }
 V prev=add(m->neck,sub(pos,m->pos));
 V step=sub(*neck,prev);
 if(dot(step,step)>.0064f*dt*dt)*neck=along(prev,unit(step),.080f*dt);
}
static V carryElbow(int id,int j,V joint,V wrist,V other,V socket,Pose p){
 const ShoulderTrace *m=shoulderTrace+id;
 Figure *g=figure+id;
 if(!continuousMotion(id,g->pos))return joint;
 float dt=frame-m->stamp;
 V prev=add(m->elbow[j],sub(g->pos,m->pos));
 V delta=sub(joint,prev);
 if(dot(delta,delta)<.0064f*dt*dt)return joint;
 // Closest point of the current two-bone solution circle to the last
 // elbow. Stay on that circle, so neither the wrist nor the hilt moves.
 V start=armRoot(socket,wrist,g->chestDir),axis=unit(sub(wrist,start));
 V centre=along(start,axis,dot(sub(joint,start),axis));
 V target=sub(joint,centre),old=sub(prev,centre);
 old=along(old,axis,-dot(old,axis));
 float rad=len(target);
 if(rad<.055f||dot(old,old)<.0009f)return joint;
 old=unit(old);
 V around=cross(axis,old);
 float x=dot(old,target),y=dot(around,target);
 float arc=atan2f(y,x);
 float cap=dt*min(.72f,.083f/rad);
 if(fabsf(arc)<=cap)return joint;
 V lateral=mul(g->crossDir,j?1:-1);
 if(x<-.89f*rad){
  // When both ways are nearly the same length, pass outside the ribs.
  V prefer=rise(along(lateral,g->chestDir,.22f),-.73f);
  arc=copysignf(fabsf(arc),dot(around,prefer));
 }
 float travel=copysignf(cap,arc);
 V pose=add(centre,add(mul(old,rad*cosf(travel)),mul(around,rad*sinf(travel))));
 return bracerClearance(start,pose,wrist,g->neck,lateral,g->chestDir,other,p);
}
static void keepShoulders(int id){
 Figure *g=figure+id;
 shoulderTrace[id]=(ShoulderTrace){frame,age,state,ch,1,
    {hull[id][26].center,hull[id][27].center},g->pos,g->neck,g->alpha+g->twist};
}
