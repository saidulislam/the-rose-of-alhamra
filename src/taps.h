// A short knock from the forte followed by the less damped response
// further along the edge. Only this scene plays these two sounds.
enum {TAP_LENGTH=8736};
static short knocks[2][TAP_LENGTH];
static int knockPos=TAP_LENGTH,knockId;
static void makeKnocks(void){
 unsigned rng=90739;
 loop(k,2){
  float low=0,mid=0;
  loop(i,TAP_LENGTH){
   float t=i/24000.f,w=t*6.283185307f;
   rng=1664525u*rng+1013904223u;
   float a=(rng>>8)*(1.f/8388608)-1;
   mid+=.49f*(a-mid);low+=.074f*(a-low);
   float clack=(a*5100+(mid-low)*8950)*expf(-165*t);
   float handle=5260*sinf((k?356:329)*w+1.1f*(1-expf(-94*t)))*expf(-59*t);
   float edge=0;
   loop(j,5){
    const float f[]={1175,1831,2837,4029,5641};
    const float gain[]={3840,3100,2070,1630,1040};
    edge+=gain[j]*sinf(w*f[j]*(k?1.118f:1.f))*expf(-t*(13+7*j));
   }
   float body=(clack+handle+edge)*(1-expf(-7000*t))*min(1.f,(TAP_LENGTH-i)*.002f);
   knocks[k][i]=(short)clamp(body,-27500,27500);
  }
 }
}
static void silkTap(int k){
 if(dev){SDL_LockAudioDevice(dev);knockId=k;knockPos=0;SDL_UnlockAudioDevice(dev);}
}
