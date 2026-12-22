#include "tarab.h"
static int quietRiver;
// Called once after simulation. All state shared with mix() changes under
// one SDL device lock, including the music seek and the silence envelope.
static void soundScene(int desired,int chapter,int fighting,int cuttingTick,int rescueAge,int clear,int road,int level){
 if(!dev)return;
 static int cleared,lastAge=-1,lastCut;
 SDL_LockAudioDevice(dev);
 district=clamp(chapter,0,6);dueling=fighting;onRoad=road;
 roomLevel=((int[]){25,18,13,17,29,49,37})[district];
 rainMix=((int[]){0,0,135,181,80,0,0})[district];
 if(road&&district==2&&quietRiver)rainMix=18;
 airLevel=road?28:fighting?12:0;
 if(clear&&!cleared)gestureStart(2,SEAL,944+district*26,252);
 if(cuttingTick==22&&lastCut!=22)gestureStart(1,LINK,1010,344);
 if(rescueAge!=lastAge){
  if(rescueAge==0)gestureStart(2,BRAID,1024,256);
  if(rescueAge==40)gestureStart(2,CATCH,1024,256);
  if(rescueAge==112)gestureStart(2,EXHALE,1024,256);
 }
 cleared=clear;lastAge=rescueAge;lastCut=cuttingTick;
 // Let the last score drain while the chain falls. Take the room to
 // digital silence a few frames before the missing ninth toll.
 if(cuttingTick>=10||(rescueAge>=0&&rescueAge<112))desired=-1;
 silence=rescueAge>=79&&rescueAge<112;
 scoreTo(desired,level);
 SDL_UnlockAudioDevice(dev);
}
