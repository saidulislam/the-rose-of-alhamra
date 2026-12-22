
static int demo(){
 SDL_PauseAudioDevice(dev,1);
 static unsigned char pixels[1280*720*4];
 int frames=0;
 FILE *f=fopen(getenv("FILM")?getenv("FILM"):"/dev/null","wb");
 loop(n,7){
  freshBattle(n);assist=calm=0;magicWait=2000;
  count=alive=1;hero.p=v(0,0,1.25f);hero.ang=0;
  mob[1].p=v(0,0,-.45f);mob[1].ang=PI;mob[1].delay=6;mob[1].hp=mob[1].maxhp=600;
  camYaw=1.22f;centre=zero;range=4.6f;int mark=-1;
  for(int j=0;j<330;j++){
   int k=control(2,0);update(k);score();
   if(lockedSteel.id==1&&frame==lockedSteel.begin&&mark<0){mark=j;}
   render();
   if(getenv("FILM")&&!(j%2)){
    glReadPixels(0,0,1280,720,GL_RGBA,GL_UNSIGNED_BYTE,pixels);
    assert(fwrite(pixels,1,sizeof pixels,f)==sizeof pixels);
   }
   frames++;
   if((mark>=0&&j>=mark+56)||state!=PLAY)break;
  }
  printf("CAPTAIN %d bind %d end %d GL %x\n",n,mark,frames,glGetError());
 }
 fclose(f);reportFit();return 0;
}
