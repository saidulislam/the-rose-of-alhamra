// Render fine inlay at twice the display resolution while examining a sword.
// On devices without room for this attachment draw to the main target.
static GLuint metalFbo,metalColor,metalDepth;
static int highRes(void){
 static int init;
 if(init)return metalFbo!=0;
 init=1;GLint size=0;glGetIntegerv(GL_MAX_RENDERBUFFER_SIZE,&size);
 if(size<2560)return 0;
 glGenFramebuffers(1,&metalFbo);glBindFramebuffer(GL_FRAMEBUFFER,metalFbo);
 metalColor=texture(2560,1440,NULL,GL_RGBA,0);
 glFramebufferTexture2D(GL_FRAMEBUFFER,GL_COLOR_ATTACHMENT0,GL_TEXTURE_2D,metalColor,0);
 glGenRenderbuffers(1,&metalDepth);glBindRenderbuffer(GL_RENDERBUFFER,metalDepth);
 glRenderbufferStorage(GL_RENDERBUFFER,GL_DEPTH_COMPONENT16,2560,1440);
 glFramebufferRenderbuffer(GL_FRAMEBUFFER,GL_DEPTH_ATTACHMENT,GL_RENDERBUFFER,metalDepth);
 int ok=glCheckFramebufferStatus(GL_FRAMEBUFFER)==GL_FRAMEBUFFER_COMPLETE;
 glBindFramebuffer(GL_FRAMEBUFFER,0);
 if(!ok){
  glDeleteRenderbuffers(1,&metalDepth);glDeleteFramebuffers(1,&metalFbo);
  glDeleteTextures(1,&metalColor);metalFbo=0;
 }
 return ok;
}
