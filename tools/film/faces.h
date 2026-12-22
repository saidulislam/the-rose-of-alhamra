static int demo(){
 SDL_PauseAudioDevice(dev,1);
 static unsigned char pixels[2560*1440*4];
 FILE*f=fopen("/dev/fd/3","wb");
 run=fresh;titleScreen();frame=old=0;update(X);update(0);
 for(int n=0;n<240*11;n++){
 int j=n/240,q=n%240;
 if(!q){
 if(j<9){update(j<2?Y:X);update(0);}
 else{update(B);update(0);update(X);update(0);update(Y);update(0);}
 age=71;}
 float u=q/240.f;
 wide=j>=9?2:0;
 studyAngle=j==0?.95f-.77f*u:j==1?-.86f+.75f*u:j==9?-1.25f+.92f*u:j==10?.94f-.84f*u:(j%2?1:-1)*(.925f-1.135f*u);
 update(0);
 attention=posture=settleHands=(j==1?.55f:j==0?.37f:.41f)*ease(u,.18,.87);
 if(j==9)guardPhase=ease(u,.1,.93);
 if(j==10)guardPhase=1+ease(u,.1,.93);
 score();render();
 if(!q)printf("j %d portrait %d ch %d\n",j,portrait,ch);
 glBindFramebuffer(GL_FRAMEBUFFER,metalFbo);glReadPixels(0,0,2560,1440,GL_RGBA,GL_UNSIGNED_BYTE,pixels);glBindFramebuffer(GL_FRAMEBUFFER,0);
 assert(fwrite(pixels,1,sizeof pixels,f)==sizeof pixels);
 }
 fclose(f);printf("GL %x\n",glGetError());return 0;
}
