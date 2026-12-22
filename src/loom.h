// Tileable damask, braid, stamped hide and hammered gold. The four channels
// are independent masks sampled by the actor program, never by the scenery.
static void makeLoom(void){
 static unsigned char cloth[256][256][4];
 unsigned seed=70;
 for(int j=0;j<256;j++)for(int i=0;i<256;i++){
  float x=(i+.5f)/256.f,y=(j+.5f)/256.f;
  seed=seed*1664525u+1013904223u;
  float noise=(float)(seed>>8)/16777216.f-.5f;
  float xx=x-.5f,yy=y-.5f;
  float u=fabsf(xx),w=fabsf(yy),a=max(u,w),b=min(u,w);
  if(a+b>.5f){a=.5f-min(u,w);b=.5f-max(u,w);}
  float r=sqrtf(a*a+b*b),angle=atan2f(b,a);
  float petal=cosf(angle*8),stem=sin(12.56637f*a);
  float arch=fabsf(b-.095f*stem*stem);
  float eight=fabsf(max(a,.707106f*(a+b))-.223f);
  float rim=1-ease(fabsf(r-.123f-.034f*petal),.003,.013);
  float lily=1-ease(arch,.001,.013);
  float bud=1-ease(fabsf(r-.055f),.004,.016);
  float weft=.35f*sinf(76*TAU*x)+.43f*sinf(63*TAU*y)+.18f*sinf((x-y)*87*TAU);
  float lace=1-ease(eight,.002,.009);
  float satin=(.46f+.12f*sinf(TAU*(x+2*y)+.3f*petal)+.12f*lily+.24f*rim+.09f*weft+.08f*noise);
  float thread=(.58f*rim+.33f*lace+.42f*bud+.21f*lily)*(.88f+.14f*weft);
  float seam=1-ease(fabsf(a+b-.483f),.002,.012);
  float hide=.56f-.14f*lace-.18f*seam+.08f*rim-.09f*bud+.24f*noise+.042f*sinf(13*TAU*x+sin(y*31));
  float scales=.56f+.22f*cosf(TAU*(x*6+2*y))+.19f*noise+.07f*weft;
  float channels[]={satin,thread,hide,scales};
  loop(k,4)cloth[j][i][k]=(unsigned char)clamp(channels[k]*255,0,255);
 }
 glActiveTexture(GL_TEXTURE2);texture(256,256,cloth,GL_RGBA,1);
 glUniform1i(glGetUniformLocation(shader,"loom"),2);
 glActiveTexture(GL_TEXTURE0);
}
