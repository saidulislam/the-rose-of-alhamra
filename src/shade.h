// Shade the sampled dye, metal and stitching in linear combinations
// of the existing display colours. castLight carries the impact flash,
// height and distance compensation, world sun and local visibility.
// The two half-vectors below pair the camera with a warm high key
// and cool strip reflection. Multiplications keep fixed exponents cheap.
// A compact key plus sky and a warm strip for combat. Bypass the
// portrait shadow sampler, retain the per-pixel normal and metal response.
#define HILAL_LIGHT "if(FIELD==1&&dot(skinN,skinN)>.08){" \
"vec3 q=normalize(skinN);" \
"float facing=clamp(abs(q.z),0.,1.);" \
"float outer=1.-facing;" \
"float light=dot(q,vec3(-.699,.568,.433));" \
"float sky=max(0.,dot(q,vec3(.764,.627,-.155)));" \
"float key=clamp(.86*light+.228+.133*castLight.z,0.,1.)*castLight.w;" \
"float spec=max(0.,dot(q,vec3(-.413,.336,.847)));spec*=spec;spec*=spec;spec*=spec;" \
"float gold=smoothstep(.047,.185,c.g-c.b)*smoothstep(.32,.71,c.r);" \
"gold*=smoothstep(.605,.77,c.g/max(.001,c.r));float metal=max(step(.937,color.a)*step(color.a,.943),gold);" \
"vec3 ambient=vec3(.227,.261,.356)+.135*facing+.09*edgeTint+vec3(.085,.051,.027)*max(0.,-q.y);" \
"vec3 cloth=ambient+vec3(1.14,.998,.79)*key+vec3(.247,.396,.649)*sky*sky;" \
"vec3 specular=mix(vec3(.693,.81,1.),vec3(1.,.72,.38),gold);" \
"float dull=.033+.046*step(.926,color.a)*step(color.a,.943);" \
"vec3 lit=c.rgb*cloth+specular*(dull+.62*metal*spec*spec)*spec*castLight.w;" \
"float strip=max(0.,dot(q,vec3(.76,.46,.455)));strip*=strip;strip*=strip;" \
"float thread=step(.926,color.a)*step(color.a,.941);float glove=step(.915,color.a)*step(color.a,.923);" \
"lit+=strip*strip*(metal*vec3(.19,.266,.32)+thread*vec3(.056,.072,.104)+glove*vec3(.107,.069,.032));" \
"float edge=outer*outer;float warm=max(0.,-.81*q.x+.29*q.y);" \
"lit+=edge*(vec3(.40,.243,.112)*warm+(vec3(.11,.215,.32)+edgeTint)*sky)*(.62+.38*castLight.w);" \
"lit*=mix(.69,1.,min(castLight.y,1.))*(.70+.30*castLight.w);" \
"lit+=vec3(1.,.64,.27)*castLight.x;" \
"c.rgb=lit/(1.+max(vec3(0.),lit-.74)*.865);}" \
"if(mode==0 && FIELD==0 && SCENERY==0 && dot(skinN,skinN)>.08){" \
"vec3 q=normalize(skinN);" \
"float mid=floor(color.a*255.+.5);" \
"float scales=1.-step(.5,abs(mid-240.));" \
"float gold=smoothstep(.045,.174,c.g-c.b)*smoothstep(.315,.65,c.r);" \
"gold*=smoothstep(.605,.77,c.g/max(.001,c.r));float metal=max(scales,gold);" \
"float silk=1.-step(1.1,abs(mid-238.));" \
"float weave=1.-step(.5,abs(mid-242.));" \
"float facing=clamp(abs(q.z),0.,1.);" \
"float edge=1.-facing;" \
"float key=dot(q,vec3(-.699,.568,.433));" \
"float direct=clamp(key*.96+.12+castLight.z*.194,0.,1.)*castLight.w;" \
"float sky=max(0.,dot(q,vec3(.764,.627,-.155)));" \
"float back=max(0.,dot(q,vec3(.82,.322,-.471)));" \
"vec3 E=edgeTint;" \
"vec3 ambient=vec3(.212,.241,.335)+vec3(.137,.144,.154)*facing+vec3(.154,.071,.042)*max(-q.y,0.);" \
"vec3 irradiance=ambient+vec3(1.156,.98,.758)*direct+vec3(.265,.442,.675)*sky*sky;" \
"vec3 base=c.rgb*irradiance;" \
"float spec=max(0.,dot(q,vec3(-.413,.336,.847)));" \
"spec*=spec;spec*=spec;spec*=spec;" \
"float polish=spec*spec;polish*=polish;" \
"float strip=max(0.,dot(q,vec3(.61,.566,.55)));strip*=strip;strip*=strip;strip*=strip;" \
"vec3 alloy=mix(vec3(.65,.819,1.),vec3(1.,.676,.269),gold);" \
"vec3 reflectance=vec3(1.,.824,.59)*(.017*spec+.041*polish*castLight.w);" \
"float crest=clamp((c.g-.084)*2.54,.043,1.);" \
"reflectance+=metal*alloy*crest*(.83*polish*castLight.w+.305*strip*strip+vec3(.19,.29,.43)*sky*sky);" \
"reflectance+=silk*vec3(.079,.054,.071)*(spec+.70*strip);" \
"reflectance+=weave*spec*vec3(.103,.062,.034)*(.35+.71*c.r);" \
"float grazing=edge*edge;" \
"vec3 rim=vec3(.211,.401,.752)*sky*sky*(.153+.677*grazing);" \
"rim+=(vec3(.767,.464,.192)+.952*E)*max(0.,-.77*q.x+.23*q.y)*grazing;" \
"rim+=E*back*back*(.44+1.04*edge);" \
"float visibility=(.735+.265*castLight.y)*(.65+.35*castLight.w);" \
"vec3 lit=(base+reflectance+(rim*(.53+.27*crest+.32*metal)))*visibility;" \
"lit+=vec3(1.,.64,.27)*castLight.x;" \
"c.rgb=lit/(1.+max(vec3(0.),lit-.74)*.865);" \
"}"
// A shared atlas of the active figures from the sun's point of view.
// Queue already-skinned geometry exactly once, then reuse the same VBO
// for the light and camera passes. An ES2 colour target encodes depth.
#define SHADOW_COORDS "uniform vec4 origin;varying highp vec3 lightUV; vec3 sunSpace(vec3 p){vec3 d=p-origin.xyz;return vec3(dot(d,vec3(.707107,0.,.707107))*origin.w,dot(d,vec3(-.5,.707107,.5))*origin.w,dot(d,vec3(-.5,-.707107,.5))*.286);}"
#define RECEIVE "uniform sampler2D shadowMap;uniform highp float offset;varying highp vec3 lightUV;" \
"float tap(highp vec2 q){highp vec2 t=texture2D(shadowMap,q).rg;return smoothstep(.00063,.00175,lightUV.z-dot(t,vec2(1.,.00392157)));}"
#define SHADE "if((mode==0||mode==-1)&&SCENERY==0&&FIELD==0&&offset>0.&&abs(lightUV.x-.5)<.498&&abs(lightUV.y-.5)<.498){" \
"highp vec2 a=vec2(offset,.42*offset),b=vec2(-a.y,a.x);" \
"float occ=.25*(tap(lightUV.xy+a)+tap(lightUV.xy-a)+tap(lightUV.xy+b)+tap(lightUV.xy-b));" \
"c.rgb*=mix(vec3(1.),mode==-1?vec3(.82,.79,.78):vec3(.54,.61,.74),occ);}"
enum{SHADOW_SIZE=768,POOL=300000};
typedef struct{int first,n,mode;GLuint tex;float expression[4],marks[4],gaze[2];} Batch;
static Batch batches[48];
// Cache the per-face state on submission. A flush can replay another face.
static float lastFeatures[8],lastGaze[2];
static void feature4(GLint dest,float x,float y,float z,float w){
 float *a=lastFeatures+(dest==expr?0:4);
 a[0]=x;a[1]=y;a[2]=z;a[3]=w;
 glUniform4fv(dest,1,a);
}
static void feature2(GLint dest,float x,float y){
 lastGaze[0]=x;lastGaze[1]=y;glUniform2fv(dest,1,lastGaze);
}
static GLuint shadowProgram,shadowColor,shadowFbo;
static int recording,used,nBatches;
static Vertex skinned[POOL];
static GLint originLoc[2],offsetLoc[2],headLoc,handLoc,chestLoc;
static void seal(V origin,float span);
static void drawBatches(void){
 for(int j=0;j<nBatches;j++){
  Batch *b=batches+j;
  bindMode(b->mode);if(b->tex)glBindTexture(GL_TEXTURE_2D,b->tex);
  if(b->mode==-1){
   glUniform4fv(expr,1,b->expression);glUniform4fv(marks,1,b->marks);glUniform2fv(gazeLoc,1,b->gaze);
  }
  glDrawArrays(GL_TRIANGLES,b->first,b->n);
 }
 nBatches=used=0;
}
static int queueSkin(int mode,GLuint tex){
 if(!recording)return 0;
 if(testing&&used+num>peak)peak=used+num;
 if(used+num>POOL||nBatches==48){
  recording=0;
  glBufferData(GL_ARRAY_BUFFER,used*sizeof(Vertex),skinned,GL_STREAM_DRAW);
  drawBatches();return 0;
 }
 Batch *b=&batches[nBatches++];
 b->first=used;b->n=num;b->mode=mode;b->tex=tex;
 if(mode==-1){
  memcpy(b->expression,lastFeatures,sizeof b->expression);
  memcpy(b->marks,lastFeatures+4,sizeof b->marks);
  memcpy(b->gaze,lastGaze,sizeof b->gaze);
 }
 memcpy(skinned+used,data,sizeof(Vertex)*num);used+=num;num=0;
 return 1;
}
static void shadeSetup(void){
 shadowProgram=glCreateProgram();
 glAttachShader(shadowProgram,compile(GL_VERTEX_SHADER,"attribute vec3 p;" SHADOW_COORDS "void main(){gl_Position=vec4(sunSpace(p),1.);}"));
 glAttachShader(shadowProgram,compile(GL_FRAGMENT_SHADER,"precision highp float;void main(){float z=gl_FragCoord.z*255.;gl_FragColor=vec4(floor(z)/255.,fract(z),0.,1.);}"));
 glBindAttribLocation(shadowProgram,0,"p");glLinkProgram(shadowProgram);
 GLint ok;glGetProgramiv(shadowProgram,GL_LINK_STATUS,&ok);if(!ok)return;
 glActiveTexture(GL_TEXTURE4);
 shadowColor=texture(SHADOW_SIZE,SHADOW_SIZE,NULL,GL_RGBA,0);
 GLuint depth;glGenRenderbuffers(1,&depth);glBindRenderbuffer(GL_RENDERBUFFER,depth);
 glRenderbufferStorage(GL_RENDERBUFFER,GL_DEPTH_COMPONENT16,SHADOW_SIZE,SHADOW_SIZE);
 glGenFramebuffers(1,&shadowFbo);glBindFramebuffer(GL_FRAMEBUFFER,shadowFbo);
 glFramebufferTexture2D(GL_FRAMEBUFFER,GL_COLOR_ATTACHMENT0,GL_TEXTURE_2D,shadowColor,0);
 glFramebufferRenderbuffer(GL_FRAMEBUFFER,GL_DEPTH_ATTACHMENT,GL_RENDERBUFFER,depth);
 if(glCheckFramebufferStatus(GL_FRAMEBUFFER)!=GL_FRAMEBUFFER_COMPLETE)shadowFbo=0;
 glBindFramebuffer(GL_FRAMEBUFFER,0);glActiveTexture(GL_TEXTURE0);
 loop(i,2){
  bindMode(i-1);
  glUniform1i(glGetUniformLocation(shader,"shadowMap"),4);
  offsetLoc[i]=glGetUniformLocation(shader,"offset");
  originLoc[i]=glGetUniformLocation(shader,"origin");
  if(i){
   headLoc=glGetUniformLocation(shader,"heads[0]");
   handLoc=glGetUniformLocation(shader,"wrists[0]");
   chestLoc=glGetUniformLocation(shader,"ribs[0]");
  }
 }
}
static void seal(V origin,float span){
 if(!recording)return;
 recording=0;
 if(!used)return;
 GLint viewport[4],target;
 glGetIntegerv(GL_VIEWPORT,viewport);glGetIntegerv(GL_FRAMEBUFFER_BINDING,&target);
 glBindFramebuffer(GL_FRAMEBUFFER,shadowFbo);glViewport(0,0,SHADOW_SIZE,SHADOW_SIZE);
 glClearColor(1,1,1,1);glClear(GL_DEPTH_BUFFER_BIT|GL_COLOR_BUFFER_BIT);glClearColor(0,0,0,1);
 glUseProgram(shadowProgram);shader=shadowProgram;
 glUniform4f(glGetUniformLocation(shader,"origin"),origin.x,origin.y,origin.z,1/span);
 glBufferData(GL_ARRAY_BUFFER,used*sizeof(Vertex),skinned,GL_STREAM_DRAW);
 glDrawArrays(GL_TRIANGLES,0,used);
 glBindFramebuffer(GL_FRAMEBUFFER,target);glViewport(viewport[0],viewport[1],viewport[2],viewport[3]);
 loop(i,2){
  bindMode(i-1);
  glUniform4f(originLoc[i],origin.x,origin.y,origin.z,1/span);
  glUniform1f(offsetLoc[i],.86f/SHADOW_SIZE);
 }
 drawBatches();
 loop(i,2){bindMode(i-1);glUniform1f(offsetLoc[i],0);}
}
