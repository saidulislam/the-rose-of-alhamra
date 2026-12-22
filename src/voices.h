// Dialogue playback owns a single bus. All cues are original performances
// synthesized with ElevenLabs stock voices and supplied as mono 24 kHz PCM.
static short linePcm[6][96000];
// Smooth the speech envelope on the audio thread. Publish once per block.
static SDL_atomic_t speakingJaw;
static int jawLevel;
static int lineLength[6],voiceLine=-1,voiceAt,voiceGain;
// Broad lip cues at 60 Hz. Measure voiced energy, high-frequency
// articulation and silence separately, without modifying the audio.
typedef struct {float open,round,stretch,seal;} SpeechShape;
static SpeechShape shapes[6][241];
#include "diction.h"
static void analyzeLine(int i){
 SpeechShape samples[241]={0};
 int frames=(lineLength[i]+399)/400;
 for(int j=0;j<frames;j++){
  float energy=0,bright=0;
  for(int k=j*400;k<min(lineLength[i],j*400+400);k++){
   float x=linePcm[i][k],dx=x-(k?linePcm[i][k-1]:x);
   energy+=x*x;bright+=dx*dx;
  }
  float level=sqrtf(energy/400.f),hiss=sqrtf(bright/(energy+1));
  float voicing=1-clamp((hiss-.24f)*2.1f,0.f,1.f);
  float gate=clamp((level-65.f)/570.f,0.f,1.f);
  samples[j].open=gate*(.13f+.76f*voicing*level/(level+1520.f));
  samples[j].round=gate*clamp((.21f-hiss)*7.f,-.54f,1.f);
 }
 // Anticipate vowel onsets while retaining closures between words.
 for(int j=0;j<frames;j++)for(int k=-2;k<=4;k++){
  int t=j+k;
  if(t<0||t>=frames)continue;
  float weight=(4-abs(k-1))*.0625f;
  shapes[i][j].open+=samples[t].open*weight;
  shapes[i][j].round+=samples[t].round*weight;
 }
 articulate(i,frames);
}
static void loadLines(void){
 loop(i,6){
  char path[32];snprintf(path,sizeof path,"line%d.pcm",i);
  FILE*f=fopen(path,"rb");if(!f)continue;
  lineLength[i]=fread(linePcm[i],sizeof(short),96000,f);fclose(f);analyzeLine(i);
 }
}
static void say(int i){
 if(!dev)return;
 SDL_LockAudioDevice(dev);voiceLine=i;voiceAt=jawLevel=0;SDL_AtomicSet(&speakingJaw,0);SDL_UnlockAudioDevice(dev);
}
static int lineMix(int bed){
 int speaking=voiceLine>=0&&voiceAt<lineLength[voiceLine];
 int dry=speaking?linePcm[voiceLine][voiceAt++]:0;
 int level=abs(dry);
 jawLevel+=(level-jawLevel)/(level>jawLevel?132:985);
 voiceGain=clamp(voiceGain+(speaking?5:-1),0,4800);
 return bed*(9600-voiceGain)/9600+dry*4/5;
}
