// A reduced mirrored pass for the shallow paving. Use the same solved joints
// as the visible actors. Ripples in the pool integrate the soft silhouettes.
static GLuint wetBuffer;
static void reflectDuel(void){
 static int tried;
 if(!tried){
  tried=1;
  GLuint depth;
  glGenFramebuffers(1,&wetBuffer);
  glBindFramebuffer(GL_FRAMEBUFFER,wetBuffer);
  wetImage=texture(320,180,NULL,GL_RGBA,0);
  glFramebufferTexture2D(GL_FRAMEBUFFER,GL_COLOR_ATTACHMENT0,GL_TEXTURE_2D,wetImage,0);
  glGenRenderbuffers(1,&depth);glBindRenderbuffer(GL_RENDERBUFFER,depth);
  glRenderbufferStorage(GL_RENDERBUFFER,GL_DEPTH_COMPONENT16,320,180);
  glFramebufferRenderbuffer(GL_FRAMEBUFFER,GL_DEPTH_ATTACHMENT,GL_RENDERBUFFER,depth);
  if(!wetImage||glCheckFramebufferStatus(GL_FRAMEBUFFER)!=GL_FRAMEBUFFER_COMPLETE)wetBuffer=0;
  glBindFramebuffer(GL_FRAMEBUFFER,0);
 }
 if(!wetBuffer)return;
 glBindFramebuffer(GL_FRAMEBUFFER,wetBuffer);glViewport(0,0,320,180);
 glClearColor(0,0,0,0);glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);glClearColor(0,0,0,1);
 glEnable(GL_DEPTH_TEST);
 int prior=cheap;cheap=0;
 loop(i,count+1){
  Figure*g=figure+i;if(!g->active)continue;
  int first=num;
  int color=i==0?0x1e2549:i==1?0x0a3331:i==2?0x674735:0x253143;
  V shoulder=rise(g->neck,-.092f);
  tube(rise(g->hip,-.22f),shoulder,.238f,.267f,color,7);
  tube(shoulder,rise(g->neck,.24f),.142f,.128f,0x201b26,7);
  loop(j,2){
   V foot=bootPos[i][j],knee=knees[i][j];
   tube(foot,knee,.078,.108,0x1d1720,7);
   tube(knee,along(g->hip,g->rt,j?.091:-.091),.103,.147,color,7);
   tube(foot,along(foot,bootDir[i][j],.166),.079,.065,0x241721,7);
   tube(along(shoulder,g->crossDir,j?.191:-.191),g->hand.hand,.102,.053,color,6);
  }
  if(!i)tube(shoulder,along(g->hip,g->chestDir,-.31),.128,.086,0x922338,6);
  rod(g->hand.hand,bladePoint(g->hand,1),.023,0xabcde7);
  if(folds[i].weight>0)floorMesh(i,first);
 }
 // Hanging lamps are reflected from the same three-dimensional positions.
 loop(j,12){
  V q=mul(dir((j+.5f)*TAU/12),8.66f);
  tube(rise(q,2.85),rise(q,3.43),.188,.135,0xffae40,6);
  V foot=mul(dir(j*TAU/12),9.3f);
  tube(foot,rise(foot,5.3f),.24,.22,0x21202e,6);
 }
 loop(i,num)data[i].p.y=.014f-data[i].p.y;
 flush(2,0);cheap=prior;
 // The court samples only colour. Discard the tile depth on Mali.
#ifdef __linux__
 typedef void (*Discard)(GLenum,GLsizei,const GLenum*);
 extern void (*eglGetProcAddress(const char *))(void);
 static Discard discard;static int checked;
 if(!checked){
  checked=1;
  if(strstr((const char*)glGetString(GL_EXTENSIONS),"GL_EXT_discard_framebuffer"))
   discard=(Discard)eglGetProcAddress("glDiscardFramebufferEXT");
 }
 if(discard){GLenum depth=GL_DEPTH_ATTACHMENT;discard(GL_FRAMEBUFFER,1,&depth);}
#endif
 glBindFramebuffer(GL_FRAMEBUFFER,0);glViewport(0,0,1280,720);
 glDisable(GL_DEPTH_TEST);wetReady=1;
}
