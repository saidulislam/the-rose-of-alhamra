#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <SDL.h>
#include "width.h"
#define W 960
#define H 540
#define GOLD 0xf6c779
#define WHITE 0xfff2d6
#define JADE 0x78ffe2
#define RED 0xff644b
#define DARK 0x0b101c
#define VIO 0xec95ff
#define min(a,b) ((a)<(b)?(a):(b))
#define max(a,b) ((a)>(b)?(a):(b))
#define clamp(a,l,h) min(h,max(l,a))
#define loop(i,n) for(int i=0;i<(n);i++)
SDL_AudioDeviceID dev;
short *samples[16];int lengths[16],pos[16],song=-1,volume=6;
int duck=1024; // 15 is the fourth music file, after twelve effects.
#include "voices.h"
#include "sound.h"
#include "resonance.h"
#include "courtyard_audio.h"
#include "scene_audio.h"
#include "impact_audio.h"
#include "taps.h"
#include "fall_audio.h"
#include "ring.h"
void mix(void*u,Uint8*buf,int len){
 short*out=(short*)buf;
 loop(i,len/2){
 int musicSum=scoreSample(),v=steelSample()+fallMix()+bronzeSample()+gestureMix()+airMix();
 for(int j=3;j<15;j++)if(pos[j]<lengths[j])v+=samples[j][pos[j]++]*fxScale[j-3]/256;
 loop(m,PARTS)if(cursor[m]<13200)v+=foley[m][cursor[m]++];
 loop(m,2)if(tellCursor[m]<6400)v+=tellWave[m][tellCursor[m]++];
 loop(m,3)if(beatCursor[m]<6500)v+=resonance[m][beatCursor[m]++];
 if(knockPos<TAP_LENGTH)v+=knocks[knockId][knockPos++];
 v=spaceSample(v);
 int peak=abs(v);
 int target=peak>6000?697:1024;
 if(duck>target)duck=max(target,duck-13);else if((i&15)==0&&duck<1024)duck++;
 int val=(musicSum*duck/1024*4+v*5)*volume/48;
 val=lineMix(val);
 if(abs(val)>24576){int excess=abs(val)-24576;val=(val<0?-1:1)*(24576+excess*7800/(excess+7800));}
 aperture=clamp(aperture+(silence?-2:4),0,4096);
 out[i]=clamp(val,-32700,32700)*aperture/4096;}
 SDL_AtomicSet(&speakingJaw,(voiceLine+1)*4096+min(240,voiceAt/400));
}
void fx(int n){if(dev){SDL_LockAudioDevice(dev);playEffect(n);SDL_UnlockAudioDevice(dev);}}
void music(int n){if(dev){SDL_LockAudioDevice(dev);scoreTo(n,14500);SDL_UnlockAudioDevice(dev);}}
void audio(){temper();prepareFalls();makeKnocks();loadLines();prepareHits();prepareFoley();prepareGestures();prepareAir();
 char name[64];loop(i,16){if(i==15)strcpy(name,"tarab3.pcm");else sprintf(name,i<3?"tarab%d.pcm":"fx%d.pcm",i<3?i:i-3);
 FILE*f=fopen(name,"rb");if(!f) return; fseek(f,0,2);int l=ftell(f);rewind(f);samples[i]=malloc(l);fread(samples[i],1,l,f);fclose(f);lengths[i]=pos[i]=l/2;pos[i]=(i<3||i==15)?0:pos[i];}
 scoreInit();if(!scoreReady()){fprintf(stderr,"Incomplete Tarab score\n");return;}
 SDL_AudioSpec spec={.freq=24000,.format=AUDIO_S16,.channels=1,.samples=512,.callback=mix};
 dev=SDL_OpenAudioDevice(NULL,0,&spec,NULL,0);printf("audio %u %s\n",dev,dev?"ok":SDL_GetError());music(0);SDL_PauseAudioDevice(dev,0);
}
enum{LEFT=1,RIGHT=2,UP=4,DOWN=8,A=16,B=32,X=64,Y=128,L=256,R=512,START=1024,SEL=2048,RT=4096};
SDL_GameController*pad;
static float stickX,stickY;
static void readStick(int x,int y){
 float radius=sqrtf((float)x*x+(float)y*y);
 float scale=clamp((radius-6700.f)/23400.f,0.f,1.f)/max(1.f,radius);
 stickX=x*scale;stickY=-y*scale;
}
int controls(){
 stickX=stickY=0;
 const Uint8*k=SDL_GetKeyboardState(NULL);
 int keys[]={SDL_SCANCODE_LEFT,SDL_SCANCODE_RIGHT,SDL_SCANCODE_UP,SDL_SCANCODE_DOWN,SDL_SCANCODE_Z,SDL_SCANCODE_X,SDL_SCANCODE_A,SDL_SCANCODE_S,SDL_SCANCODE_Q,SDL_SCANCODE_W,SDL_SCANCODE_RETURN,SDL_SCANCODE_ESCAPE};
 int map[]={13,14,11,12,1,0,3,2,9,10,6,4};int bits=0;
 loop(i,12)if(k[keys[i]]||(pad&&SDL_GameControllerGetButton(pad,map[i])))bits|=1<<i;
 if(pad&&SDL_GameControllerGetAxis(pad,SDL_CONTROLLER_AXIS_TRIGGERRIGHT)>16000)bits|=RT;
 if(pad){
 if(SDL_GameControllerGetAxis(pad,SDL_CONTROLLER_AXIS_TRIGGERLEFT)>16000)bits|=8192;
 if(!(bits&15))readStick(SDL_GameControllerGetAxis(pad,0),SDL_GameControllerGetAxis(pad,1));
 int v=SDL_GameControllerGetAxis(pad,0);if(v<-14000)bits|=LEFT;if(v>14000)bits|=RIGHT; v=SDL_GameControllerGetAxis(pad,1);if(v< -14000)bits|=UP;if(v>14000)bits|=DOWN;}
 return bits;
}
