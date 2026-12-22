// Mono, 24 kHz. Generate the small one-shot library before opening SDL.
// No gameplay RNG, allocations or transcendental functions on the mixer thread.
enum {SOLE, SPLASH, GRAVEL, BLOCK, SEAL, LINK, BRAID, CATCH, EXHALE, SFX_COUNT};
static short gesture[SFX_COUNT][24000];
static float damp(float t,float rate){
 return t<0?0:(1-expf(-2500*t))*expf(-rate*t);
}
static float wire(float t,float hz){
 float x=6.2831853f*hz*t;
 return sinf(x)+.44f*sinf(2.39f*x)+.22f*sinf(4.14f*x);
}
static void prepareGestures(void){
 unsigned bits=391;
 float lo=0,midband=0;
 loop(i,24000){
  bits=bits*1664525u+1013904223u;
  float t=i/24000.f,white=(bits>>8)/8388608.f-1;
  lo+=.068f*(white-lo);
  midband+=.41f*(white-midband);
  float high=white-midband;
  float heel=(4200*sinf(846*t+2*(1-expf(-90*t)))+2300*midband)*damp(t,43);
  float toe=(1870*sinf(1390*t)+3600*lo)*damp(t-.051f,51);
  float leather=4200*high*damp(t,112)+1600*midband*damp(t-.027f,48);
  gesture[SOLE][i]=heel+toe+leather;
  gesture[GRAVEL][i]=.72f*heel+toe+5500*midband*damp(t-.018f,19)*(1+.38f*sinf(231*t));
  gesture[SPLASH][i]=.83f*heel+7200*midband*damp(t-.012f,17)+3000*high*damp(t-.069f,28)
    +860*sinf(3500*t+13900*t*t)*damp(t-.081f,48);
  gesture[BLOCK][i]=(7900*high+5200*wire(t,302))*damp(t,63)+3300*wire(t,471)*damp(t-.018f,28);
  // Bronze seal pressed home with a leather flap and a delayed second knock.
  gesture[SEAL][i]=(6900*sinf(784*t+1.9f*(1-expf(-88*t)))+5100*midband)*damp(t,14)
    +3600*wire(t,411)*damp(t-.043f,15)+2300*wire(t,618)*damp(t-.18f,10);
  // A shearing pin, then separate lengths of chain striking the flagstones.
  float chain=(12800*high+6100*wire(t,1341))*damp(t,53)+5100*wire(t,536)*damp(t-.012f,16);
  loop(j,7){
   float u=t-((float[]){.09f,.16f,.26f,.31f,.345f,.43f,.496f})[j];
   if(u>=0)chain+=(4900-400*j)*(wire(u,754+(j*293)%1100)+1.12f*midband)*damp(u,31+j*3);
  }
  gesture[LINK][i]=chain;
  // Sliding fibres catch in uneven bursts as the braid pulls taut.
  float twist=6.2831853f*(121*t+103*t*t)+.88f*sinf(63*t);
  float stress=(.25f+.75f*t)*(.72f+.28f*sinf(49*t+.84f*sinf(19*t)));
  gesture[BRAID][i]=(7800*midband+4200*sinf(twist)+2000*sinf(2.03f*twist))*
    stress*min(1,t*12)*clamp((.68f-t)*23,0,1);
  // The load settles against the stopped clapper before all sound falls away.
  float pull=(sinf(1200*t+3*sinf(31*t))+2*midband)*clamp((.59f-t)*10,0,1);
  gesture[CATCH][i]=1750*pull*damp(t-.12f,3)+(8500*sinf(642*t+3*(1-expf(-130*t)))+7400*midband)*damp(t,14)
    +2900*wire(t,236)*damp(t-.019f,21)+4500*lo*damp(t-.083f,11);
  // Open fifth on C sharp under the first bar of the rescue theme.
  float breath=t*(1-t)*(1-t);
  gesture[EXHALE][i]=breath*(27400*lo+5300*midband+9700*sinf(1739.2f*t)+5700*sinf(2609.5f*t));
 }
}
// Three one-shot lanes allow a last step under an impact or a falling chain.
typedef struct{int offset,rate,level;const short*wave;} SoundLane;
static SoundLane lanes[3];
static void gestureStart(int lane,int effect,int rate,int level){
 lanes[lane]=(SoundLane){0,rate,level,gesture[effect]};
}
static int gestureMix(void){
 int sum=0;
 loop(i,3){
  SoundLane*l=lanes+i;
  if(!l->wave)continue;
  int at=l->offset>>10,f=l->offset&1023;
  int value=l->wave[at]+((l->wave[at+1]-l->wave[at])*f>>10);
  sum+=value*l->level/256;
  l->offset+=l->rate;
  if(l->offset>=23999*1024)l->wave=NULL;
 }
 return sum;
}
static int district,dueling,onRoad,rainMix,airLevel,roomLevel;
static int silence,aperture=4096;
static unsigned variations[12];
static int fxScale[12];
static void playEffect(int n){
 unsigned turn=variations[n]++;
 int wet=district>=2&&district<=4;
 int level=((int[]){160,165,133,137,104,110,103,198,154,177,177,128})[n];
 if(n==11){
  int floor=wet?SPLASH:district==1?GRAVEL:SOLE;
  gestureStart(0,floor,(int[]){940,1088,991,1050,922,1064}[turn%6],dueling?196:252);
  return;
 }
 if(n==4&&dueling){
  gestureStart(1,BLOCK,966+turn%5*47,193);
  return;
 }
 if(n==2&&dueling){
  // A bind adds its own tuned accent. Keep the common contact short and low.
  gestureStart(1,BLOCK,736+turn%4*71,225);
  return;
 }
 if(n==2&&onRoad)level=104;
 if(n==1||n==10||n==8||n==0||n==9)level+=((int)(turn%4)-2)*9;
 fxScale[n]=level;
 pos[n+3]=0;
}
// Two early reflections of the effects only. Short dark walls in the keep,
// quieter open air by the river. The delay contains no feedback.
static int spaceSample(int dry){
 static int delay[4096],head,wall,wind,spray;
 static unsigned seed=8423;
 seed=seed*1664525u+1013904223u;
 int noise=(int)(seed>>16)-32768;
 wind+=(noise-wind)/32;spray+=(noise-spray)/4;
 int echo=delay[(head+4096-969)&4095]+delay[(head+4096-2137)&4095]/2;
 wall+=(echo-wall)/4;
 delay[head]=dry;head=(head+1)&4095;
 int weather=(wind*(256-rainMix)+spray*rainMix/2)/256;
 return dry+wall*roomLevel/256+weather*airLevel/256;
}
