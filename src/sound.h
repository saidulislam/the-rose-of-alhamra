// Short, layered armor impacts. Prepare once, mix at 24 kHz with the score.
static short resonance[3][6500];
static int beatCursor[3]={6500,6500,6500};
// One dry steel scrape for a raised sword, a rising double chime for the crest.
static short tellWave[2][6400];
static int tellCursor[2]={6400,6400};
static void signalTone(int which){
 if(!dev)return;
 SDL_LockAudioDevice(dev);tellCursor[which]=0;SDL_UnlockAudioDevice(dev);
}
static void prepareHits(void){
 loop(i,6400){
  float t=i/24000.f;
  float env=(1-expf(-1600*t))*expf(-24*t);
  tellWave[0][i]=env*(4100*sinf(5040*t-8900*t*t)+1420*sinf(10121*t));
  float u=t-.087;
  tellWave[1][i]=3100*env*(sinf(3510*t)+.56*sinf(7050*t))+
   (u>0?3800*(1-expf(-980*u))*expf(-24*u)*sinf(5265*u):0);
 }

 unsigned seed=283;float noise=0;
 loop(j,3)loop(i,6500){
  float t=i/24000.f;
  seed=1664525*seed+1013904223;
  noise+=.42f*((int)(seed>>16)/32768.f-1-noise);
  float base=(160-29*j)*t+.94f*(1-expf(-t*66));
  float body=sinf(6.2831853f*base)+.49f*sinf(12.83f*base);
  float grit=noise*1.8f*expf(-86*t);
  float ring=(sinf(5573*t)+.49f*sinf(9270*t))*.19*expf(-21*t);
  resonance[j][i]=(short)((5150+1030*j)*(grit+body*expf(-33*t)+ring)*(1-expf(-t*2080)));
 }
}
static void thump(int which){
 if(!dev)return;
 SDL_LockAudioDevice(dev);beatCursor[which]=0;SDL_UnlockAudioDevice(dev);
}
// One low bronze strike for the eighth toll. The caught clapper never sounds.
static int bellTime=48000;
static void toll(void){
 if(!dev)return;
 SDL_LockAudioDevice(dev);bellTime=0;SDL_UnlockAudioDevice(dev);
}
static int bronzeSample(void){
 if(bellTime>=48000)return 0;
 float t=bellTime++/24000.f;
 return (int)((1-expf(-650*t))*expf(-2.7*t)*
  (4800*sinf(866*t)+2350*sinf(1739*t)+1500*sinf(2120*t)+1250*expf(-6*t)*sinf(5513*t)));
}
