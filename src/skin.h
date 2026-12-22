// Two adjacent bones expressed in the bind frame of a straight limb.
// local coordinates in metres, y=0 at the joint. Weight and rest offsets
// stay attached to the vertex at all elbow and knee angles.
typedef struct {V x,y,z;} BoneAxes;
typedef struct {BoneAxes a,b;V pivot;float bend;} LimbRig;
typedef struct {V p,n;float weight;} BindPoint;
static inline V boneVector(BoneAxes b,V local){
 return add(add(mul(b.x,local.x),mul(b.y,local.y)),mul(b.z,local.z));
}
static inline V poseSkin(LimbRig rig,BindPoint vtx,V *normal){
 float w=vtx.weight;
 // Transport the cross-section independently of the long axis.
 // Linear blending of the entire vertex collapses the outside ridge
 // during deep bends. Roll the radial vector around the moving hinge,
 // while the centreline still follows the two weighted bones.
 if(w<=0 || w>=1){
  BoneAxes b=w<=0?rig.a:rig.b;
  *normal=unit(boneVector(b,vtx.n));
  return add(rig.pivot,boneVector(b,vtx.p));
 }
 V axis=between(rig.a.y,rig.b.y,w);
 V tangent=unit(axis);
 V x=between(rig.a.x,rig.b.x,w);
 x=unit(along(x,tangent,-dot(x,tangent)));
 V z=cross(tangent,x);
 if(dot(z,between(rig.a.z,rig.b.z,w))<0)z=mul(z,-1);
 BoneAxes oriented={x,tangent,z};
 V radius=along(mul(x,vtx.p.x),z,vtx.p.z);
 V inside=sub(rig.b.y,rig.a.y);
 float bend=4*w*(1-w)*rig.bend;
 float tuck=clamp(dot(radius,inside)*9.f,0.f,1.f);
 // The crook compresses, the outside passes over the joint.
 V center=along(rig.pivot,axis,vtx.p.y);
 *normal=unit(boneVector(oriented,vtx.n));
 return along(center,radius,1.f+bend*(.035f-.21f*tuck));
}
