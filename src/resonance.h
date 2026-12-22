// Add an inharmonic ring, a cloth intake, and a damped scabbard stop to
// the original effects. Precompute the decays outside the audio callback.
enum {RING_A,RING_B,RING_C,DRAW,STOP,ROOM,PARTS};
static short foley[PARTS][13200];
static int cursor[PARTS]={13200,13200,13200,13200,13200,13200};
static void accent(int part){
 if(!dev)return;
 SDL_LockAudioDevice(dev);cursor[part]=0;SDL_UnlockAudioDevice(dev);
}
static void prepareFoley(void){
 unsigned noise=92237;
 loop(j,PARTS){
  float bass=0,hiss=0,prior=0;
  loop(i,13200){
   float t=i/24000.f;
   noise=noise*1664525u+1013904223u;
   float white=(noise>>8)*(2.f/16777216.f)-1;
   bass+=.071f*(white-bass);hiss+=.48f*(white-hiss);
   float grain=hiss-prior;prior=hiss;
   float signal;
   if(j<=RING_C){
    float q=6.2831853f*(j==RING_A?773:j==RING_B?522:944)*t;
    float ping=sinf(q)*.46f+sinf(1.013f*q)*.35f+.25f*sinf(2.32f*q)*expf(-13*t)+.22f*sinf(3.7f*q)*expf(-21*t);
    signal=3640*ping*expf(-(j==RING_B?22:12)*t)+3900*grain*expf(-114*t)+1430*sinf(1680*t)*expf(-55*t);
   }else if(j==DRAW){
    float e=(1-expf(-25*t))*expf(-10*t);
    signal=(11080*bass+2750*hiss+750*sinf(530*t+890*t*t))*e;
   }else if(j==STOP){
    signal=(1830*sinf(1370*t)+4750*grain)*expf(-80*t)+2270*sinf(649*t)*expf(-33*t);
   }else{
    float e=(1-expf(-54*t))*expf(-10*t);
    signal=e*(3300*sinf(503*t+2.25f*(1-expf(-72*t)))+2440*sinf(701*t)+3400*bass);
   }
   foley[j][i]=(short)(signal*(1-expf(-2100*t))*(1.f-(float)i/13200.f));
  }
 }
}
