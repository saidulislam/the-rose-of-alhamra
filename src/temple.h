// The existing skull cap precedes these locks in the face batch.
// Lift each side of the hairline and taper the centre into a soft point.
static void parting(Cranial q){
 if(num!=(state==STUDY?62:28)*11*6)return;
 for(int i=0;i<num;i++){
  // Sample only the parted hair. The source portrait also includes a
  // gold chain and veil trim which otherwise repeat on the skull.
  Vertex *vert=data+i;
  float ux=vert->u*650.f-491.f;
  vert->t=(12.f+vert->t*137.f)/325.f;
  vert->u=(491.f+ux*.75f)/650.f;
  V d=sub(vert->p,q.p);
  float x=dot(d,q.right),y=dot(d,q.vertical),z=dot(d,q.front);
  if(y>.078f||z<.054f)continue;
  float fall=(1-ease(y,.058f,.078f))*ease(z,.054f,.075f);
  float u=fabsf(x-.003f);
  float pull=-.003f+.009f*ease(u,.0f,.027f)-.006f*ease(u,.031f,.055f);
  data[i].p=along(data[i].p,q.vertical,fall*pull);
 }
}
// Combed temple locks in skull space. A wide root beneath the fillet
// feeds a few wavy tufts, with a finer edge along the cheek.
static void templeLocks(Cranial q,int girl,int quality){
 int portrait=quality==2||(state==TRUCE&&age>=240);
 int layers=portrait?13:4,rows=portrait?16:7;
 for(int side=-1;side<=1;side+=2)loop(k,layers){
  int fly=k>=8;
  float seed=sinf(4.17f*k+side*.41f);
  float offset=k<4?k*.24f:k<8?.055f+(k-4)*.18f:-.015f+(k-8)*.073f;
  float length=(girl?.135f:.138f)+.022f*seed;
  Vertex prev[4];
  for(int j=0;j<=rows;j++){
   float t=j/(float)rows,free=ease(t,.56f,1.f);
   float bend=.064f*sinf(6.74f*t+side*.57f+offset+.26f*seed);
   float a=(girl?.46f:.869f)+offset+(girl?.64f:.318f)*ease(t,.0f,.59f)+bend;
   a+=free*(.086f*seed+.029f*sinf(.065f*frame-2*t+side));
   float height=(girl?.079f:.064f)-length*t;
   float rad=(girl?.095f:.099f)-.009f*ease(a,.89f,1.35f);
   rad+=.006f*ease(offset,.05f,.5f)+.004f*seed+.004f*sinf(t*9+offset+.75f);
   rad-=.016f*(1-ease(t,0,.23f));
   if(fly)rad+=.002f;
   if(!girl)rad+=.006f*ease(t,.21f,.53f)*(1-ease(t,.67f,1.f));
   else rad-=.006f*(1-ease(t,.15f,.36f));
   if(girl&&k==2)rad+=.004f*ease(t,.14f,.24f);
   a*=side;
   V ray=add(mul(q.front,cosf(a)),mul(q.right,sinf(a)));
   V tangent=cross(ray,q.vertical);
   V center=along(along(q.p,q.vertical,height),ray,rad);
   float width=(k<4?.015f:k<8?.0085f:.00125f)*(1-.99f*ease(t,.34f,1.f));
   Vertex next[4];
   loop(l,4){
    float u=l/1.5f-1;
    float swept=(1-ease(t,.29f,.63f))*(girl?.83f:.64f);
    V p=along(along(center,tangent,width*u),ray,width*.34f*(1-u*u));
    p=along(p,q.vertical,-u*width*side*swept);
    V n=unit(along(along(ray,tangent,u*.53f),q.vertical,.16f*sin(12*t+offset)));
    int c=clamp(178+32*seed-33*u*u+(fly?28:0),80,250);
    next[l]=(Vertex){p,n,{c,c,c,235},((girl?475:147)+13*seed+7*u+2*t)/650.f,(6+21*t)/325.f};
    if(l&&j){
     data[num++]=prev[l-1];data[num++]=prev[l];data[num++]=next[l];
     data[num++]=next[l];data[num++]=next[l-1];data[num++]=prev[l-1];
    }
   }
   memcpy(prev,next,sizeof prev);
  }
 }
 if(!girl||!portrait)return;
 // Graduated side part below the brow chain. Follow the front of
 // the skull, then sweep down in front of the earring.
 for(int side=-1;side<=1;side+=2)loop(k,8){
  Vertex prev[3];
  float seed=cosf(3.78f*k+.72f*side);
  for(int j=0;j<=16;j++){
   float t=j/16.f;
   float a=side*(.026f+.908f*t+.02f*seed);
   float h=.053f+.0073f*sinf(t*5.87f)-.022f*t*t*t+.0014f*seed;
   float rad=.0934f+.004f*sinf(2*t)-.0025f*ease(t,.4f,1.f);
   h+=.00115f*k+.0009f*side;
   if(k==7)h+=.008f*ease(t,.28f,.8f);
   if(k==0)h-=.0042f*sinf(3.14f*t);
   V ray=add(mul(q.front,cosf(a)),mul(q.right,sinf(a)));
   V center=along(along(q.p,q.vertical,h),ray,rad+.001f*seed);
   float w=(k==7?.017f*ease(t,.34f,.76f):k==0||k==2?.0008f:.0034f)*(.22f+.78f*sinf(t*PI));
   Vertex next[3];
   loop(l,3){
    float u=l-1;
    V p=along(along(center,q.vertical,w*u),ray,w*.43f*(1-u*u));
    V n=unit(along(ray,q.vertical,.22f*u));
    int c=171+29*seed-27*u*u;
    next[l]=(Vertex){p,n,{c,c,c,235},(473+11*seed+3*u)/650.f,(6+21*t)/325.f};
    if(l&&j){
     data[num++]=prev[l-1];data[num++]=prev[l];data[num++]=next[l];
     data[num++]=next[l];data[num++]=next[l-1];data[num++]=prev[l-1];
    }
   }
   memcpy(prev,next,sizeof prev);
  }
 }
}
