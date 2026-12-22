// Reproducible arrangements. Inputs after the marks are set go through update().
static void setupFloor(int which){
 freshBattle(1);assist=0;calm=0;magicWait=2000;
 hero.p=v(0,0,1.8f);hero.ang=0;
 mob[1].p=v(0,0,-1.8f);mob[1].ang=PI;mob[1].delay=18;
 mob[2].ang=PI/2;mob[2].p=zero;
 if(which==2){hero.p.z=.91f;mob[1].p.z=-.82f;mob[1].delay=5;}
 if(which==3){mob[1].p=v(-4,0,-2);mob[1].delay=600;}
 strike(&mob[2],300,dir(0),GOLD);
 camYaw=1.23f;centre=zero;range=5;
}
static void crowded(int chapter){
 freshBattle(chapter); assist=calm=0;
 if(!chapter){
  mob[1].p=v(0,0,-.45f);mob[1].ang=PI;mob[1].delay=6;mob[1].hp=mob[1].maxhp=150;
  for(int j=2;j<=count;j++){mob[j].p=v(4,0,-3);mob[j].delay=250;}
  camYaw=1.22f;
 }
}
static void nearRail(void){
 freshBattle(4);assist=calm=0;magicWait=2000;
 hero.p=v(3.88f,0,0);hero.ang=PI*.5f;camYaw=.24f;
 mob[1].p=v(1.50f,0,-2.9f);mob[1].delay=600;
 for(int j=2;j<=count;j++){
  mob[j].p=v(5.37f,0,(j-2)*.78f);mob[j].ang=PI/2;
  mob[j].hp=0;mob[j].fall=1;alive--;
  ground[j]=(Ground){.time=70,.dead=1,.line=v(-1,0,0),.landed=1};
 }
 centre=hero.p;range=5;
}
static int demo(){
 SDL_PauseAudioDevice(dev,1);
 FILE *video=fopen("floor.rgba","wb"),*sound=fopen("floor.pcm","wb");
 static unsigned char pixels[1280*720*4];short pcm[800];
 int frames=0;
 int reelOnly=getenv("ALL_CUTS")!=NULL,stress=getenv("CROWD")!=NULL;
 for(int n=0;n<(stress?3:reelOnly?7:5);n++){
  int scene=stress?5+n:reelOnly?0:n==0?5:n;
  printf("MARK %d %d\n",n,frames);
  if(!scene){run=fresh;watchCut(reelOnly?n:0);}
  else if(scene>=5)crowded(scene==5?0:scene==6?6:2);
  else if(scene==4)nearRail();
  else setupFloor(scene);
  int was=0;
  for(int i=0;i<(stress?360:245);i++){
   int k=0;
   if(!scene&&age>=cuts[cut].end-2)break;
   if(scene==1||scene==3){
    if(i>=43&&!ground[0].time&&!was&&hero.p.z>.19f)k=RIGHT|UP;
    if(i>=43&&!ground[0].time&&!was)k=aimTo(v(0,0,-1));
    if(ground[0].time){was=1;if(scene==3&&ground[0].time==31)k=B;}
   }
   if(scene==2&&lowTarget()&&!hero.atk)k=A;
   if(scene>=5)k=control(2,0);
   if(scene==4){
    if(ground[0].time){was=1;if(ground[0].time==44)k=B;}
    if(!was&&i>=18)k=aimTo(v(1,0,0));
   }
   update(k);score();
   if(lockedSteel.id&&frame==lockedSteel.begin)printf("bind %d %d %d\n",scene,i,frame);
   if(stress)printf("RANGE %d %d %d %d %d %d %d\n",scene,i,state,alive,count,hero.hp,parries);
   int slowTime=(state==FINALE&&age>=cuts[cut].hit-5&&age<cuts[cut].hit+16)||(state==PLAY&&((lastLow&&guardExit>50)||defeatHold>30));
   if(i%20==0)printf("scene %d sample %d frame %d state %d hero %.2f %.2f foe %.2f %.2f ground %d %d hp %d %d\n",scene,i,frames,state,hero.p.x,hero.p.z,mob[1].p.x,mob[1].p.z,ground[0].time,ground[1].time,hero.hp,mob[1].hp);
   render();
   glReadPixels(0,0,1280,720,GL_RGBA,GL_UNSIGNED_BYTE,pixels);
   loop(s,1+slowTime){
    if(frames%2==0)assert(fwrite(pixels,1,sizeof pixels,video)==sizeof pixels);
    mix(NULL,(Uint8*)pcm,800);fwrite(pcm,1,800,sound);frames++;
   }
   if(state==LOST&&age>=25)break;
   if(state==CLEAR||(!stress&&i>=(scene==3?139:scene==4?136:scene==5?135:238)))break;
  }
 }
 reportFit();printf("GL %x frames %d\n",glGetError(),frames);
 fclose(video);fclose(sound);return 0;
}
