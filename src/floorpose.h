// Pose all clothing in the fighter's local body frame. Rotate the completed
// skin and equipment together, including packed face and deferred boot passes.
typedef struct { V origin,dir;float c,s,height,weight; } FallFrame;
static FallFrame folds[N+1];
static float fallWeight(int i){
 if(state==FINALE)return i==fallen?ease(age-cuts[cut].hit,cut==7?3:13,cut==7?25:50):0;
 return lie(i);
}
static V rolled(V v0,FallFrame f){
 float x=dot(v0,f.dir),h=v0.y;
 V dst=along(v0,f.dir,(f.c-1)*x+f.s*h);
 dst.y=f.c*h-f.s*x;return dst;
}
static void floorMesh(int i,int start){
 FallFrame f=folds[i];if(f.weight<=0)return;
 V pivot=rise(f.origin,.90f),target=rise(f.origin,f.height);
 // Precompute the affine transform for this vertex batch.
 V rx=rolled(v(1,0,0),f),ry=rolled(up,f),rz=rolled(v(0,0,1),f);
 V offset=sub(target,rolled(pivot,f));
 for(int n=start;n<num;n++){
  Vertex *q=data+n;
  V dst=along(along(along(offset,rx,q->p.x),ry,q->p.y),rz,q->p.z);
  if(dst.y<.018f)dst.y=.018f;
  q->p=dst;q->n=along(along(mul(rx,q->n.x),ry,q->n.y),rz,q->n.z);
 }
}
static void makeFold(int i,V pos,V fw){
 float w=fallWeight(i);
 int rising=state==PLAY&&ground[i].rising;
 // On the way down, the pelvis drops before the shoulder blades touch.
 // On recovery the torso curls up before the legs extend.
 float theta=1.57079633f*(w-(rising?.107f:.045f)*sinf(PI*w));
 float c=cosf(theta),s=sinf(theta);
 // Cushion through the knees and let the heel roll out on impact.
 float h=.90f*c+.158f*s-(rising?.31f:.228f)*sinf(w*PI);
 h=max(.155f,h);
 float time=state==FINALE?age-cuts[cut].hit-(cut==7?25:50):ground[i].time-32;
 // A first soft contact takes weight through the hip. The shoulder
 // follows a few ticks later. Both offsets settle to zero on the floor.
 if(!rising){
  float heavy=i==1&&(ch==0||ch==4||ch==6);
  h+=(.014f+.005f*heavy)*pulse(time,-2,1,7);
  h+=.006f*pulse(time,4,7,13);
  theta-=.038f*pulse(time,-5,0,6);
  c=cosf(theta);s=sinf(theta);
 }
 folds[i]=(FallFrame){pos,mul(fw,-1),c,s,h,w};
}
