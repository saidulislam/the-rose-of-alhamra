static int demo(){
 SDL_PauseAudioDevice(dev,1);
 static unsigned char pixels[2560*1440*4];
 FILE *f=fopen("/dev/fd/3","wb"),*out=fopen("angle.pcm","wb");short pcm[400];
 for(shot=0;shot<10;shot++){
  freshBattle(shot<7?shot:shot==8?2:6);assist=calm=0;magicWait=2000;
  count=alive=1;hero.p=v(0,0,1.25f);hero.ang=0;
  mob[1].p=v(0,0,-.45f);mob[1].ang=PI;mob[1].delay=6;mob[1].hp=mob[1].maxhp=600;
  if(shot>=7){hero.p=v(0,0,4);mob[1].delay=999;mob[1].p=v(0,0,-5);}
  camYaw=1.22f;centre=zero;range=4.6f;
  for(shotframe=0;shotframe<150;shotframe++){
   int k=shot<7?control(2,0):0;update(k);score();
   if(lockedSteel.id==1&&frame==lockedSteel.begin)printf("BIND %d %d\n",shot,shotframe);
   render();mix(NULL,(Uint8*)pcm,800);fwrite(pcm,1,800,out);
   glBindFramebuffer(GL_FRAMEBUFFER,metalFbo);glReadPixels(0,0,2560,1440,GL_RGBA,GL_UNSIGNED_BYTE,pixels);glBindFramebuffer(GL_FRAMEBUFFER,0);
   assert(fwrite(pixels,1,sizeof pixels,f)==sizeof pixels);
  }
 }
 fclose(f);fclose(out);printf("GL %x\n",glGetError());return 0;
}
