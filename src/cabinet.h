// The armoury and the fight share the same depth-tested weapons.
static void lightMetal(float brightness,V source){
 bindMode(6);
 glUniform3fv(loc[1],1,&eye.x);glUniform3fv(loc[2],1,&right.x);
 glUniform3fv(loc[3],1,&top.x);glUniform3fv(loc[4],1,&view.x);glUniform1f(loc[5],lens);
 V sun=state==STUDY?v(1,.89,.72):ch==2||ch==3||ch==4?v(.65,.84,1):v(1,.73,.46);
 glUniform3fv(sunLoc,1,&sun.x);
 glUniform4f(hitLoc,source.x,source.y,source.z,brightness);
 flush(6,billets);
}
#include "antialias.h"
static void showArsenal(void){
 int hi=highRes();
 if(hi){glBindFramebuffer(GL_FRAMEBUFFER,metalFbo);glViewport(0,0,2560,1440);glClear(GL_DEPTH_BUFFER_BIT|GL_COLOR_BUFFER_BIT);}
 glDisable(GL_BLEND);glDisable(GL_DEPTH_TEST);
 // Soft falloff of a long softbox on indigo velvet.
 loop(j,32){
  float u=j/32.f,w=u+1/32.f;
  V a=v(480+740*cosf(TAU*u),262+335*sinf(TAU*u),0);
  V b=v(480+740*cosf(TAU*w),262+335*sinf(TAU*w),0);
  put(a,zero,0x050911,255,0,0);put(b,zero,0x050911,255,0,0);put(v(411,251,0),zero,0x203546,255,0,0);
 }
 flush(5,0);
 glEnable(GL_DEPTH_TEST);nearDetail=1;cheap=0;
 float tilt=armoryZoom==1?.224f:armoryZoom==2?.147f:.195f;
 float t=armoryAngle+.205f*sinf(armoryTime*.017f);
 V axis=v(cosf(tilt),sinf(tilt),0),s=v(-axis.y,axis.x,0);
 V face=along(v(0,0,cosf(t)),s,sinf(t));
 V normal=cross(face,axis);
 float offset=armoryZoom==1?-.057f:armoryZoom==2?.368f:.45f;
 float distance=armoryZoom==1?.524f:armoryZoom==2?.323f:.921f;
 V center=along(mul(axis,-offset),normal,armoryZoom==1?-.008f:armoryZoom==2?-.019f:-steels[armory].curve*.30f);
 Pose p={center,axis,face,normal,0,0,0,armory};
 eye=v(0,0,distance);view=v(0,0,-1);right=v(1,0,0);top=up;
 mountSaif(p,armory?1:0,2);lightMetal(0,zero);
 glDisable(GL_DEPTH_TEST);
 if(hi){glBindFramebuffer(GL_FRAMEBUFFER,0);glViewport(0,0,1280,720);
  rect(0,0,960,540,WHITE,255,0,1,1,-1);flush(3,metalColor);}
 glEnable(GL_BLEND);
 uiFade(0,96,0x030810,255,0);uiFade(430,540,0x030810,0,255);
 for(int i=0;i<8;i++)uiGem(424+16*i,460,i==armory?5:2, i==armory?5:2,i==armory?GOLD:0x826345,255);
 for(int j=-1;j<=1;j+=2){
  int x=j<0?33:927;
  uiStroke(v(x-j*7,262,0),v(x,270,0),2,GOLD,172);
  uiStroke(v(x,270,0),v(x-j*7,278,0),2,GOLD,172);
 }
 flush(5,0);
 int oldIndex=armory?armory-1:0;
 mid(14,2,GOLD,steels[armory].title);
 mid(61,0,WHITE,armory?names[oldIndex]:"Prince Zayd");
 mid(491,0,WHITE,"Left / Right   Sword        A   Detail        L / R   Rotate        B   Gallery");
 flush(4,font);
}
