// Intercut dialogue has no intervening geometry. Keep the two actors
// and their hand gestures at panel resolution and focus the court
// separately. All shots with playable depth retain the normal depth buffer.
static GLuint lensTarget[2],lensColor[2],lensDepth;
static int focusCourt(void){
 static int initialized=0;
 if(!initialized){
  initialized=1;
  glGenFramebuffers(2,lensTarget);glGenRenderbuffers(1,&lensDepth);
  glBindRenderbuffer(GL_RENDERBUFFER,lensDepth);
  glRenderbufferStorage(GL_RENDERBUFFER,GL_DEPTH_COMPONENT16,640,360);
  loop(i,2){
   glBindFramebuffer(GL_FRAMEBUFFER,lensTarget[i]);
   lensColor[i]=texture(640>>i,360>>i,NULL,GL_RGBA,0);
   glFramebufferTexture2D(GL_FRAMEBUFFER,GL_COLOR_ATTACHMENT0,GL_TEXTURE_2D,lensColor[i],0);
   if(!i)glFramebufferRenderbuffer(GL_FRAMEBUFFER,GL_DEPTH_ATTACHMENT,GL_RENDERBUFFER,lensDepth);
   if(!lensTarget[i]||!lensColor[i]||!lensDepth||glCheckFramebufferStatus(GL_FRAMEBUFFER)!=GL_FRAMEBUFFER_COMPLETE){
    glBindFramebuffer(GL_FRAMEBUFFER,0);glDeleteTextures(2,lensColor);
    glDeleteFramebuffers(2,lensTarget);glDeleteRenderbuffers(1,&lensDepth);
    lensTarget[0]=0;return 0;
   }
  }
 }
 if(!lensTarget[0])return 0;
 glBindFramebuffer(GL_FRAMEBUFFER,lensTarget[0]);glViewport(0,0,640,360);
 glClear(GL_DEPTH_BUFFER_BIT|GL_COLOR_BUFFER_BIT);
 return 1;
}
static void releaseCourt(void){
 glDisable(GL_BLEND);glDisable(GL_DEPTH_TEST);
 glBindFramebuffer(GL_FRAMEBUFFER,lensTarget[1]);glViewport(0,0,320,180);
 rect(0,0,960,540,WHITE,1,0,1,1,-1);flush(7,lensColor[0]);
 glBindFramebuffer(GL_FRAMEBUFFER,0);glViewport(0,0,1280,720);
 rect(0,0,960,540,WHITE,255,0,1,1,-1);flush(3,lensColor[1]);
 glDepthMask(1);
}
