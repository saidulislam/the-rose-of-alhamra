// Traditional phase-matched FK accents. The local header is produced by
// opalmotion/bake.py. All timing is expressed in simulation time.
#include "tcstage.h"
typedef struct {
 float pelvis,thorax,weight,sink,bank,reach,sweep,level,radius,roll,chest;
 float amount;
} StageStroke;
static StageStroke stageAt(int slot,float time,float hit,float side,float strength){
 if(time<=0||time>=1||strength<=0)return (StageStroke){0};
 // Piecewise cubic phase. Match left and right time derivatives at impact
 // so a short wind-up never creates a kink in the descending wrist.
 const float apex=.4f,velocity=min(apex/hit,(1-apex)/(1-hit));
 float x;
 if(time<hit){
  float u=time/hit;
  x=u*(apex+u*(1-u)*(apex-hit*velocity));
 }else{
  float u=(1-time)/(1-hit);
  x=1-u*(1-apex+u*(1-u)*(1-apex-(1-hit)*velocity));
 }
 float t=clamp(x*50,0,50);int j=min(49,(int)t);
 const short *a=tcAccent[slot][j],*b=tcAccent[slot][j+1];
 float q[11];
 loop(i,11)q[i]=.0001f*(a[i]+(b[i]-a[i])*(t-j));
 float k=strength*ease(time,0,.185f)*(1-ease(time,.67f,1));
 return (StageStroke){q[0]*side,q[1]*side,q[2]*side,q[3],q[4]*side,q[5],
   q[6]*side,q[7],q[8],q[9]*side,q[10]*side,k};
}
static StageStroke stagePlay(int id,float f){
 Actor*a=mob+id;
 if(!id){
  if(lunging())return (StageStroke){0};
  if(combo==2)return stageAt(2,f,.427f,1,.56f);
  return stageAt(combo,f,combo?.356f:.391f,1,1);
 }
 // A raised enemy guard spends the anticipation interval in the telegraph.
 if(id==1&&ch==4)return (StageStroke){0};
 int rev=id==1&&ch==5?echoCut==1:a->type==1;
 int chop=id==1&&ch==5?echoCut==2:a->type==2;
 float t=a->wind?.184f*ease(steelWind(a)-a->wind,0,17):.184f+.816f*f;
 return stageAt(rev?1:0,t,.384f,1,chop?.63f:.82f);
}
static StageStroke stageDuel(int c,float since){
 // The lead fighter follows the motion until the bind solver picks up the
 // wrist. Separate time windows for the seven directors' camera timings.
 if(c<0||c>=7)return (StageStroke){0};
 float wind=((float[]){24,23,22,20,20,27,22})[c];
 float tail=((float[]){36,33,32,36,30,38,39})[c];
 float level=((float[]){.92f,.94f,.94f,.89f,.43f,.55f,1.f})[c];
 float side=(c==1||c==3)?-1:1;
 return stageAt(c==2?1:c==5?2:0,(since+wind)/(wind+tail),wind/(wind+tail),c==2?-1:side,level);
}
// The extension limit and the hand-to-hilt solve follow this pass. Keep the
// wrist on the designed contact path through each active impact window.
static void stageGrip(StageStroke s,float free,float direction,float *yaw,float *height,
                      float *radius,float *roll,float *pitch,float *az){
 float w=s.amount*free;
 *yaw+=w*s.sweep*.67f;
 *height+=w*(s.level-.36f*s.sink);
 *radius+=w*(s.radius-.044f);
 *roll+=w*s.roll*.69f;
 *pitch+=w*(1.12f*s.level+.18f*s.roll);
 *az+=w*.52f*s.sweep*direction;
}
// The armed walk and run synchronize with the existing stride, while the
// resting guard continues on a slow independent breath clock.
static StageStroke stageCarry(int index){
 Actor*a=mob+index;
 float walk=ease(a->speed,.02f,.48f),run=ease(a->speed,.48f,1);
 float gain[]={1-walk,walk-run,run};
 float q[11]={0};
 loop(k,3)if(gain[k]>0){
  float f=k?a->step/TAU:(frame%280)/280.f+index*.191f;
  f=(f-floorf(f))*64;
  int j=(int)f;
  const short *a=tcCarry[k][j&63],*b=tcCarry[k][(j+1)&63];
  float g=gain[k]*.0001f;
  loop(c,11)q[c]+=g*(a[c]+(b[c]-a[c])*(f-j));
 }
 return (StageStroke){q[0],q[1],q[2],q[3],q[4],q[5],
   q[6],q[7],q[8],q[9],q[10],1};
}
