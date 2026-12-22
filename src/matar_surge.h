// One crest traces the timing boundary. Mirror sends it back to
// the caster over the same interval as his stagger.
static void rainSurge(float phase,int returning){
 float travel=returning?ease(26-mirrorFlash,0,16):0;
 int clock=returning?reflectedPhase:curse;
 V focus=returning?between(reflectedOrigin,mob[1].p,travel):hero.p;
 focus.y=0;
 float radius=clamp(clock/34.f,0.f,1.8f)*1.52f*(1-travel);
 V prev[4];
 int peak=returning||(curse>=7&&curse<=34);
 float height=.16f+.20f*phase+.76f*travel;
 float lift=clamp(radius*1.75f,0,1);
 loop(k,81){
  float a=TAU*k/80.f;
  float wave=.6f*sinf(a*9+frame*.118f)+.4f*sinf(a*17-frame*.161f);
  float foam=sinf(a*31+frame*.13f);
  V d=dir(a);
  float r=radius+.038f*wave*lift;
  float y=(height+.064f*wave+.026f*foam)*lift;
  V crest=rise(along(focus,d,r),y+.027f);
  V q[]={rise(along(focus,d,max(.01f,r-.58f)),.021f),crest,along(rise(crest,-.029f),d,.042f),rise(along(focus,d,r+.19f),.025f)};
  if(k)loop(j,3){
   int bright=peak?0x9bffeb:0xf1a3ff,dark=peak?0x18998f:0x8241b4;
   int hi=j==1?192+wave*37:87;
   for(int vtx=0;vtx<6;vtx++){
    int l=j+((vtx==2||vtx==4||vtx==5)?1:0);
    V p=vtx==1||vtx==2||vtx==4?q[l]:prev[l];
    put(p,zero,l==0||l==3?dark:bright,l==0||l==3?0:hi,0,0);
   }
  }
  if(k%2&&lift>.45f){
   float t=((frame+7*k)%18)/18.f;
   sprite(rise(along(crest,d,.097f*t),.23f*t*(1-t)*4),.009f+.007f*t,peak?0xcfeaff:0xffbcff,163*(1-t));
  }
  memcpy(prev,q,sizeof prev);
 }
}
