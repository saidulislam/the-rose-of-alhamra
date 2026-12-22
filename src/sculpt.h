#include "atelierHead.h"
// The OBJ positions replace the old startup assembly of static head
// planes. Keep the expression masks in the original landmark frame to
// preserve blink, speech, cheek and jaw weights across the edited heads.
static const float jawTension[9]={3.1f,1.5f,2.2f,1.6f,3.8f,1.8f,2.4f,2.65f,1.45f};
typedef struct {
 float x,y,z;
 float cheek,fold,lowerLid,jowl,chin,upperLip,lowerLip,temple;
 float frontalis,innerBrow,glabella,mentalis,dimple;
} Relief;
static const Relief *headRelief(int cell){
 // Static head-specific corrections and expression masks are built only
 // once. All runtime work is per point rather than per triangle corner.
 static Relief masks[9][468];
 static unsigned char ready[9];
 Relief *out=masks[cell];
 if(ready[cell])return out;
 const short (*m)[10]=castFit[cell];
 float nose=m[4][1]/64.f, lip=m[13][1]/64.f, end=m[152][1]/64.f;
 loop(i,468){
  float ax=fabsf(m[i][0]/64.f),y=m[i][1]/64.f,p=y-lip;
  float cheek=padAt(ax-47,33)*padAt(y-30,35);
  float joint=padAt(ax-64,31)*padAt(y-end+50,40);
  float chin=padAt(ax,42)*padAt(y-end+14,26);
  float lower=padAt(ax,30)*padAt(p-9,10);
  float upper=padAt(ax,28)*padAt(p+6,8);
  float fold=padAt(ax-(17+.47f*(y-nose-6)),8.5f)*padAt(p+17,21);
  const short *v=atelierHead[cell][i];
  out[i]=(Relief){v[0]/128.f,v[1]/128.f,v[2]/128.f,cheek,fold,padAt(ax-41,24)*padAt(y-11,11),
                    joint,chin,upper,lower,padAt(ax-66,21)*padAt(y+2,26),
                    padAt(ax-29,37)*padAt(y+32,26),
                    padAt(ax-21,23)*padAt(y+19,16),
                    padAt(ax-9,13)*padAt(y+22,14),
                    padAt(ax,22)*padAt(p-18,16),
                    padAt(ax-35,14)*padAt(p+3,16)};
 }
 ready[cell]=1;
 return out;
}

// Hermite half-edge construction for the oblique portrait. Work from
// the two deformed endpoints so incident triangles, including those on
// opposite sides of a material seam, get exactly the same new position.
static Vertex reliefMid(Vertex a,Vertex b){
 Vertex m;
 V ab=sub(b.p,a.p);
 float len2=dot(ab,ab);
 float displacement=.115f*ease(len2,.000004f,.000121f)*(1-ease(len2,.00065f,.00175f));
 V correction=sub(mul(b.n,dot(b.n,ab)),mul(a.n,dot(a.n,ab)));
 m.p=along(between(a.p,b.p,.5f),correction,displacement);
 m.n=unit(add(a.n,b.n));
 loop(k,4)m.c[k]=(a.c[k]+b.c[k]+1)/2;
 m.u=.5f*(a.u+b.u);
 m.t=.5f*(a.t+b.t);
 return m;
}
static void settleSilhouette(int first){
 // Expand from the end so that only the original triangles are read.
 int count=(num-first)/3;
 num=first+12*count;
 for(int i=count-1;i>=0;--i){
  Vertex *face=data+first+3*i,*d=data+first+12*i;
  Vertex a=face[0],b=face[1],c=face[2];
  Vertex x=reliefMid(a,b),y=reliefMid(b,c),z=reliefMid(c,a);
  d[0]=a;d[1]=x;d[2]=z;
  d[3]=x;d[4]=b;d[5]=y;
  d[6]=z;d[7]=y;d[8]=c;
  d[9]=x;d[10]=y;d[11]=z;
 }
}
