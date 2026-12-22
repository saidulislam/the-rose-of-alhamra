// Reproduce portrait and combat frames through the normal animation paths.
static int inspectCast(SDL_Window* w){
 run=fresh;titleScreen();old=0;update(X);update(0);
 for(int k=1;k<=9;k++){
  update(k<=2?Y:X);update(0);
  if(state!=STUDY||portrait!=k)return 91;
  loop(j,5){
   wide=j==4?2:j==2;studyAngle=j==0?0:j==1?.62f:j==2?-.46f:j==4?-.81f:1.46f;
   for(int t=0;t<4;t++){update(0);render();SDL_GL_SwapWindow(w);}
   render();if(studioWeapon!=(k==2?-1:k>=3?1:0))return 93;capture(300+k*10+j);SDL_GL_SwapWindow(w);
  }
 }
 update(Y);update(0);if(portrait!=0)return 98;
 update(Y);update(0);update(DOWN);update(0);
 for(int j=0;j<3;j++){
  if(j)update(SEL);
  for(int t=0;t<27;t++)update(0);
  if(guardView!=j||wide!=2||portrait!=1)return 99;
  loop(i,2){
   studyAngle=i?(j==2?.83f:-.71f):(j==1?0:.10f);
   render();capture(610+2*j+i);SDL_GL_SwapWindow(w);
  }
 }
 printf("PASS grip views 3 guards, 2 angles each\n");
 update(B);update(0);
 if(state!=TITLE||memcmp(&run,&fresh,sizeof run))return 92;
 for(int c=0;c<7;c++){
  watchCut(c);
  while(state==FINALE){
   if(age==firstBind()||age==cuts[c].hit||age==cuts[c].hit+28){
    render();capture(200+c*3+(age==firstBind()?0:age==cuts[c].hit?1:2));SDL_GL_SwapWindow(w);
   }else{num=0;arrange();}
   update(0);
  }
 }
 printf("Max batch %d vertices\n",peak);
 printf("Max batch %d vertices\n",peak);
 GLint fault=glGetError();printf("PASS cast 9 portraits, 5 angles, 7 duels, unchanged progress. GL=%x\n",fault);
 return !!fault;
}

// Fixed practice fixtures. The only synthetic state is the initial duel
// setup and incoming cast. Buttons use the normal buffer and update loop.
static int inspectEmbers(SDL_Window*w){
 int seen=0;
 loop(i,5){
  run=fresh;run.chapter=3;run.mirror=run.rift=1;
  startFight();wave(maps[ch],1);old=0;focus=100;
  hero.p=v(0,0,1.3);mob[1].p=v(0,0,-1.3);mob[1].delay=90;
  centre=zero;range=6.3f;camYaw=1.04f;
  loop(j,56){
   if(j==10&&i==2){curse=30;magicType=1;rune=hero.p;castLength=45;}
   int key=j==10?((int[]){SEL,B|RIGHT,L,R,L|R})[i]:0;
   update(key);score();render();
   if(state!=PLAY)return 81;
   if(!i&&j>=10&&j<=49){
    int tick=49-j;
    if(leap!=tick||(altitude>.52f)!=(tick>=6&&tick<=33))return 82;
   }
   if((!i&&leap==20)||(i==1&&dash==7)||(i==2&&mirrorFlash==21)||
      (i==3&&riftFlash==19)||(i==4&&storm==21)){
    capture(9000+i);seen|=1<<i;
   }
   if(!i&&landTime==9){capture(9005);seen|=32;}
   SDL_GL_SwapWindow(w);
  }
 }
 int error=glGetError();
 printf("Ember mask %x / graphics error %d / jump, sidestep, Mirror, Rift, Storm, landing\n",seen,error);
 return error||seen!=63;
}
