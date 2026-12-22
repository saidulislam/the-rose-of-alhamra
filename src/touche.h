// Shared playback for a recorded pair. Data is right/up/forward relative
// to each actor. The source records both props and the blocking body.
#include "toucheClips.h"
static int toucheIndex(int pass){
 if(cut>=7)return -1;
 if(!pass)return cut;
 if(pass==1)return cut==3?7:cut==6?8:-1;
 return pass==2&&cut==6?9:-1;
}
static V toucheVector(int clip,int channel,float sample){
 int j=clamp((int)sample,0,15);
 float f=clamp(sample-j,0,1);
 const short *a=toucheClips[clip][j]+channel,*b=toucheClips[clip][j+1]+channel;
 return mul(between(v(a[0],a[1],a[2]),v(b[0],b[1],b[2]),f),.0001f);
}
static V toucheWorld(int rival,V p){
 return v(rival?-p.x:p.x,p.y,rival?p.z:-p.z);
}
#ifdef TOUCHE_TEST
static int bypassCapture;
#endif
static void touchePose(int rival,int pass,float elapsed,V pos,V *hand,V *axis,
                       float *twist,float *bend,float *lean,float *align){
#ifdef TOUCHE_TEST
 if(bypassCapture)return;
#endif
 int clip=toucheIndex(pass);
 if(clip<0)return;
 // Compress the lead when the previous beat is close and dissolve before
 // the next cut. Pin the real contact to the scene clock, giving the two
 // recorded weapons exactly the same sample time.
 float start=pass?-10.f:-15.f,end=pass?10.f:14.f;
 if(elapsed<=start||elapsed>=end)return;
 float blend=ease(elapsed,start,start*.5f)*(1-ease(elapsed,4,end));
 float sample=8.f+elapsed*(elapsed<0?-8.f/start:8.f/end);
 int attacking=toucheRivalLeads[clip]==rival;
 int offset=attacking?0:6;
 V local=toucheVector(clip,offset,sample);
 // Adapt to the longer hilts, midway between the character's two palms.
 local.x=clamp(local.x,-.375f,.375f);
 local.y=clamp(local.y+.038f,.915f,1.60f);
 local.z=clamp(local.z+(attacking?.012f:.097f),.345f,.584f);
 V grip=add(pos,toucheWorld(rival,local));
 V direction=unit(toucheWorld(rival,toucheVector(clip,offset+3,sample)));
 // Bashir catches low. Fan the two hilts apart during compression
 // to leave room for his broad guard and both gauntlets.
 float spread=clip==4?ease(elapsed,-5.f,0.f)*(1.f-ease(elapsed,3.f,8.f)):0;
 *hand=between(*hand,grip,(.80f-.24f*spread)*blend);
 *axis=bindArc(*axis,direction,dir(PI*.5f),.90f*blend);
 if(!attacking){
  V body=toucheVector(clip,12,sample);
  *twist+=(clamp(body.x,-.58f,.58f)-*twist)*.77f*blend;
  *lean+=(clamp(body.y,-.15f,.32f)-*lean)*.68f*blend;
  *bend+=(clamp(.052f+body.z,.01f,.185f)-*bend)*.70f*blend;
 }
 // Preserve the incoming recorded arc up to a short correction to the
 // game's curved blades. The same four contact ticks remain locked.
 *align*=1.f-blend*(1.f-ease(elapsed,-5.f,0.f)*(1.f-ease(elapsed,3.f,8.f)));
}
