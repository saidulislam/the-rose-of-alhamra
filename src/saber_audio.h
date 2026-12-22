// One recorded block under two steel voices. The lower body of Dawn is
// stable. The other blade changes with its owner and the way it is stopped.
// Pre-render the sliding contact so the callback is just a sample read.
enum { WALL_STOP, GLIDE, BEAT_BACK, FINISH_STOP, STEEL_TAKES=8 };
static short struck[STEEL_TAKES][10800];
static int steelTake;
static void prepareSteel(void){
 unsigned seed=46519;
 loop(m,STEEL_TAKES){
  int event=m/2,high=m&1;
  float weight=event==WALL_STOP?.81f:event==FINISH_STOP?1.06f:.94f;
  float tone=((float[]){.91f,1.12f,.85f,.96f})[event]*(high?1.063f:.975f);
  float scrape=((float[]){.17f,1.f,.58f,.85f})[event];
  float rub=0,prior=0,body=0,phase=0;
  loop(i,10800){
   float t=i/24000.f, w=6.2831853f*t;
   seed=seed*1664525u+1013904223u;
   float white=(seed>>8)*(1.f/8388608)-1;
   float grain=white-prior;prior=white;
   rub+=.32f*(white-rub);body+=.092f*(white-body);
   float attack=(1-expf(-t*5200))*expf(-t*72);
   float thud=expf(-41*t)*(1-expf(-2500*t));
   float bell=0;
   // Two sets of partials with separate damping. A hard block chokes
   // the upper overtones sooner than a drawn parry.
   float damp=(event==WALL_STOP?1.85f:event==BEAT_BACK?1.28f:1.f);
   loop(j,4){
    float f=((float[]){1168,1892,3518,5381})[j];
    float k=((float[]){1530,1120,823,570})[j];
    float decay=expf(-t*damp*(10+6*j));
    bell+=k*decay*(sinf(w*f)+.92f*sinf(w*tone*(f+45+17*j)));
   }
   // The sliding hiss rises after the first click, with irregular
   // stick and release, then dies away as the hands separate.
   float u=clamp((t-.015f)/(high?.141f:.112f),0.f,1.f);
   phase+=.008f*(1+u*1.65f)*tone+.001f*white;
   float friction=sinf(u*3.14159265f)*(1-u)*scrape*
      (.70f+.21f*sinf(phase)+.09f*sinf(phase*.35f));
   float slide=friction*(4100*(white-rub)+9800*(rub-body)+2050*sinf(phase*12));
   float strike=attack*(2550*grain+2500*white)+thud*(4420*sinf(w*312*weight)+8200*body);
   // A smaller second impulse as pressure reverses along the blades.
   float r=max(0.f,t-(high?.052f:.067f));
   float slip=scrape*(1-expf(-2600*r))*expf(-r*40)*
     (3800*(white-rub)+1700*sinf(w*2687*tone)+2100*sinf(w*1218));
   float result=(strike+slip+bell*min(1.f,t*2300)+slide)*weight*min(1.f,(10800-i)*.002f);
   struck[m][i]=(short)clamp(result,-27500,27500);
  }
 }
}
static void cueSteel(int event,int edge){
 if(!dev)return;
 SDL_LockAudioDevice(dev);
 steelTake=2*event+(edge&1);
 airPos[AIR_EDGE]=airPos[AIR_HEAVY]=10800;
 airPos[CLASH]=0;
 SDL_UnlockAudioDevice(dev);
}
