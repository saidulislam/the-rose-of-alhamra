// Never create a window or swap a native surface. The GBM pbuffer
// initializes EGL. A private color attachment avoids slow pbuffers
// on CPU readback while preserving the panel dimensions.
static GLuint captureTarget;
static void captureInit(void){
 GLuint color,depth;
 glGenFramebuffers(1,&captureTarget);glBindFramebuffer(GL_FRAMEBUFFER,captureTarget);
 glGenTextures(1,&color);glBindTexture(GL_TEXTURE_2D,color);
 glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA,1280,720,0,GL_RGBA,GL_UNSIGNED_BYTE,NULL);
 glFramebufferTexture2D(GL_FRAMEBUFFER,GL_COLOR_ATTACHMENT0,GL_TEXTURE_2D,color,0);
 glGenRenderbuffers(1,&depth);glBindRenderbuffer(GL_RENDERBUFFER,depth);
 glRenderbufferStorage(GL_RENDERBUFFER,0x81A6,1280,720);
 glFramebufferRenderbuffer(GL_FRAMEBUFFER,GL_DEPTH_ATTACHMENT,GL_RENDERBUFFER,depth);
 if(glCheckFramebufferStatus(GL_FRAMEBUFFER)!=GL_FRAMEBUFFER_COMPLETE||glGetError())exit(23);
}
static void captureBind(GLenum kind,GLuint name){
 glBindFramebuffer(kind,name?name:captureTarget);
}
#define glBindFramebuffer captureBind
