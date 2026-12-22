// Fast director review. Navigate with the same scripted buttons and save
// only the selected frames. The regular journey test renders every tick.
static int districts(SDL_Window*w){
 run=fresh;titleScreen();old=0;int visits=0;
 for(int tick=0;tick<12000&&state!=ENDING;tick++){
  update(trialInput());score();int shot=0;
  if(state==EXPLORE&&age==4)shot=1;
  if(state==EXPLORE&&pathTicks==35)shot=2;
  if(state==GATE&&pathTicks==60)shot=4;
  if(state==FREE&&(age==42||age==88||age==180))shot=age/2;
  if(state==FREE&&age==300)shot=91;
  if(state==FREE&&age==495)shot=92;
  if(state==FREE&&age==559)shot=93;
  if(state==TRAIL&&cutting==34)shot=95;
  if(state==TRAIL&&cutting==5)shot=97;
  if(state==TRAIL&&cutting==10)shot=89;
  if(state==FREE&&age==567)shot=98;
  if(state==FREE&&age==125)shot=99;
  if(state==FINALE&&ch==0&&age==95&&fallen==1)shot=96;
  if(state==TRAIL&&silkCount==1&&signalTime==26)shot=94;
  if(state==PLAY&&curse&&magicType>=3&&curse==25)shot=10+magicType;
  if(state==PLAY&&age==51){shot=3;visits|=1<<ch;}
  if(state==FINALE&&age==firstBind()&&fallen==1)shot=5;
  if(state==TITLE&&age==1)shot=6;
  if(state==RAIN&&riverRide==46)shot=1;
  if(state==TRAIL&&age==43)shot=7;
  if(state==EXPLORE&&pathAction&&pathTime==21)shot=8;
  if(shot){if(state==FREE&&age>60)memset(sparks,0,sizeof sparks);render();capture(6000+ch*100+shot);SDL_GL_SwapWindow(w);}
 }
 printf("Views %x, final chapter %d, GL %x\n",visits,run.chapter,glGetError());
 if(visits!=127||state!=ENDING)return 8;
 titleScreen();old=0;update(R);update(0);render();capture(7010);
 selection=0;update(A);update(0);update(START);render();capture(7011);
 update(0);update(A);update(0);
 for(int i=0;i<2400&&(state==PLAY||state==FINALE);i++)update(trialInput());
 if(state!=CLEAR)return 9;
 render();capture(7012);
 // Capture the fitted glove, then the resting and expressive faces
 // from the same camera. Drive the gallery with real button edges.
 titleScreen();old=0;update(X);update(0);
 if(state!=STUDY||portrait)return 10;
 for(int j=0;j<4;j++){
  studyAngle=(float[]){-2.08f,-.32f,1.57f,2.74f}[j];
  render();capture(7020+j);SDL_GL_SwapWindow(w);
 }
 loop(m,2){
  update(Y);update(0);
  if(portrait!=m+1)return 11;
  studyAngle=.37f;
  for(int j=0;j<23;j++){
   update(j==1?A:0);render();
   if(j==0||j==22)capture(7030+m*2+(j==22));
   SDL_GL_SwapWindow(w);
  }
 }
 GLint status=glGetError();if(status)return 12;puts("PASS grip orbit and both expressions");return 0;
}
static int inspectSteel(SDL_Window*w){
 run=fresh;titleScreen();old=0;
 update(X);update(0);update(DOWN);
 if(armory||state!=STUDY)return 81;
 for(int j=0;j<8;j++){
  if(armory!=j)return 82;
  for(int i=0;i<3;i++){
   if(i==0||j==0||j==7){render();capture(100+3*j+i);SDL_GL_SwapWindow(w);}
   update(0);update(A);
  }
  update(0);update(RIGHT);
 }
 update(0);update(B);
 if(armory!=-1||state!=STUDY||memcmp(&run,&fresh,sizeof run))return 83;
 render();capture(140);SDL_GL_SwapWindow(w);
 for(int c=0;c<7;c++){
  watchCut(c);
  while(state==FINALE){
   if(age==firstBind()||age==cuts[c].hit||age==cuts[c].hit+28){
    render();capture(200+c*3+(age==firstBind()?0:age==cuts[c].hit?1:2));SDL_GL_SwapWindow(w);
   }else{num=0;arrange();}
   update(0);
  }
 }
 GLint fault=glGetError();printf("PASS armoury 8 swords, 3 views, gallery exit, unchanged progress. GL=%x\n",fault);
 return !!fault;
}
