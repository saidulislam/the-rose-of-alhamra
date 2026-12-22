// Safe routes only. A continuous stone parapet separates the plaza from
// the stair, and the personal route unlocks the center. Side wings are
// solid on both faces, including after the checkpoint is restored.
static float crossZ(void){return ch==6?-5.32f:ch==0||ch==2?-4.73f:-3.77f;}
static float crossWidth(void){return ch==2?1.39f:ch==5?1.61f:ch==3?1.92f:1.48f;}
static float crossOpen(void){
 if(ch==0)return ease(pathTicks,0,40);
 if(ch==2)return ease(sluiceOpen,0,55);
 return pathChoice?ease(pathTicks,0,ch==6?9:15):0;
}
static void limitCrossing(V oldPosition){
 float z=crossZ(),width=crossWidth()-.29f;
 if(fabsf(hero.p.z-z)>=.46f)return;
 if(crossOpen()>=1){
  if(fabsf(hero.p.x)<=width)return;
  if(fabsf(oldPosition.z-z)<.46f){
   hero.p.x=clamp(hero.p.x,-width,width);return;
  }
 }
 hero.p.z=z+(oldPosition.z>=z?.461f:-.461f);
}
