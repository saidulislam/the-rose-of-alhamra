static int demo(){
 SDL_PauseAudioDevice(dev,1);
 FILE *video=fopen("floor.rgba","wb"),*sound=fopen("floor.pcm","wb");
 static unsigned char pixels[1280*720*4];short pcm[400];
 int frames=0,quick=getenv("PROBE")!=NULL;
 int spans[]={300,300,240,180,180,600,420,360,300,151,569};
 for(int n=0;n<6;n++){
  if(n==0){run=fresh;titleScreen();old=0;update(X);update(0);update(Y);update(0);assert(portrait==1);}
  if(n==1){update(Y);update(0);assert(portrait==2);}
  if(n==2){run=fresh;titleScreen();old=0;update(X);update(0);update(Y);update(0);assert(portrait==1);}
  if(n==3){for(int k=0;k<5&&portrait!=5;k++){update(X);update(0);}assert(portrait==5);}
  if(n==4){run=fresh;titleScreen();old=0;update(X);update(0);portrait=0;armory=-1;}
  if(n>=5&&n<=8){
    freshBattle(2);assist=calm=0;magicWait=2000;exposed=1000;
    hero.hp=hero.maxhp=240;mob[1].hp=mob[1].maxhp=740;
    if(n!=5){
     count=alive=1;hero.p=v(0,0,n==7?2.68f:1.25f);hero.ang=0;
     mob[1].p=v(0,0,-.45f);mob[1].ang=PI;mob[1].delay=6;
     camYaw=n==6?1.22f:n==7?-.99f:.53f;centre=zero;range=4.6f;
    }
  }
  if(n==9){run=fresh;watchCut(2);}
  if(n==10){run=fresh;titleScreen();frame=old=0;
   for(int u=0;u<8000&&state!=FREE;u++)update(trialInput());
   assert(state==FREE);}
  printf("MARK %d %d\n",n,frames);fflush(stdout);
  int start=frames;
  for(int i=0;frames-start<spans[n];i++){
   int k=n<5?(n<2&&(i==84||i==229)?A:0):n<=8?control(n==7?4:2,0):0;
   if(n==8&&i==24)k=SEL;
   update(k);score();
   if(n<5){wide=n>=2&&n<=3?1:0;studyAngle=n<2?-.42f+.86f*ease(i,0,300):n==4?1.33f+1.69f*ease(i,0,180):-.63f+1.16f*ease(i,0,spans[n]);}
   if(i%60==0)printf("C %d %d %d %d %d %d %d %d\n",n,i,state,age,hero.hp,mob[1].hp,parries,portrait);
   int slowTime=state==FINALE&&age>=cuts[cut].hit-5&&age<cuts[cut].hit+16;
   int sample=quick&&(i==60||i==120||(n==10&&(i==72||i==170||i==280||i==344||i==410||i==525))||(n==6&&i==51));
   if(!quick||sample)render();
   if((!quick&&(!(frames%2)||slowTime))||sample)glReadPixels(0,0,1280,720,GL_RGBA,GL_UNSIGNED_BYTE,pixels);
   loop(s,1+slowTime){
    if((quick&&sample&&!s)||(!quick&&frames%2==0))assert(fwrite(pixels,1,sizeof pixels,video)==sizeof pixels);
    mix(NULL,(Uint8*)pcm,800);if(!quick)fwrite(pcm,1,800,sound);frames++;
   }
  }
 }
 reportFit();printf("GL %x frames %d\n",glGetError(),frames);
 fclose(video);fclose(sound);return 0;
}
