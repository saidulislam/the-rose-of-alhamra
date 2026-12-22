// One leather shell sweeps from the cuff to the four knuckles. Centres and
// section widths below are in millimetres in the hilt's moving local frame.
typedef struct { V p,n; float u,vv;int shade; } HandVert;
static inline void handQuad(HandVert a,HandVert b,HandVert c,HandVert d){
 #define HV(t) put(t.p,t.n,t.shade,234,t.u,t.vv)
 HV(a);HV(b);HV(c);HV(a);HV(c);HV(d);
 #undef HV
}
// Rounded thenar muscle carries the thumb into the heel of the palm.
// Its inside stays outside the braid, even on the low-detail hand.
// The heel can flex toward the hilt on a return. Keep the inside of
// the leather on the tangent plane through the compressed pad. The
// half-space also contains every point between adjacent vertices.
static inline V gripSupport(Pose p,V pt,float sign){
 float d=sign*dot(sub(pt,p.hand),p.side);
 return along(pt,p.side,sign*max(0.f,.02226f-d));
}
static void thumbBase(Pose p,float t,float sign,int fine,V carpal){
 static const float pads[][5]={
  {-32,70,-31,0,0},{-18,63,-30,18,15},{-3,54,-27,24,19},
  {13,48,-26,23,20},{24,43,-18,22,22},{33,42,-11,17,18},{41,40,-7,7,7}};
 int n=fine?12:8;
 HandVert last[13],ring[13];
 loop(j,7){
  const float *r=pads[j];
  float mound=pulse(j,0,3,6);
  for(int i=0;i<=n;i++){
   float a=TAU*i/n,c=cosf(a),b=sinf(a);
   float x=r[0]+c*r[3]*.57f,y=r[1]+c*r[3],z=r[2]+b*r[4];
   // Short abductor belly bulges on the radial side of the wrist.
   x+=mound*(3.f*c-2.f*b)-3.f*ease(j,3,6);
   z-=mound*3.f*(1-b*b);
   V pt=gripPoint(p,t+.001f*x,sign*.001f*y,.001f*z);
   pt=along(pt,carpal,1-ease(j,0,4));
   V norm=unit(add(add(mul(p.side,c*sign),mul(p.normal,b)),mul(p.axis,.48f*c+.26f*(j-3))));
   ring[i]=(HandVert){gripSupport(p,pt,sign),norm,i/(float)n,j*.16f,j<=2?0x704d3c:0x7a5845};
   if(i&&j)handQuad(last[i-1],last[i],ring[i],ring[i-1]);
  }
  memcpy(last,ring,(n+1)*sizeof *ring);
 }
}
#include "formed-render.h"
static V loadedGlove(Pose p,int hand,int hi,int metal,int trim,float tighten){
 float s=hand?1.f:-1.f,t=gripStation(hand);
 int study=state==STUDY||state==TITLE||state==FINALE;
 int fine=hi&&study;
 p=handRoll(gripFrame(p),hand);
 V wrist=gripHeel(p,hand),out=mul(p.side,s);
 V carpal=sub(wrist,gripPoint(p,t-.037f,s*.073f,-.037f));
 V line=sub(rolledKnuckle(p,hand),wrist);
 V distal=unit(along(line,out,-dot(line,out)));
 V badge=zero;
 // Rotate the cuff opening to face down the metacarpals. The four
 // knuckles remain in their own planes, tangent to the finger roots.
 V open=along(mul(p.axis,dot(distal,p.normal)),p.normal,-dot(distal,p.axis));
 loadedFingers(p,hand,hi?(study?2:1):0,NULL,tighten);
 thumbBase(p,t,s,fine,carpal);
 static const float section[][5]={
 // x, y, z, half breadth, half thickness
 {-47,78,-59,0,0},{-43,77,-50,27,21},{-37,73,-37,32,25},
 {-29,67,-27,37,26},{-21,61,-18,41,27},{-13,56,-10,44,27},
 {-7,52,-1,48,26},{-3,48,7,49,25},{0,44,16,48,21},
 {0,36,22,46,17},{0,30,28,42,11},{0,26,31,0,0}};
 // Use enough dorsal samples to resolve the four metacarpal heads
 // in the close grip camera. Low detail retains the same silhouette.
 int sides=fine&&state==STUDY?36:fine?20:hi?14:8;

 HandVert left[37],right[37];
 const int coarse[]={0,2,4,6,8,10,11};
 for(int j=0;j<(hi?12:7);j++){
  int k=hi?j:coarse[j];const float *r=section[k];
  float a=0;
  float flex=1-ease(k,2,7);
  V transverse=unit(between(p.axis,open,.87f*flex));
  for(int i=0;i<=sides;i++,a+=TAU/sides){
   float u=sinf(a),v0=cosf(a),thumb=max(0.f,u)*pulse(k,2,5,8);
   float dx=r[0]+r[3]*u+thumb*7;
   float z=r[2]-thumb*8+u*ease(k,3,9)*5;
   // Raise a separate knuckle above each proximal phalanx.
   float crest=pulse(k,4,8,11)*max(v0,0.f);
   float fan=pulse(k,2,5,9);
   float little=max(-u,0.f);
   // Curl the ulnar edge under the grip. The index knuckle sits
   // higher and nearer the guard on a diagonal metacarpal fan.
   z+=max(u,0.f)*crest*3.8f-little*fan*3.5f;
   float ph=.267f*(dx-9+fan*5.f);
   float ridge=hi?crest*cosf(ph):0;
   float y=r[1]+v0*r[4]+ridge*2.1f-thumb*2;
   y-=little*little*pulse(k,4,7,10)*2.4f;
   y+=max(v0,0.f)*fan*(1.8f*cosf(ph)+1.f);
   z+=ridge*3.15f;
   if(fine){
    // Palmar pads compress while the dorsal tendons become more
    // apparent. Grip pressure is applied outside the braid.
    y+=ridge*(.65f+2.15f*tighten)-max(0.f,v0)*pulse(k,2,5,8)*2.7f;
    z+=crest*(.042f*dx+1.5f*tighten);
   }
   V pt=gripPoint(p,t+dx*.001f,s*.001f*y,z*.001f);
   pt=along(pt,carpal,1-ease(k,2,8));
   pt=along(pt,sub(transverse,p.axis),.001f*r[3]*u);
   if(k<=1){
    // Bury the tapered heel inside the cuff in full flexion.
    pt=along(along(along(wrist,line,k?-.12f:-.30f),transverse,.001f*r[3]*u),
             out,.001f*r[4]*v0);
   }
   pt=gripSupport(p,pt,s);
   if(i==0&&k==5)badge=pt;
   V n=unit(add(add(mul(transverse,u*.66f),mul(out,v0)),mul(p.normal,.39f*v0+.79f*ease(k,6,11)-.4f*(1-ease(k,0,3)))));
   if(fine)n=unit(along(n,p.axis,sinf(ph)*crest*(.45f+.23f*tighten)));
   if(k<3)n=unit(between(mul(distal,-1),n,ease(k,0,2)));
   // Burnish the high spots and occlude the valleys of the leather.
   float light=.965f+.158f*ridge+.055f*crest-.165f*(1-ease(k,2,4))-.092f*(1-v0);
   // Darken the roots where finger pads turn into the palm. The
   // knuckle edge remains lit on the striking side as the wrist rolls.
   light+=.14f*ridge-.19f*ease(k,6,10)+.074f*crest;
   // Broad pressure pad reads at normal play distance. Keep the
   // cuff seam dark while the first knuckles lift into the key.
   light+=max(v0,0.f)*fan*(.12f+.10f*tighten)-.12f*(1-ease(k,2,5));
   light-=.085f*(1-v0)*tighten*fan;
   // A raised diagonal welt crosses the gauntlet, running behind the
   // dorsal panel into the seam at the thumb. Darken the web where the
   // two pieces of the glove meet rather than outlining each finger.
   float welt=pulse(k+u*.85f,2.4f,3.5f,4.6f)*max(0.f,v0);
   light*=.90f+.19f*welt-.10f*thumb;
   int leather=((int)min(252.f,128*light)<<16)|((int)(79*light)<<8)|(int)(53*light);
   right[i]=(HandVert){pt,n,(float)i/sides,k*.077f,leather};
   if(i&&j)handQuad(left[i-1],left[i],right[i],right[i-1]);
  }
  memcpy(left,right,sizeof(HandVert)*(sides+1));
 }
 if(fine){
  // Seat the bezel and its gilt lip directly in the moving dorsal panel.
  V normal=unit(along(out,distal,.48f)),across=unit(along(distal,out,-.48f));
  V center=along(badge,normal,.0042f);
  tube(along(center,normal,-.011f),center,.016f,.0125f,0x311c16,12);
  tube(along(center,normal,-.0026f),along(center,normal,-.0015f),.014f,.0135f,trim,12);
  azulejo(along(center,normal,.0006f),normal,open,across,.0116f,0xd5a569);
 }
 return wrist;
}
static V glove(Pose p,int hand,int hi,int metal,int trim){
 return loadedGlove(p,hand,hi,metal,trim,graspLoad(hand,p.kind));
}
