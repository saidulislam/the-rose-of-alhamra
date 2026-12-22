#pragma once
// Linear blend skinning in bind space (metres from pelvis, +z forward).
// Each joint stores posed frame * inverse bind. All vertices in a course
// share spine weights, so blend the affine transforms once per course.
typedef struct {V origin,x,y,z;} ClothBone;
typedef struct {ClothBone root,lumbar,ribs,yoke; float height;} ClothSpine;
static ClothBone clothJoint(V p,V r,V y,float h){
 V f=unit(cross(y,r));
 return (ClothBone){along(p,y,-h),cross(f,y),y,f};
}
static ClothBone clothBlend(ClothBone a,ClothBone b,float w,float h){
 // Interpolate the centreline at the height being fitted. Restore
 // an orthogonal section after a twist so depth and girth are stable.
 V y=between(a.y,b.y,w),z=unit(cross(y,between(a.x,b.x,w)));
 V axis=unit(y),x=cross(z,axis);
 V origin=along(between(a.origin,b.origin,w),sub(y,axis),h);
 return (ClothBone){origin,x,axis,z};
}
static ClothSpine clothRig(V hip,V neck,V pelvis,V shoulder,float h){
 V axis=unit(sub(neck,hip)),back=cross(up,shoulder);
 V lean=sub(axis,up);
 // Lumbar hollow and thoracic curve deepen when the trunk folds.
 float bend=dot(lean,back);
 V waist=along(between(hip,neck,.32f),back,.008f-.025f*bend);
 V chest=along(between(hip,neck,.73f),back,-.012f-.009f*bend);
 return (ClothSpine){
  clothJoint(hip,pelvis,up,0),
  clothJoint(waist,unit(between(pelvis,shoulder,.29f)),unit(sub(chest,hip)),.32f*h),
  clothJoint(chest,unit(between(pelvis,shoulder,.88f)),unit(sub(neck,waist)),.73f*h),
  clothJoint(neck,shoulder,up,h),h};
}
static ClothBone clothCourse(ClothSpine *rig,float h){
 float u=h/rig->height;
 if(u<=0)return rig->root;
 if(u<.32f)return clothBlend(rig->root,rig->lumbar,ease(u,0,.32f),h);
 if(u<.73f)return clothBlend(rig->lumbar,rig->ribs,ease(u,.32f,.73f),h);
 return clothBlend(rig->ribs,rig->yoke,ease(u,.73f,1.f),h);
}
static inline V clothSkin(ClothBone b,V rest){
 return along(along(along(b.origin,b.x,rest.x),b.y,rest.y),b.z,rest.z);
}
// A damped trailing displacement follows starts, stops and turns. Sample
// once per game tick even when a presentation is rendered several times.
static V coatLag(int id,V hip,V r){
 typedef struct {V hip,r,lag,velocity;int tick,scene;} Trail;
 static Trail cache[N+1];
 Trail *t=cache+id;
 int elapsed=frame-t->tick;
 V carry=sub(hip,t->hip);
 if(t->scene!=state||elapsed<0||elapsed>3||age<2||dot(carry,carry)>.24f){
  *t=(Trail){hip,r,zero,zero,frame,state};
 }else if(elapsed){
  V pull=along(carry,sub(r,t->r),-.26f);
  pull.y*=.18f;
  loop(i,elapsed){
   t->velocity=along(along(mul(t->velocity,.74f),pull,-.21f/elapsed),t->lag,-.087f);
   t->lag=capped(add(t->lag,t->velocity),.122f);
  }
  t->hip=hip;t->r=r;t->tick=frame;
 }
 return t->lag;
}

// Sparse, world-space cloth guides. Every guide hangs from a seam and
// shares tension with its neighbours. Store the displacement relative to
// the pattern so a detail change cannot move a fold to another panel.
enum { DRAPE_SPANS=16 };
typedef struct {
 V rest[DRAPE_SPANS+1],delta[DRAPE_SPANS+1],speed[DRAPE_SPANS+1];
 int tick,scene,valid;
} DrapeBand;
static void drapeBand(DrapeBand *b,V seam[],V rest[],V air,float stiffness,float freedom,int closed){
 int steps=frame-b->tick,n=DRAPE_SPANS+!closed;
 if(state==PAUSE&&b->valid)return;
 int reset=!b->valid||b->scene!=state||steps<0||steps>7||age<2||
           len(sub(rest[0],b->rest[0]))>.58f;
 if(!reset&&!steps)return;
 if(reset){
  memset(b,0,sizeof *b);
 }else{
  // Relative velocity retains the previous world momentum when a seam
  // accelerates. Air resistance damps translation and angular motion.
  V move[DRAPE_SPANS+1],predicted[DRAPE_SPANS+1];
  loop(i,n)move[i]=mul(sub(rest[i],b->rest[i]),1.f/steps);
  loop(t,steps){
   loop(i,n){
    int l=i?i-1:closed?n-1:0,r=i<n-1?i+1:closed?0:i;
    V lap=sub(between(b->delta[l],b->delta[r],.5f),b->delta[i]);
    V accel=along(along(rise(air,-.002725f),b->delta[i],-stiffness),lap,.23f);
    V vel=add(mul(b->speed[i],.84f),accel);
    V offset=add(b->delta[i],sub(vel,move[i]));
    // Conserve the hanging length under load. A small amount of slack
    // is available in the folds before the yarn becomes taut.
    V axis=sub(rest[i],seam[i]);
    offset=sub(capped(add(axis,offset),len(axis)+.004f),axis);
    predicted[i]=capped(offset,freedom);
   }
   // Share excess weft tension without suppressing slack folds.
   // Compute both endpoints from one snapshot, leaving open hems free.
   V pull[DRAPE_SPANS+1]={0};
   loop(i,DRAPE_SPANS){
    int j=(i+1)%n;
    V gap=sub(rest[j],rest[i]),edge=add(gap,sub(predicted[j],predicted[i]));
    float limit=1.06f*len(gap)+.002f,d=len(edge);
    if(d>limit){
     V change=mul(edge,.33f*(d-limit)/d);
     pull[i]=add(pull[i],change);
     pull[j]=sub(pull[j],change);
    }
   }
   loop(i,n){
    V axis=sub(rest[i],seam[i]);
    V adjusted=add(predicted[i],pull[i]);
    predicted[i]=capped(sub(capped(add(axis,adjusted),len(axis)+.004f),axis),freedom);
    b->speed[i]=capped(add(move[i],sub(predicted[i],b->delta[i])),.102f);
    b->delta[i]=predicted[i];
   }
  }
 }
 loop(i,n)b->rest[i]=rest[i];
 if(closed)b->delta[DRAPE_SPANS]=b->delta[0];
 b->tick=frame;b->scene=state;b->valid=1;
}
static V drapeSample(const DrapeBand *b,float u){
 float t=clamp(u,0.f,1.f)*DRAPE_SPANS;
 int i=min((int)t,DRAPE_SPANS-1);
 return between(b->delta[i],b->delta[i+1],t-i);
}
