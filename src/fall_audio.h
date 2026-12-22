// Short unvoiced catch, descending voiced exhale and a separate floor contact.
// Precompute at startup. No disk I/O, allocation or synthesis in the callback.
static short fallBank[4][3][16800];
static int fallAt[3]={16800,16800,16800},fallTone[3];
static void prepareFalls(void){
 for(int voice=0;voice<4;voice++){
 float pitch=(float[]){1.f,.82f,1.36f,1.13f}[voice];
 float mass=(float[]){1.f,1.18f,.78f,.9f}[voice];
 unsigned seed=8169+voice*51;float low=0,mid=0,phase=0,a[3]={0},b[3]={0};
 loop(i,16800){
  seed=seed*1664525u+1013904223u;
  float n=(seed>>8)/8388608.f-1,t=i/24000.f,w=t*6.283185f;
  low+=.034f*(n-low);mid+=.21f*(n-mid);
  float air=mid-low,attack=1-expf(-310*t);
  fallBank[voice][0][i]=attack*expf(-14*t)*(11700*air+4200*sinf(w*118*pitch+4*attack));
  phase+=.0002617994f*pitch*(86+76*expf(-8*t)+4*sinf(6*w)+13*low);
  // Excite three broad, descending resonances with a short ragged pulse
  // train. Air continues after the pitched part stops.
  float breath=max(0.f,t-.047f),airflow=(1-expf(-42*breath))*expf(-5.9f*breath);
  float gate=max(0.f,sinf(phase));gate*=gate;gate*=gate;
  float hiss=(.29f+.47f*breath)*n;
  float source=gate*gate*(1+.26f*n)*expf(-3.2f*breath)+hiss;
  float chest=0;
  loop(j,3){
   float hz=(float[]){670,1160,2370}[j]-(float[]){310,190,210}[j]*(1-expf(-4*breath));
   float r=(float[]){.984f,.979f,.962f}[j];
   hz*=.64f+.36f*pitch;float next=2*r*cosf(.0002617994f*hz)*a[j]-r*r*b[j]+source;
   chest+=(next-b[j])*(float[]){1790,870,446}[j];b[j]=a[j];a[j]=next;
  }
  chest=9600*tanhf(chest*.000085f)*airflow*expf(-breath*(voice+1)*.71f);
  fallBank[voice][1][i]=attack*(chest+10900*air*expf(-6*t)+6100*sinf(w*53/mass+4*attack)*expf(-17*t));
  float u=max(0.f,t-.079f*mass),late=(1-expf(-280*u))*expf(-18*u);
  fallBank[voice][2][i]=attack*expf(-13*t)*(8750*sinf(w*56/mass+3.4f*(1-expf(-54*t)))+17300*low)+late*(7220*air+3250*sin(463*u))+1200*n*expf(-74*t);
  // Cloth catches first, then the buckles and scabbard settle in two taps.
  float metal=0;
  for(int tap=0;tap<2;tap++){
   float dt=t-(tap?.142f:.042f)*mass;
   if(dt>0)metal+=(tap?730:1530)*expf(-38*dt)*(1-expf(-600*dt))*
    (sinf(dt*7090*pitch)+.63f*sinf(dt*11854*pitch)+1.3f*air);
  }
  fallBank[voice][2][i]+=metal+2300*air*expf(-12*t)*(1-expf(-90*t));
 }
 }
}
static int fallMix(void){
 int out=0;loop(i,3)if(fallAt[i]<16800)out+=fallBank[fallTone[i]][i][fallAt[i]++];
 return out;
}
static void bodyCue(int i,int actor,int chapter){
 if(!dev)return;
 int tone=!actor?0:actor>1?1+actor%3:((int[]){1,2,3,2,1,3,1})[chapter%7];
 SDL_LockAudioDevice(dev);fallTone[i]=tone;fallAt[i]=0;SDL_UnlockAudioDevice(dev);
}
