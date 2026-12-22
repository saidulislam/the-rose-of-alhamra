#include "formed.h"
#include "palmLight.h"
#include "saddle.h"
#include "joints.h"
typedef __typeof__(*formV) FormPoint;
#include "hand-lods.h"
static V fittedGrip(Pose p,int hand,float force,V elbow,int lod){
 p=handRoll(gripFrame(p),hand);
 float s=hand?1.f:-1.f,t=gripStation(hand);
 V wrist=gripHeel(p,hand),offset=sub(wrist,gripPoint(p,t-.032f,s*.066f,-.045f));
 // Match cuff to radius without carrying a full forearm twist into the thumb.
 float shift=len(offset);
 float travel=lod==1?.020f:.025f;
 if(shift>travel){
  V keep=mul(offset,travel/shift);
  wrist=add(sub(wrist,offset),keep);offset=keep;
 }
 V palm=unit(sub(wrist,elbow));
 const FormPoint *vertices=lod==2?formV:lod?midHandV:farHandV;
 const unsigned short (*tri)[3]=lod==2?formTri:lod?midHandTri:farHandTri;
 #define CARD(x) ((int)(sizeof(x)/sizeof(*(x))))
 int countV=lod==2?CARD(formV):lod?CARD(midHandV):CARD(farHandV);
 int countT=lod==2?CARD(formTri):lod?CARD(midHandTri):CARD(farHandTri);
 #undef CARD
 enum{NV=sizeof formV/sizeof *formV};
 static _Thread_local HandVert a[NV];
 // Expand each source vertex once. Reuse the packed data and facing
 // flag across triangles. Keep rim faces at glancing angles.
 static _Thread_local Vertex packed[NV];
 static _Thread_local Uint8 visible[NV];
 const unsigned char *bounce=lod==2?palmClose:lod?palmMid:palmFar;
 loop(i,countV){
  const FormPoint*b=vertices+i;
  float x=b->x/64000.f,y=b->y/64000.f,z=b->z/64000.f,w=b->w/255.f;
  V n=add(mul(p.axis,b->nx/126.f),add(mul(p.side,s*b->ny/126.f),mul(p.normal,b->nz/126.f)));
  float r=sqrtf(y*y+z*z);
  // Pin skin on the hilt. Spread the wrist correction along the back of the glove.
  float fx=1-ease(b->f/32000.f,-.008f,.077f);
  V pt=along(gripPoint(p,t+x,s*y,z),offset,fx*ease(r,.019f,.057f));
  if(b->f<480){
   float m=1-ease(b->f/32000.f,-.024f,.015f);
   V delta=sub(pt,wrist);
   V socket=along(wrist,palm,-.028f);
   pt=between(pt,along(socket,delta,.31f),m*.34f);
  }
  pt=along(pt,n,-.0014f*force*ease(r,.024f,.046f)*(1-w));
  // Hand-dyed goatskin. Raised folds follow each individual joint.
  float l=b->l*(bounce[i]*(1.f/(145.f*202.f)));
  if(lod==2&&b->f>2688){
   float knuckle=reliefK[i]/127.f;
   l*=1.f+.44f*knuckle;
   pt=along(pt,n,knuckle*.0018f*ease(r,.024f,.038f));
  }
  l=min(1.93f,l);
  int shade=((int)(117*l)<<16)|((int)(64*l)<<8)|(int)(46*l);
  if(lod==2)a[i]=(HandVert){pt,n,x*7+z*2,y*6+z*5,shade};
  packed[i]=(Vertex){pt,n,{shade>>16,shade>>8,shade,234},x*7+z*2,y*6+z*5};
  visible[i]=lod==2||dot(n,sub(eye,pt))>-.36f;
 }
 if(num+3*countT>400000){puts("hand vertex overflow");exit(7);}
 loop(i,countT){
  const unsigned short *ix=tri[i];
  if(!(visible[ix[0]]|visible[ix[1]]|visible[ix[2]]))continue;
  data[num++]=packed[ix[0]]; data[num++]=packed[ix[1]]; data[num++]=packed[ix[2]];
 }
 if(lod<2)return wrist;
 // The saddle rides the skin, including the wrinkle where the palm meets the cuff.
 HandVert courses[2][32];
 const float relief[]={.0039f,.0033f,.0026f,.0024f,.0028f,.0025f,.0023f,.0021f,.0020f,.0003f};
 const int ink[]={0x186864,0x1d817d,0xd3a567,0x4e2718,0x562e1c,0x351913,0x5c301b,0xcca766,0x67351f,0x351913};
 loop(j,10){
  loop(i,32){
   __typeof__(*saddle[0])*d=&saddle[j][i];
   const unsigned short *f=formTri[d->face];
   HandVert l=a[f[0]],b=a[f[1]],c=a[f[2]];
   V n=unit(add(mul(l.n,1-d->u-d->v),add(mul(b.n,d->u),mul(c.n,d->v))));
   V pt=add(mul(l.p,1-d->u-d->v),add(mul(b.p,d->u),mul(c.p,d->v)));
   courses[j&1][i]=(HandVert){along(pt,n,relief[j]),n,i/32.f,j*.1f,ink[j]};
  }
  if(j)loop(i,32){
   int k=(i+1)%32;
   HandVert *h=courses[!(j&1)],*g=courses[j&1];
   int col=j==3&&(i%4==1||i%4==2)?0xbf8f4f:j==7&&i%2?0x482819:ink[j];
   HandVert l=h[i],b=h[k],c=g[k],d=g[i];l.shade=b.shade=c.shade=d.shade=col;
   handQuad(l,b,c,d);
  }
 }
 return wrist;
}
