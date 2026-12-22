// Extra foley, generated once at startup. All phases in cycles at 24 kHz.
// Each voice has its own envelope so a parry can cut off a swing.
enum {AIR_EDGE,AIR_HEAVY,CLASH,BOOT,FRACTURE,BREAKER,COUNT_FX};
static short airBank[COUNT_FX][10800];
static int airPos[COUNT_FX];
#include "saber_audio.h"
static void prepareAir(void){
 prepareSteel();
 unsigned seed=1741;
 float lo=0,mid=0;
 loop(j,COUNT_FX)airPos[j]=10800;
 loop(i,10800){
  seed=1664525u*seed+1013904223u;
  float n=(seed>>8)*(1.f/8388608)-1, t=i/24000.f, w=6.2831853f*t;
  lo+=.052f*(n-lo);mid+=.39f*(n-mid);
  float air=mid-lo, slam=(1-expf(-970*t))*expf(-17*t);
  float attack=expf(-t*49)*(1-expf(-2700*t));
  float blade=expf(-214*(t-.105f)*(t-.105f))*min(1.f,t*47);
  float big=expf(-141*(t-.164f)*(t-.164f))*min(1.f,t*47);
  airBank[AIR_EDGE][i]=(6400*air+4400*lo+540*sinf(w*(1140-1430*t)))*blade;
  airBank[AIR_HEAVY][i]=(3700*air+14200*lo+1030*sinf(w*(485-688*t)))*big;
  airBank[BOOT][i]=slam*(5230*sinf(w*77+3.6f*(1-expf(-110*t)))+12900*lo)+air*5020*attack;
  airBank[FRACTURE][i]=min(1.f,t*620)*expf(-12*t)*(2050*sinf(w*(487+813*t))+1230*sinf(w*974)+3900*air*(.62f+.38f*cosf(34*w)));
  airBank[BREAKER][i]=(slam*(8000*sinf(54*w+6*(1-expf(-93*t)))+9100*lo)+attack*4500*n);
 }
}
static int airMix(void){
 int a=0;loop(j,COUNT_FX)if(airPos[j]<10800)a+=(j==CLASH?struck[steelTake]:airBank[j])[airPos[j]++];
 return a;
}
static void cueAir(int which){
 if(!dev)return;
 SDL_LockAudioDevice(dev);
 airPos[which]=0;
 SDL_UnlockAudioDevice(dev);
}
