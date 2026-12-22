// Two independently decaying voices. Allow the bite of the return strike
// to overlap the last modes of the blades sliding apart.
enum{RING_N=10100};
static short steelNote[4][RING_N];
static int strikeAt[]={RING_N,RING_N},strikeKind[2];
static void temper(void){
 unsigned seed=549;
 for(int k=0;k<4;k++){
  float last=0;
  for(int i=0;i<RING_N;i++){
   float t=i*(1.f/24000.f),a=6.2831853f*t;
   seed=1664525u*seed+1013904223u;
   float white=(int)(seed>>16)/32768.f-1.f;
   float grit=white-last;last=white;
   float pitch=(float[]){1403,1570,1077,597}[k];
   float note=1100*sinf(a*pitch)*expf(-10*t)+710*sinf(a*pitch*1.648f)*expf(-23*t);
   float after=t-(k==3?.067f:.028f);
   float slide=sin(a*(3200-4400*t))*expf(-29*t);
   float v=(k==3?.29f:1.f)*note+grit*(2140*expf(-139*t)+770*slide);
   if(after>0)v+=sinf(6.2831853f*after*((k==3?142:244)-190*after))*expf(-20*after)*(k>=2?4100:1260);
   steelNote[k][i]=v*min(1.f,i/18.f)*min(1.f,(RING_N-i)/860.f);
  }
 }
}
static void ringSteel(int k){
 if(!dev)return;
 SDL_LockAudioDevice(dev);
 int voice=strikeAt[1]>strikeAt[0];
 strikeKind[voice]=k;strikeAt[voice]=0;
 SDL_UnlockAudioDevice(dev);
}
static int steelSample(void){
 int s=0;
 for(int i=0;i<2;i++)if(strikeAt[i]<RING_N)s+=steelNote[strikeKind[i]][strikeAt[i]++];
 return s;
}
