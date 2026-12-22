static int demo(){
 SDL_PauseAudioDevice(dev,1);
 if(!strcmp(getenv("SHOT"),"binds")) return binds();
 static unsigned char pixels[1280*720*4];
 FILE*f=fopen("/dev/fd/3","wb"), *out=fopen("story.pcm","wb");short pcm[400];
 unitTrials();motionTrials();
 for(int n=0;n<12000;n++){
 int k=trialInput();if(state==ENDING)break;
 update(k);score();render();
 printf("LOG %d %d %d %d %d %d %d %d %d %d\n",n,state,ch,age,hero.hp,landed,parries,state==FINALE?cuts[cut].hit:0,hero.atk,frame==lockedSteel.begin);
 mix(NULL,(Uint8*)pcm,800);fwrite(pcm,1,800,out);
 glReadPixels(0,0,1280,720,GL_RGBA,GL_UNSIGNED_BYTE,pixels);assert(fwrite(pixels,1,sizeof pixels,f)==sizeof pixels);
 }
 fclose(f);fclose(out);printf("GL %x\n",glGetError());return 0;
}
