// Cut on the bias around the moving clavicles. A broad folded shoulder
// cloth is fastened into the opposite side seam. The dark return and
// piping are part of the same panel, so no coplanar decoration flickers.
static void courtSurcoat(RobePoint g[][49],int n,int captain,int fine){
 int close=state==STUDY||state==FREE;
 int spans=close?40:fine?20:14;
 const int dir=captain?-1:1;
 // Distances across the doubled fabric. Wider gathers soften near the pin.
 static const float cut[]={0,.016,.034,.068,.19,.26,.46,.55,.71,.83,.91,.95,.975,1};
 static const float fold[]={-3,2,4,5,11,4,15,9,16,10,12,6,4,-2};
 static const int madder[]={0,0x361927,0xe3ac60,0x532028,0x7c202d,0x541628,0x982735,0x641727,0xb03439,0x76212f,0x91252b,0x4d1423,0xd4944e,0x481a21};
 static const int marine[]={0,0x0a2938,0xa1c6bb,0x164154,0x135863,0x103244,0x187681,0x164958,0x238480,0x196068,0x246b72,0x163744,0xc9d7b7,0x103037};
 RobePoint old[14],cur[14];
 V pin=zero,tangent=zero,norm=zero;
 for(int k=0;k<=spans;k++){
  float u=(float)k/spans,side=u*2-1;
  float a=.216f*side*dir;
  float tension=sinf(PI*u);
  float arc=11.04f+8.20f*u+.50f*side*side;
  if(captain)arc=14.3f+3.87f*side*side+.82f*side;
  float height=1.92f+.72f*tension-.43f*side;
  for(int j=0;j<=13;j++){
   float x=cut[j],y=arc+height*x;
   float gather=sinf(8*u-2*x+.17f*sinf(frame*.036f));
   float offset=.015f+.001f*fold[j]*(.6f+.52f*tension)+.003f*gather;
   RobePoint p=brocadeAt(g,n,a,y,offset);
   p.u=2.2f*u;p.vv=x*.51f;
   float tilt=j==0?0:(fold[j]-fold[j-1])*.042f;
   p.n=unit(rise(p.n,-tilt));
   cur[j]=p;
   if(k&&j)robePatch(old[j-1],cur[j-1],p,old[j],
       dye((captain?marine:madder)[j],.81f+.17f*tension+.044f*gather),j==2||j==12?241:246);
  }
  if(k==spans*5/8){
    pin=cur[7].p;norm=cur[7].n;tangent=unit(cross(norm,up));
  }
  memcpy(old,cur,sizeof old);
 }
 V center=along(pin,norm,.018f);
 if(close){
  tube(along(pin,norm,-.004f),center,.035f,.033f,0x512e22,16);
  opalSeal(center,norm,tangent,.034f,captain?0x174661:0x067870,8);
 }else inlay(center,norm,tangent,.036f,captain?0xaccdc9:0xd2a45d);
}
// The Rain Court captain wears a short pleated storm cape. Sample the
// sockets after deformation, keep the hem clear of the sword side.
static void riverCape(RobePoint g[][49],int n,V fw,V rt,float drive,int fine){
 int rows=fine?17:10,cols=fine?24:14;
 RobePoint prev[25],now[25];
 float load=clamp(mob[1].speed,0,1);
 for(int j=0;j<=rows;j++){
  float t=(float)j/rows,hang=t*t;
  for(int k=0;k<=cols;k++){
   float x=2.f*k/cols-1.f;
   RobePoint p=brocadeAt(g,n,.5f-.156f*x,21.76f-.78f*x*x,.016f);
   float w=sinf(13.4f*x+.7f*t+.27f*sinf(.046f*frame-3*t));
   float fan=.085f*load+.028f*drive;
   float fold=.022f*w+.014f*cosf(x*6.4f+3*t);
   RobePoint anchor=brocadeAt(g,n,.5f-.167f*x,21.76f-.78f*x*x-12.48f*t,.018f);
   p.p=between(p.p,anchor.p,ease(t,0,.29f));
   p.p=rise(p.p,-(.27f+.094f*x-.058f*x*x)*hang+hang*fan);
   p.p=along(p.p,fw,-t*(.061f+fold+.047f*x*x)-hang*(.085f+fan+.027f*sinf(.041f*frame-2*t+x)));
   p.p=along(p.p,rt,t*(.058f*x+.031f*drive)+hang*.041f*sinf(.053f*frame-3*t+x));
   p.n=unit(along(mul(fw,-1),rt,x*.51f-.34f*cosf(13.4f*x+.7f*t)));
   p.u=1.8f*x;p.vv=t*2;now[k]=p;
   if(j&&k){
    int border=j==rows||k==1||k==cols;
    int color=border?0x537e7d:j==rows-1?0x102a40:0x155462;
    robePatch(prev[k-1],prev[k],p,now[k-1],dye(color,.85f+.21f*w),border?237:242);
   }
  }
  memcpy(prev,now,(cols+1)*sizeof(RobePoint));
 }
}
