

#include "base.h"
#include "sima.h"
#include "portrait.h"
#define SDL_USE_BUILTIN_OPENGL_DEFINITIONS
#include <SDL_opengles2.h>
#define PI 3.14159265f
#define TAU 6.2831853f
#define N 16
typedef struct{float x,y,z;} V;
#define v(a,b,c) ((V){a,b,c})
#define up v(0,1,0)
#define zero v(0,0,0)
static inline V add(V a,V b){return v(a.x+b.x,a.y+b.y,a.z+b.z);}
static inline V sub(V a,V b){return v(a.x-b.x,a.y-b.y,a.z-b.z);}
static inline V mul(V a,float f){return v(a.x*f,a.y*f,a.z*f);}
static inline float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
static inline V cross(V a,V b){return v(a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x);}
static inline float len(V a){return sqrtf(dot(a,a));}
static inline V unit(V a){float l=len(a);return l>.00001?mul(a,1/l):zero;}
static inline V along(V a,V b,float t){return add(a,mul(b,t));}
static inline V between(V a,V b,float t){return along(a,sub(b,a),t);}
static inline V rise(V a,float h){return along(a,up,h);}
static inline V dir(float a){return v(sinf(a),0,-cosf(a));}
static inline float yaw(V a){return atan2f(a.x,-a.z);}
static inline float wrap(float a){return atan2f(sinf(a),cosf(a));}
static inline float smooth(float t){t=clamp(t,0.f,1.f);return t*t*(3-2*t);}
static inline float ease(float f,float a,float b){return smooth((f-a)/(b-a));}
float randomf(){return (rand()%10001)/10000.f;}
V eye,right,top,view;float lens=1.85;
static GLint courtGrade[11];
GLint flashLoc[2],rimLoc[2];
GLuint programs[11],shader,buffer,sky[8],font,stone,brocade;
int expr,marks,matLoc,gazeLoc;int locs[11][6],*loc,frame,stage,testing,detail=1;
typedef struct{V p,n;Uint8 c[4];float u,t;} Vertex;
static Vertex primary[400000];static _Thread_local Vertex *data=primary;static _Thread_local int num;int peak;
static inline void put(V p,V n,int c,int a,float u,float t){
 if(num>=400000){puts("vertex overflow");exit(7);}
 data[num++]=(Vertex){p,n,{c>>16,c>>8,c,a},u,t};
}
// Compile the architecture path separately. No actor varyings or
// occlusion work are needed while drawing the court.
static int scenery,fieldPass;static GLint fieldFlash,fieldRim,fieldHead,fieldGrip,fieldChest;
static void bindMode(int mode){
 if(!mode&&scenery)mode=8;else if(!mode&&fieldPass)mode=9;
 GLuint wanted=programs[mode+1];loc=locs[mode+1];
 if(wanted!=shader){shader=wanted;glUseProgram(shader);}
}
GLuint compile(GLenum,const char*);
GLuint texture(int,int,void*,int,int);
#include "shade.h"
static int floorDraw=-1;
static void floorMesh(int,int);
void flush(int mode,GLuint tex){
 if(floorDraw>=0)floorMesh(floorDraw,0);
 if(!num)return;
 if(num>peak)peak=num;
 if(queueSkin(mode,tex))return;
 bindMode(mode);if(tex)glBindTexture(GL_TEXTURE_2D,tex);
 glBufferData(GL_ARRAY_BUFFER,num*sizeof(Vertex),data,GL_STREAM_DRAW);
 glDrawArrays(GL_TRIANGLES,0,num);num=0;
}
GLuint compile(GLenum type,const char*s){
 GLuint id=glCreateShader(type);glShaderSource(id,1,&s,0);glCompileShader(id);
 int ok;glGetShaderiv(id,GL_COMPILE_STATUS,&ok);if(!ok){char log[2048];glGetShaderInfoLog(id,2048,NULL,log);puts(log);exit(5);}return id;
}
GLuint texture(int w,int h,void*bytes,int format,int tile){
 GLuint t;glGenTextures(1,&t);glBindTexture(GL_TEXTURE_2D,t);
 glTexImage2D(GL_TEXTURE_2D,0,format,w,h,0,format,GL_UNSIGNED_BYTE,bytes);
 glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,tile?GL_LINEAR_MIPMAP_LINEAR:GL_LINEAR);
 glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);
 glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,tile?GL_REPEAT:GL_CLAMP_TO_EDGE);
 glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,tile?GL_REPEAT:GL_CLAMP_TO_EDGE);
 if(tile)glGenerateMipmap(GL_TEXTURE_2D);return t;
}
#include "foundry.h"
#include "loom.h"
// The letter atlas uses a common 96x80 cell. Only shade the ink bounds
// (plus a filter texel), rather than blending a dozen overlapping cells.
typedef struct{int l,t,w,h;} Ink;
static Ink ink[4][96];
static void measureAtlas(SDL_Surface*s){
 loop(f,4)loop(j,96){
  int l=96,t=80,r=0,b=0;
  loop(y,80){
   unsigned char *row=(unsigned char*)s->pixels+((f*6+j/16)*80+y)*s->pitch+96*(j%16);
   loop(x,96)if(row[x]){
    l=min(l,x);t=min(t,y);r=max(r,x+1);b=max(b,y+1);
   }
  }
  if(r){l=max(0,l-1);t=max(0,t-1);ink[f][j]=(Ink){l,t,min(96,r+1)-l,min(80,b+1)-t};}
 }
}
#include "tirazThread.h"
void setup(){
 const char*vs=SHADOW_COORDS
 "attribute vec3 p,n;attribute vec4 tint;attribute vec2 st;"
 "uniform vec4 glint; uniform vec3 edgeTint; uniform vec3 eye,rt,vert,fw; uniform float f;const int mode=MODE;"
 "varying mediump vec4 color;varying highp vec2 uv;varying mediump vec3 skinN;varying mediump vec4 castLight;"
 "uniform vec3 heads[2],wrists[2],ribs[2];"
 "float blocked(vec3 v,vec3 L,float inv,float radius){"
 "float z=dot(v,L);"
 "return clamp(1.3-inv*(dot(v,v)-.895286*z*z),0.,1.)*clamp((z-radius)*12.,0.,1.);}"
 "void main(){uv=st;color=tint;skinN=vec3(0.);castLight=vec4(0.);lightUV=.5+.5*sunSpace(p);"
 "if(mode>=3){gl_Position=vec4(p.x/480.-1.,1.-p.y/270.,0.,1.);return;}"
 "vec3 d=p-eye;float z=dot(d,fw);gl_Position=vec4(dot(d,rt)*f*.5625,dot(d,vert)*f,z*1.004-.24,z);"
 // The actor and face passes share a view-space basis. Preserve the
 // world-space sun for masonry, and for contact with the shadow map.
 "skinN=vec3(0.);"
 "if(mode==-1||mode==0)skinN=vec3(dot(n,rt),dot(n,vert),-dot(n,fw));"
 "if(mode==0&&dot(n,n)>.1&&SCENERY==1){"
 "vec3 e=-normalize(d),l=normalize(vec3(.58,.86,-.45));"
 "float diffuse=max(dot(n,l),0.);float grazing=1.-clamp(abs(dot(n,e)),0.,1.);float rim=grazing*grazing*grazing;"
 "float shine=pow(max(dot(n,normalize(l+e)),0.),36.);"
 "float fill=max(dot(n,normalize(e+vec3(-.47,.33,0.))),0.);"
 "vec3 lit=tint.rgb*(vec3(.25,.28,.37)+diffuse*vec3(.86,.74,.56)+.105*max(n.y,0.)+vec3(.218,.177,.118)*fill);"
 "lit+=vec3(1.,.81,.59)*shine*.12+vec3(.46,.66,1.)*rim*.095;"
 // Materials use the same light vector. Soft grazing reflection on
 // silk, narrow highlights along the shoulder plate and leather cuff.
 "float edge=grazing*grazing;"
 "if(tint.a>.941&&tint.a<.952){"
 "float leather=1.-step(.947,tint.a);"
 "float lobe=dot(n,normalize(e+vec3(-.72,.37,.68)));"
 "lobe=max(lobe,0.);lobe*=lobe;lobe*=lobe;"
 "lit+=vec3(.105,.065,.041)*lobe*lobe*(.44+.56*leather);"
 "lit+=edge*(vec3(.042,.051,.075)+.21*tint.rgb)*(1.-leather);}"

 "color.rgb=mix(lit,vec3(.23,.24,.33),smoothstep(10.,32.,z));}"
 // Grade distant ornament per vertex while preserving lamp cores.
 "if(SCENERY==1&&tint.a>.89){"
 "float veil=smoothstep(3.8,11.6,z)*(.30+.70*clamp(p.y*1.65,0.,1.));"
 "veil*=1.-.74*smoothstep(.71,1.,color.g);"
 "color.rgb=mix(color.rgb,vec3(.072,.095,.145)+.235*color.rgb,veil*.49);}"
 "if((mode==0 || mode==-1)&&SCENERY==0){"
 "vec3 delta=glint.xyz-p;float s=dot(delta,delta);"
 "float att=glint.w/(1.+4.8*s);"
 "float nd=mode==-1?.7:max(0.,dot(n,delta)*inversesqrt(s+.0001));"
 "castLight=vec4(att*(.235+.86*nd),clamp(p.y,0.,1.),dot(n,vec3(.5,.7071,-.5)),1.);"
 // A soft local shadow follows the two lead skeletons even without
 // a shadow map in live combat. Estimate the nearest occluder in
 // light space, fading each shadow with distance from its caster.
 "if(mode==0&&SCENERY==0){"
 "vec3 light=-.699*rt+.568*vert-.433*fw;"
 "vec3 a=ribs[0]-p,b=ribs[1]-p;float who=step(dot(b,b),dot(a,a));"
 "vec3 chest=mix(a,b,who);float coat=blocked(chest,light,12.7,.136);"
 // A broad bounce centred at the chest falls away below the belt.
 // Fade it out for an untracked extra rather than lighting empty space.
 "if(FIELD==1){float close=max(0.,1.-dot(chest,chest)*1.22);"
 "castLight.z+=close*(.54+.25*dot(n,vert));}"
 "float brow=blocked(mix(heads[0],heads[1],who)-p,light,29.,.074);"
 "float hand=blocked(mix(wrists[0],wrists[1],who)-p,light,30.,.073);"
 "castLight.w=1.-max(.65*coat,max(.76*brow,.71*hand));castLight.y+=.34*smoothstep(1.4,3.8,z);}"
 "if(mode==-1)color.rgb+=vec3(1.,.64,.27)*castLight.x;}"
 "}";
 const char*fs=
 "precision mediump float; uniform sampler2D image,material,loom,royal,emblem,cityGlass;uniform highp vec3 edgeTint;uniform lowp float rainCourt;uniform vec2 gaze;uniform vec4 expression,landmarks;const int mode=MODE; varying mediump vec4 color; varying highp vec2 uv;varying mediump vec3 skinN;varying mediump vec4 castLight;"
 RECEIVE "void main(){vec4 c=color;"
 PORTRAIT_FS
 // Burnished silver, reflecting the skyline through a cool glaze.
 "if(SCENERY==1&&c.a>.881&&c.a<.884){"
 "vec3 city=texture2D(cityGlass,uv,.55).rgb;"
 "float silver=dot(city,vec3(.25,.62,.13));"
 "vec3 reflection=city*vec3(.21,.34,.55)+silver*vec3(.54,.64,.87);"
 "c.rgb=vec3(.05,.087,.143)+reflection*c.r+vec3(.20,.54,.63)*c.g+.29*c.b;c.a=1.;}"
 // The masonry only uses plain stone, silver, and two atlas quadrants.
 "\n#if SCENERY==1\n"
 "if(c.a>.95&&c.a<.987){float id=250.-floor(c.a*255.+.5);"
 "vec2 tile=vec2(mod(id,2.),floor(id*.5));"
 "vec3 m=texture2D(material,.5*(tile+.012+.976*fract(uv))).rgb;"
 "c.rgb*=.065+m*.94;c.rgb+=m*m*.115;c.a=1.;}"
 "else if(c.a<.999){float m=texture2D(image,uv).r;c.rgb*=.36+.78*m;c.rgb+=vec3(.42,.282,.10)*smoothstep(.81,.94,m);c.a=1.;}"
 "\n#else\n"
 // Angled threads in the binding. The textile repeat follows the local UV.
 // Silk weaving and couched gold, with a mipmapped border to avoid shimmer.
 "if(mode==0&&c.a>.9118&&c.a<.915){"
 "vec4 stitch=texture2D(emblem,uv);"
 "float silk=texture2D(loom,uv*vec2(3.,6.)).r;"
 "c.rgb*=mix(vec3(1.),stitch.rgb*1.16,stitch.a)*(.63+.77*silk);c.a=1.;}"
 // Glove leather has fine grain and narrow piping down the outside
 // of each finger. The finger UV follows the arc around the wrap.
 "if(mode==0&&c.a>.915&&c.a<.923){"
 "float grain=texture2D(material,vec2(.508,.012)+.478*fract(uv*vec2(.91,1.32))).r;"
 "float trim=min(abs(uv.x-.145),abs(uv.x-.855));"
 "float seam=(1.-smoothstep(.005,.024,trim))*(1.-smoothstep(.71,.88,uv.y));"
 "float segment=step(.919,c.a);"
 "c.rgb=c.rgb*vec3(.94,.81,.72)*(.4+1.21*grain)+segment*seam*vec3(.176,.114,.084);"
 "c.a=1.;}"
 "if(mode==0&&c.a>.923&&c.a<.927){"
 "vec2 st=uv*vec2(21.,13.);float w=abs(fract(st.x+st.y)-.5);float x=abs(fract(st.y-st.x)-.5);"
 "float copper=1.-smoothstep(.024,.085,min(w,x));"
 "float yarn=texture2D(image,uv*2.).r;"
 "c.rgb=c.rgb*(.61+.55*yarn)+copper*(.5+.6*yarn)*vec3(.5,.29,.125);c.a=1.;}"
 "if(mode==0&&c.a<.987&&c.a>.95){float id=250.-floor(c.a*255.+.5);"
 "vec2 tile=vec2(mod(id,2.),floor(id*.5));"
 "vec3 m=texture2D(material,.5*(tile+.012+.976*fract(uv))).rgb;"
 "if(id>3.5){float grain=texture2D(material,vec2(.506,.006)+.488*fract(uv)).r;float linen=texture2D(image,uv*vec2(2.,1.4)).r;c.rgb*=.45+.78*grain+.43*linen;"
 "if(id<4.5&&SCENERY==0){vec4 yarn=texture2D(loom,uv*vec2(1.18,1.53));"
 "c.rgb*=.558+.68*yarn.r+.194*yarn.a;c.rgb+=vec3(.076,.044,.025)*yarn.g;}"
 "if(id>4.5){float v=uv.y;float tape=id>6.5?abs(v-.701):min(abs(v-.282),abs(v-.856));"
 "if(id>5.5&&id<6.5)c.rgb*=vec3(.56,.39,.34)*(.74+grain);"
 "float edge=1.-smoothstep(.004,.009,abs(tape-.024));"
 "vec3 strap=mix(vec3(.21,.11,.072)*(.75+grain),vec3(.81,.57,.28),edge);"
 "c.rgb=mix(c.rgb,strap,1.-smoothstep(.028,.032,tape));}}else{c.rgb*=.065+m*.94;c.rgb+=m*m*.115;}c.a=1.;}"
 "else if(mode==0&&c.a>.926&&c.a<.947){"
 // 237 indigo brocade, 238 embossed hide, 239 mulberry silk, 240 scales,
 // 241 dyed leather. Repeated mirrored cells keep atlas edges out of the weave.
 "float slot=floor(c.a*255.+.5)-237.;"
 "float cell=min(slot,3.);if(slot>3.5)cell=1.;"
 "vec2 quadrant=vec2(mod(cell,2.),floor(.5*cell));"
 "vec2 tc=abs(fract(.5*uv)*2.-1.);"
 "vec3 cloth=texture2D(royal,.5*(quadrant+.009+.982*tc)).rgb;"
 "float light=clamp(.30+1.32*max(c.r,max(c.g,c.b)),.36,1.5);"
 "if(slot>3.5)c.rgb=c.rgb*(.39+cloth.r*1.33)+.17*cloth;"
 "else if(SCENERY==0)c.rgb=c.rgb*.133+cloth*(light*1.13);else c.rgb=c.rgb*.23+cloth*(light*1.09);c.a=1.;}"
 "else if(mode==0&&c.a>.943&&c.a<.95){"
 "vec4 bro=texture2D(loom,uv);"
 "if(c.a>.947){if(SCENERY==0){c.rgb*=.331+1.16*bro.r+.215*bro.a;c.rgb+=vec3(.482,.315,.142)*bro.g*bro.g;}"
 "else{c.rgb*=.61+.81*bro.r;c.rgb+=vec3(.39,.26,.125)*bro.g*bro.g;}}"
 "else{c.rgb*=.48+1.03*bro.b;c.rgb+=vec3(.069,.045,.018)*bro.g;}"
 "c.a=1.;}"
 "else if(mode==0&&c.a<.999){float m=texture2D(image,uv).r;c.rgb*=.36+.78*m;c.rgb+=vec3(.42,.282,.10)*smoothstep(.81,.94,m);c.a=1.;}"
 "\n#endif\n"
 // Illuminate after sampling the albedo. Scale mail, gilded filigree
 // and wool should read differently as the shoulder rotates through light.
 HILAL_LIGHT
 SHADE "if(mode==1){float a=texture2D(image,uv).r;float b=texture2D(image,uv.yx*.43).r;"
 "c.rgb*=(vec3(.17,.21,.29)*(a*1.85+b*.45)+vec3(.38,.23,.12)*smoothstep(.51,.68,b));}"
 // Two rings approximate the aperture. Weight bright lanterns
 // slightly more strongly and leave the shadow tones cool.
 "if(mode==7&&color.a>.46&&color.a<.50&&rainCourt>.5){}else if(mode==7&&color.a<.01){vec2 px=vec2(.0015625,.002777778);"
 "vec3 b=texture2D(image,uv).rgb;vec3 total=b;float weights=1.;"
 "for(int j=0;j<12;j++){float a=float(j)*2.399963;"
 "vec2 d=vec2(cos(a),sin(a))*sqrt(float(j)+.5)*1.57;"
 "vec3 lit=texture2D(image,uv+px*d).rgb;"
 "float w=1.+1.26*smoothstep(.55,.98,lit.g);total+=lit*w;weights+=w;}"
 "vec3 avg=total/weights;float lum=dot(avg,vec3(.24,.67,.09));"
 "c=vec4(mix(vec3(lum),avg,.82)*vec3(.77,.79,.83)+vec3(.017,.019,.032),1.);}"
 "else if(mode==7&&color.a<.9){vec3 bg=texture2D(image,uv,1.95).rgb;float l=dot(bg,vec3(.23,.68,.09));c=vec4(mix(vec3(l),bg,.84)*color.rgb+vec3(.02,.027,.052),1.);}else if(mode==7){vec3 scene=texture2D(image,uv,5.5).rgb;"
 "vec2 off=uv-vec2(.5,.46);"
 "float k=1.-smoothstep(.11,.68,length(off));"
 "c.rgb=scene*vec3(.39,.34,.39)*(.22+.79*k)+vec3(.016,.032,.061)+.034*k;}"
 "if(mode==7 && rainCourt>.5 && color.a>.46 && color.a<.50){"
 // Keep the actors and their reflections sharp through the rack focus.
 "vec3 palace=texture2D(image,uv,mix(2.62,1.21,step(.475,color.a))).rgb;"
 "float luma=dot(palace,vec3(.27,.62,.11));"
 "vec3 mist=mix(vec3(.025,.051,.113),vec3(.12,.19,.28),smoothstep(.32,.88,uv.y));"
 "vec3 scene=mix(vec3(luma),palace,.64)*vec3(.58,.58,.66)+mist;"
 "scene+=smoothstep(.51,.92,palace.r)*vec3(.17,.092,.027);"
 "c=vec4(scene,1.);}"
 "if(rainCourt>.5&&mode==0&&SCENERY==1){"
 "float enamel=step(.987,color.a)*smoothstep(.86,.98,color.r)*smoothstep(.55,.72,color.g);"
 "c.rgb=mix(c.rgb*vec3(.76,.81,.88)+vec3(.009,.019,.034),vec3(1.,.76,.31),enamel);}"
 "\n#if MODE==0 && SCENERY==0\nif(rainCourt>.5){"
 "vec3 n=skinN;float l=max(0.,dot(n,vec3(.70,.52,-.49)));"
 "float e=1.-min(1.,abs(n.z));float gleam=l*l*e;"
 "c.rgb=c.rgb*vec3(.966,1.01,1.045)+vec3(.17,.27,.28)*gleam;}\n#endif\n"
 "if(mode==3)c*=texture2D(image,uv);if(mode==4)c.a*=texture2D(image,uv).r;gl_FragColor=c;}";
 for(int m=-1;m<=9;m++){
 char compiledVS[16384],compiledFS[49152];
 snprintf(compiledVS,sizeof compiledVS,"#define MODE (%d)\n#define SCENERY %d\n#define FIELD %d\n%s",m>=8?0:m,m==8,m==9,m==6?metalVS:vs);
 snprintf(compiledFS,sizeof compiledFS,"#define MODE (%d)\n#define SCENERY %d\n#define FIELD %d\n%s",m>=8?0:m,m==8,m==9,m==6?metalFS:fs);
 if(strlen(compiledVS)==sizeof compiledVS-1||strlen(compiledFS)==sizeof compiledFS-1){puts("Shader source truncated");exit(5);}
 loc=locs[m+1];
 programs[m+1]=shader=glCreateProgram();glAttachShader(shader,compile(GL_VERTEX_SHADER,compiledVS));glAttachShader(shader,compile(GL_FRAGMENT_SHADER,compiledFS));
 const char*att[]={"p","n","tint","st"};loop(i,4)glBindAttribLocation(shader,i,att[i]);
 glLinkProgram(shader);int ok;glGetProgramiv(shader,GL_LINK_STATUS,&ok);if(!ok){char log[2048];glGetProgramInfoLog(shader,2048,NULL,log);puts(log);exit(6);}
 glUseProgram(shader);courtGrade[m+1]=glGetUniformLocation(shader,"rainCourt");const char*names[]={"mode","eye","rt","vert","fw","f"};loop(i,6)loc[i]=glGetUniformLocation(shader,names[i]);
 }
 glGenBuffers(1,&buffer);glBindBuffer(GL_ARRAY_BUFFER,buffer);
 loop(i,4)glEnableVertexAttribArray(i);
 glVertexAttribPointer(0,3,GL_FLOAT,0,sizeof(Vertex),0);glVertexAttribPointer(1,3,GL_FLOAT,0,sizeof(Vertex),(void*)12);
 glVertexAttribPointer(2,4,GL_UNSIGNED_BYTE,1,sizeof(Vertex),(void*)24);glVertexAttribPointer(3,2,GL_FLOAT,0,sizeof(Vertex),(void*)28);
 loop(i,8){SDL_Surface*s=SDL_LoadBMP(((char*[]){"0.bmp","2.bmp","3.bmp","1.bmp","4.bmp","face.bmp","foes.bmp","mat.bmp"})[i]);if(!s)exit(9);
 SDL_Surface*q=SDL_ConvertSurfaceFormat(s,SDL_PIXELFORMAT_RGBA32,0);if(!q)exit(9);if(i==6)padPortraits(q);sky[i]=texture(q->w,q->h,q->pixels,GL_RGBA,i>=5);if(i<4){glGenerateMipmap(GL_TEXTURE_2D);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR_MIPMAP_LINEAR);}
 SDL_FreeSurface(q);SDL_FreeSurface(s);}
 SDL_Surface*s=SDL_LoadBMP("letters.bmp");if(!s)exit(9);measureAtlas(s);font=texture(s->w,s->h,s->pixels,GL_LUMINANCE,0);SDL_FreeSurface(s);
 FILE*file=fopen("stone.raw","rb");static unsigned char tile[512*512];if(!file||fread(tile,1,sizeof tile,file)!=sizeof tile)exit(9);fclose(file);stone=texture(512,512,tile,GL_LUMINANCE,1);
 file=fopen("brocade.raw","rb");if(!file||fread(tile,1,65536,file)!=65536)exit(9);fclose(file);
 brocade=texture(256,256,tile,GL_LUMINANCE,1);
 for(int i=0;i<2;i++){bindMode(i-1);flashLoc[i]=glGetUniformLocation(shader,"glint");rimLoc[i]=glGetUniformLocation(shader,"edgeTint");}
 bindMode(-1);gazeLoc=glGetUniformLocation(shader,"gaze"); expr=glGetUniformLocation(shader,"expression");marks=glGetUniformLocation(shader,"landmarks");bindMode(0);matLoc=glGetUniformLocation(shader,"material");
 glActiveTexture(GL_TEXTURE1);glBindTexture(GL_TEXTURE_2D,sky[7]);glUniform1i(matLoc,1);glActiveTexture(GL_TEXTURE0);
 makeLoom();
 SDL_Surface*raw=SDL_LoadBMP("silk.bmp");if(!raw)exit(9);
 SDL_Surface*silk=SDL_ConvertSurfaceFormat(raw,SDL_PIXELFORMAT_RGBA32,0);
 SDL_FreeSurface(raw);if(!silk)exit(9);
 glActiveTexture(GL_TEXTURE3);texture(silk->w,silk->h,silk->pixels,GL_RGBA,1);
 SDL_FreeSurface(silk);glUniform1i(glGetUniformLocation(shader,"royal"),3);
 unsigned char *thread=calloc(256*512,4);if(!thread)exit(9);
 const unsigned char *st=tirazThread;
 loop(i,512){
  int x=*st++;int width=*st++;
  memcpy(thread+1024*i+4*x,st,width*4);st+=width*4;
 }
 glActiveTexture(GL_TEXTURE5);texture(256,512,thread,GL_RGBA,1);free(thread);
 glUniform1i(glGetUniformLocation(shader,"emblem"),5);
 for(int pass=8;pass<=9;pass++){bindMode(pass);
 const char *units[]={"material","loom","royal","shadowMap","emblem"};
 loop(i,5)glUniform1i(glGetUniformLocation(shader,units[i]),i+1);}
 bindMode(9);
 fieldHead=glGetUniformLocation(shader,"heads[0]");
 fieldGrip=glGetUniformLocation(shader,"wrists[0]");
 fieldChest=glGetUniformLocation(shader,"ribs[0]");
 fieldFlash=glGetUniformLocation(shader,"glint");fieldRim=glGetUniformLocation(shader,"edgeTint");
 bindMode(0);
 bindMode(8);glActiveTexture(GL_TEXTURE6);glBindTexture(GL_TEXTURE_2D,sky[2]);
 glUniform1i(glGetUniformLocation(shader,"cityGlass"),6);bindMode(0);
 glActiveTexture(GL_TEXTURE0);makeSteel();shadeSetup();glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);glDepthFunc(GL_LEQUAL);
}
void rect(float x,float y,float w,float h,int c,int a,float u,float t,float du,float dt){
 V p=v(x,y,0),q=v(x+w,y,0),r=v(x+w,y+h,0),s=v(x,y+h,0);
 put(p,zero,c,a,u,t);put(q,zero,c,a,u+du,t);put(r,zero,c,a,u+du,t+dt);
 put(p,zero,c,a,u,t);put(r,zero,c,a,u+du,t+dt);put(s,zero,c,a,u,t+dt);}
#define box(x,y,w,h,c,a) rect(x,y,w,h,c,a,0,0,0,0)
void text(int x,int y,int f,int c,const char*str,int centered){
 int w=0;for(const char*t=str;*t;t++)w+=widths[f][*t-32];if(centered)x-=w/2;
 loop(pass,2){int xx=x;for(const char*t=str;*t;t++){int j=*t-32;
 Ink g=ink[f][j];if(g.w)rect(xx-5+g.l,y+2-2*pass+g.t,g.w,g.h,pass?c:0,255,
 (96*(j%16)+g.l)/1536.f,(80*(f*6+j/16)+g.t)/1920.f,g.w/1536.f,g.h/1920.f);xx+=widths[f][j];}}}
#define mid(y,f,c,s) text(480,y,f,c,s,1)
void plane(V a,V b,V c,V d,V n,int col,int alpha){
 put(a,n,col,alpha,0,0);put(b,n,col,alpha,0,0);put(c,n,col,alpha,0,0);put(a,n,col,alpha,0,0);put(c,n,col,alpha,0,0);put(d,n,col,alpha,0,0);}
static _Thread_local int staticTube;static _Thread_local int cheap;int nearDetail;
void tube(V a,V b,float r,float s,int c,int sides){
 if(cheap&&sides>4)sides=4;
 else if(nearDetail&&sides>=5)sides+=3;
 else if(max(r,s)<.008f&&sides>4)sides=4;
 V axis=unit(sub(b,a)),x=unit(cross(axis,fabsf(axis.y)>.92?v(1,0,0):up)),y=cross(axis,x);
 float cs=cosf(TAU/sides),sn=sinf(TAU/sides);V arm=x;
 float slope=(r-s)/max(.0001f,len(sub(a,b)));
 V tilt=mul(axis,slope),toEye=sub(eye,a);
 float inv=1.f/sqrtf(1.f+slope*slope);
 int capEnd=s>0&&(staticTube||dot(axis,sub(eye,b))>0);
 loop(i,sides){V next=add(mul(arm,cs),mul(cross(axis,arm),sn));
 V p=along(a,arm,r),q=along(a,next,r),u=along(b,next,s),t=along(b,arm,s);
 V normal=add(arm,next);
 // Reject back surfaces of closed, convex armor pieces before upload.
 if(staticTube||dot(normal,toEye)>-.56f || s<.01f){
 V l=mul(add(arm,tilt),inv),h=mul(add(next,tilt),inv);
 put(p,l,c,255,0,0);put(q,h,c,255,0,0);put(u,h,c,255,0,0);put(p,l,c,255,0,0);put(u,h,c,255,0,0);put(t,l,c,255,0,0);}
 if(capEnd){put(b,axis,c,255,0,0);put(t,axis,c,255,0,0);put(u,axis,c,255,0,0);}
 arm=next;}
}
void rod(V a,V b,float r,int c){tube(a,b,r,r,c,5);}
void ring(V p,float r,float w,float start,float end,int c,int a,int count){
 V q=dir(start);loop(j,count){V t=dir(start+(end-start)*(j+1)/count);
 plane(along(p,q,r),along(p,t,r),along(p,t,r+w),along(p,q,r+w),zero,c,a);q=t;}}
void disc(V p,float r,int c,int a){ring(p,0,r,0,TAU,c,a,22);}
void sprite(V p,float size,int c,int a){
 V q=mul(right,size),s=mul(top,size);
 plane(sub(sub(p,q),s),add(sub(p,s),q),add(add(p,q),s),add(sub(p,q),s),zero,c,a);}
enum {TITLE,PLAY,PAUSE,LOST,CLEAR,FINALE,STUDY,CAMP,FORGE,TRAIL,FREE,ENDING,RESTART,RAIN,LESSON,SLUICE,GATE,EXPLORE,TRUCE};
int state,old,quit,age,count,alive,combo,chain,queue,focus,potions,guard,cool,dash,shield,storm,recover,shake,kills,impact,slow;
int tension,scoreSeen;int hitMask,hitsSwing,parries,landed;int continued;int portrait,emote,wide,fallen;static int guardView;static float guardPhase;
// Facial response leads the clavicles, then the guard follows the chest.
static float attention,posture,settleHands;float studyAngle;float headingGoal;int maxThreat,maxOverlap,recordHit,session,stress,choice;
float skyAngle;float camYaw,zoom,orbit,range;
V forward,roll,aim,centre;
typedef struct {V p;float ang,step,speed;int hp,maxhp,wind,atk,delay,stagger,hurt,fall,type;} Actor;
Actor mob[N+1];
#define hero mob[0]
typedef struct{V p,vel;int life,c;} Spark;
Spark sparks[350];int slot;
void scatter(V p,int col,int n){loop(i,n){V h=mul(dir(randomf()*TAU),.035+.14*randomf());h.y=.14*randomf();
 sparks[slot++%350]=(Spark){p,h,9+rand()%19,col};}}
// World-space event records survive hit-stop, never camera cuts.
typedef struct {V p,axis;int tick,tint;float force;} Emission;
static Emission burstLog[6],landing;
static int burstCount,landTime;
static void burst(V p,V axis,float force,int tint){
 burstLog[burstCount++%6]=(Emission){p,axis,frame,tint,force};
}
static void jumpHeight(void);
void mode(int m){state=m;age=burstCount=landTime=0;}
int pathChoice,pathTicks,pathAction,pathTime,pathStep,selection=2,echoBeat,echoCut,echoWait;
int cycleCuts,halfSpeed,armory=-1,armoryTime,armoryZoom;float armoryAngle;
int preview,assist,winchJob,riverRide,sluiceOpen,exitHold;
void resetCombat(void);int steelWind(Actor*);void resetBind(void);static void clearBalance(void);
void wave(int level,int foes){resetCombat();resetBind();clearBalance();
 stage=level;count=alive=foes;mode(PLAY);combo=chain=queue=guard=cool=dash=shield=storm=recover=shake=kills=impact=slow=0;
 focus=50;potions=2;camYaw=0;range=6.6;zoom=0;centre=zero;
 memset(mob,0,sizeof mob);memset(sparks,0,sizeof sparks);
 hero.hp=hero.maxhp=125;hero.p=v(0,0,1.3);
 loop(i,count){Actor*a=&mob[i+1];a->type=(i+level)%3;
 float f=foes<5?(i-(foes-1)*.5f)*1.07f:i*TAU/count+.1f;
 a->p=mul(dir(f),3.25+.55*(i%2));a->ang=yaw(sub(hero.p,a->p));a->hp=a->maxhp=47+level*8+a->type*7;a->delay=13+i*5;}
 tension=0;
}
#define dec(x) if((x)>0)(x)--
int duration(int j){return (int[]){27,26,42}[j];}
float swingTime(){return (duration(combo)-hero.atk)/(float)duration(combo);}
static int analog(void){return !testing&&(stickX!=0||stickY!=0);}
static float moveX(int k){return analog()?stickX:!!(k&RIGHT)-!!(k&LEFT);}
static float moveY(int k){return analog()?stickY:!!(k&UP)-!!(k&DOWN);}
static V stickMove(V d){return analog()?d:unit(d);}
static int calm;
#include "campaign.h"
// Ballistic flight with ticks 6 through 33 above the .52m crest.
static void jumpHeight(void){
 if(leap==0&&altitude>.001f){
  landing=(Emission){hero.p,dir(hero.ang),frame,0,1};landTime=12;cueAir(BOOT);
 }else if(landTime)landTime--;
 float t=leap/39.f;
 altitude=4.6f*t*(1-t);
}
#include "blade.h"
static int sprayStart=-1,sprayFrame=-100;
#include "bind.h"
#include "finale.h"
#include "recoil.h"
#include "salute.h"
#include "combat.h"
#include "flow.h"
#include "tarab_route.h"
#include "matar_arcade.h"
static void subfloor(void){
 V p=zero;
 loop(j,60){V x=mul(dir(j*TAU/60),9.69f),y=mul(dir((j+1)*TAU/60),9.69f);
 if(ch==2){
 V a=mul(x,.702f),b=mul(y,.702f);
 put(a,up,WHITE,255,a.x/5,a.z/5);put(b,up,WHITE,255,b.x/5,b.z/5);put(x,up,WHITE,255,x.x/5,x.z/5);
 put(b,up,WHITE,255,b.x/5,b.z/5);put(x,up,WHITE,255,x.x/5,x.z/5);put(y,up,WHITE,255,y.x/5,y.z/5);
 }else{put(p,up,WHITE,255,0,0);put(x,up,WHITE,255,x.x/5,x.z/5);put(y,up,WHITE,255,y.x/5,y.z/5);}}
 flush(1,stone);
}
// Upload each permanent arcade once. Keep the same bay visibility test
// and lens on the main camera, independently of the water pass.
static void bindArcade(GLuint id){
 glBindBuffer(GL_ARRAY_BUFFER,id);
 glVertexAttribPointer(0,3,GL_FLOAT,0,sizeof(Vertex),0);glVertexAttribPointer(1,3,GL_FLOAT,0,sizeof(Vertex),(void*)12);
 glVertexAttribPointer(2,4,GL_UNSIGNED_BYTE,1,sizeof(Vertex),(void*)24);glVertexAttribPointer(3,2,GL_FLOAT,0,sizeof(Vertex),(void*)28);
}
void court(){
 int post=((int[]){0x875830,0x66544a,0x683820,0x81673f})[stage];
 int silk=((int[]){0x9e2022,0x25326c,0x661131,0x157579})[stage];
 if(ch>=5)return;
 static GLuint arch[5];static int cuts[5][13];
 if(num)flush(0,0);
 int *limits=cuts[ch];
 if(!arch[ch]){
 staticTube=1;
 loop(i,12){
 limits[i]=num;
 V d=dir(i*TAU/12);
 V a=mul(d,9.3),b=mul(dir((i+1)*TAU/12),9.3);
 if(ch==2){riverBay(a,b,i);continue;}
 tube(a,rise(a,.45),.43,.32,0x263046,8);
 tube(rise(a,.41),rise(a,5.9),.21,.19,post,10);
 loop(j,4){float y=(float[]){.43,.56,4.45,4.66}[j];tube(rise(a,y),rise(a,y+.07),.254,.254,GOLD,8);}
 rod(rise(a,.53),rise(b,.53),.065,0x4d331c);
 V last=zero,outer=zero,inside=zero,inset=zero;
 V normal=mul(unit(add(a,b)),-1);
 loop(j,25){float angle=PI*(j*(1.25f/24)-.125f);
 V spoke=add(mul(unit(sub(a,b)),cosf(angle)),mul(up,sinf(angle)));
 V k=along(rise(between(a,b,.5),2.89),spoke,2.29);
 V o=along(k,spoke,.30),rim=along(k,spoke,.048),deep=along(k,normal,-.235);
 if(j){
 plane(outer,o,rim,inset,normal,j%2?0xb27e4c:0xe9c892,255);
 plane(inset,rim,k,last,normal,0xe1a046,255);
 plane(last,k,deep,inside,mul(spoke,-1),0x764627,255);}
 last=k;outer=o;inside=deep;inset=rim;}
  V h=rise(between(a,b,.5),3.69);rod(h,rise(h,1.55),.018,0x30121a);
 tube(rise(h,-.25),rise(h,.25),.184,.184,0xffcc63,8);
 tube(rise(h,.24),rise(h,.50),.213,.04,0xbf802f,8);
 tube(rise(h,-.25),rise(h,-.48),.207,.011,0x9e5e23,8);
  loop(k,6){V u=along(h,dir(k*PI/3),.188);plane(rise(u,-.25),rise(u,.25),rise(along(u,normal,.035),.25),rise(along(u,normal,.035),-.25),normal,0x694518,255);}
 for(int j=1;j<=4;j++){
 V s=between(a,b,j*.2);tube(s,rise(s,.67),.072,.068,0x684029,5);
 tube(rise(s,.62),rise(s,.75),.094,.02,GOLD,6);}
 }
 staticTube=0;limits[12]=num;
 glGenBuffers(1,arch+ch);glBindBuffer(GL_ARRAY_BUFFER,arch[ch]);
 glBufferData(GL_ARRAY_BUFFER,num*sizeof(Vertex),data,GL_STATIC_DRAW);
 num=0;
 }
 bindMode(0);bindArcade(arch[ch]);
 int start=-1;
 for(int i=0;i<=12;i++){
 int show=0;
 if(i<12){
 V a=mul(dir(i*TAU/12),9.3),b=mul(dir((i+1)*TAU/12),9.3);
 // Cull entire bays beyond the horizontal camera frustum. Both
 // endpoints and the full column height must be outside the same side.
 V da=sub(a,eye),db=sub(b,eye);
 float left=dot(da,right)*lens*.5625f,rightB=dot(db,right)*lens*.5625f;
 float wa=dot(da,view)+max(0.f,view.y*6.2f)+1.53f;
 float wb=dot(db,view)+max(0.f,view.y*6.2f)+1.53f;
 show=!((left>wa&&rightB>wb)||(-left>wa&&-rightB>wb));


 }
 if(show&&start<0)start=limits[i];
 if(!show&&start>=0){glDrawArrays(GL_TRIANGLES,start,limits[i]-start);start=-1;}
 }
 bindArcade(buffer);
}
static int dye(int,float);
#include "courtyard.h"
#include "west.h"
#include "east.h"
#include "clues.h"
V elbow(V a,V b,V hint,float limb){
 V axis=unit(sub(b,a)),bend=unit(along(hint,axis,-dot(axis,hint)));
 float r=limb*limb-.25*dot(sub(a,b),sub(a,b));return along(between(a,b,.5),bend,sqrtf(max(0.f,r)));}
#include "grip.h"
#include "hilt.h"
#include "edge.h"
#include "skin.h"
static float fallWeight(int);
#include "floorpose.h"
#include "floorcontacts.h"
#include "arms.h"
int trailLength[N+1];
V swordHand[N+1],swordTip[N+1]; float sweep[N+1];
#include "royal.h"
#include "armor.h"
#include "throat.h"
#include "nara.h"
#include "legs.h"
#include "footwork.h"
#include "enemy.h"
#include "clearance.h"
#include "together.h"
static V finishContact(void){Pose q=figure[0].hand;return bladePoint(q,interval(&q,impactAt()));}
#include "silk.h"
#include "light.h"
#include "matar_rain.h"
#include "ember.h"
#include "brace.h"
void skeleton(int id){
 Actor*a=&mob[id];if(!a->hp&&!a->fall)return;
 int player=!id,rich=player||count<4;cheap=!player&&state!=TRUCE&&state!=STUDY&&state!=FINALE;
 int metal=player?0x263d52:((int[]){0x60262c,0x412856,0x293149})[a->type],gold=player?0xf4b554:0xbd8350;
 int cloth=player?0xcc2320:a->type==1?0x87266b:0xa3211c;
 int edge=player?JADE:a->wind?0xff6431:0xffc991;
 if(id==1){metal=((int[]){0x813522,0x572478,0x146156,0x275089,0x664730,0x25334b,0x721634})[ch];gold=ch==2||ch==3?0xb9e7ee:GOLD;}
 if(id&&state==LESSON){metal=0x455c64;gold=0xffcb72;cloth=0xeee5c8;}
 if(a->hurt>6&&a->hp)metal=0xb26850;
 if(state==FINALE&&id&&id!=fallen)return;
 int cinema=state==FINALE;
 Acting take={0};if(cinema)take=scenePose(id!=0,age);
 Pose poseNow=cinema?take.grip:pose(id,player&&state==TRAIL&&run.chapter==7?0:a->atk);
 if(state==TRUCE)answerBlade(&poseNow,id);
 if(state==PLAY){feelHit(id,&poseNow);braceGuard(id,&poseNow);bindPose(id,&poseNow);}
 float alpha=cinema?take.yaw:a->ang,twist=poseNow.torso,bend=poseNow.bend,lean=poseNow.lean;
 float trail=0;
 if(cinema){Pose before=scenePose(id!=0,max(0,age-2)).grip;trail=len(sub(poseNow.axis,before.axis));}
 else if(a->atk&&a->atk>6&&a->atk<(player?duration(combo):22)-3){
 Pose past=pose(id,a->atk+3);trail=wrap(yaw(poseNow.axis)-yaw(past.axis));}
 if(!cinema&&player&&combo==2&&hero.atk){alpha+=twist;twist=0;}
 if(player&&state==FREE){
  bend+=ease(age,62,106)*(.017f-bend);
  alpha+=wrap(.34f-alpha)*ease(age,413,490);
  twist*=1-ease(age,380,448);
 }
 float fall=cinema?take.drop:!a->hp?ease(47-a->fall,0,41):0;
 V pos=cinema?take.pos:rise(a->p,player?altitude:0),fw=dir(alpha),rt=dir(alpha+PI/2);
 if(player&&!cinema)poseNow.hand=rise(poseNow.hand,altitude);
  if(fall){bend+=.43*fall;lean+=.23*fall-.18*sinf(PI*fall);}
  twist+=shoulderLead(id,fall);
  if(state==STUDY&&portrait){
   // Lower the high guard for the standing portrait. This keeps the
   // entire blade in view without shrinking the face and torso.
   if(id&&ch!=0&&ch!=4&&poseNow.axis.y>.25f){
    poseNow.hand=rise(poseNow.hand,-.085f);
    turnSteel(&poseNow,along(rise(poseNow.axis,-.39f),fw,.49f));
   }
   float tension=(!id?1.f:(ch==1||ch==6?-.82f:.72f));
   float breath=sinf(frame*.039f+id*2.17f-.37f);
   float gather=posture-settleHands;
   if(player&&!wide){
    // Retain breathing under the collar. A close-up should not
    // inherit the whole change of weight of a full guard.
    twist=.16f+.38f*(twist-.16f);
    lean=.041f+.30f*(lean-.041f);
    bend=.028f+.32f*(bend-.028f);
    tension=.28f;
   }else if(!player&&!wide){
    // Let the shoulders carry the weapon without sending the full
    // guard cycle through the base of the skull during a portrait.
    twist=.15f*twist;
    lean=.026f+.22f*(lean-.026f);
    bend=.035f+.21f*(bend-.035f);
    tension*=.28f;
   }
   twist+=tension*(.096f*posture+.126f*gather);
   lean+=.032f*tension*posture;
   bend+=.021f*tension*posture;
   poseNow.hand=along(rise(poseNow.hand,.010f*breath+.061f*tension*settleHands),rt,-.038f*tension*settleHands);
   turnSteel(&poseNow,along(rise(poseNow.axis,.026f*breath+.082f*tension*settleHands),rt,.125f*tension*settleHands));
  }
  if(player&&state==PLAY&&riftFlash)riftTurn(&poseNow,pos,&alpha,twist,&fw,&rt);
  V chestDir=dir(alpha+twist),crossDir=dir(alpha+twist+PI/2);
 
 // Load the rear leg as the dodge starts. Uncoil through the rib cage
 // before the trailing foot is collected. The grip follows the sternum.
 if(state==PLAY&&player&&dash&&!leap){
  float t=(16-dash)/16.f;
  float load=pulse(t,0,.17f,.42f),brake=pulse(t,.56f,.79f,1.f);
  float drive=pulse(t,.08f,.34f,.81f);
  float flex=.047f*load+.027f*brake;
  V dip=along(rise(zero,-flex),roll,.062f*drive-.026f*load-.021f*brake);
  bend+=flex;lean+=dot(dip,fw);
  poseNow.hand=add(poseNow.hand,mul(dip,.81f));
 }

 V hip=rise(pos,.91-bend),neck=along(rise(hip,.61),chestDir,lean);
 if(fall)neck=rise(neck,-fall*.128);
 if(cinema)crossingLoad(!player,age,&hip,&neck);
 if(state==PLAY){neck=add(neck,balance[id].recoil);hip=along(hip,balance[id].recoil,.18);}
  meetWeight(id,&hip,&neck);
  if(state==PLAY&&!fall&&!ground[id].time&&!a->hurt&&(!player||(!leap&&!dash))){
   // Gather underneath the blade then let the chest pass the hips.
   float gather=player&&a->atk?pulse(duration(combo)-a->atk,0,3,7):
                (!player&&a->wind?pulse(a->wind,0,6,15):0);
   float through=a->atk?pulse(a->atk,1,player?6:10,player?11:17):0;
   hip=along(rise(hip,-.025f*gather-.014f*through),fw,.018f*through-.023f*gather);
   neck=along(rise(neck,-.018f*gather-.033f*through),fw,.039f*through-.027f*gather);
  }
  float counterYaw=footwork(id,&hip,&neck,pos,fw,rt,fall);
  if(state==STUDY&&portrait!=2&&portrait&&!wide){
   // The foot solver settles under the standing guard on entry.
   // Keep the close portrait on the rib cage, including its breath.
   V settledNeck=along(along(rise(pos,1.462f+.003f*sinf(frame*.033f)-.004f*settleHands),
                       fw,.011f+.003f*sinf(frame*.021f)),rt,.004f*sinf(frame*.017f));
   neck=between(settledNeck,neck,.075f);
   counterYaw*=.25f;
  }
  if(state==PLAY&&!a->atk&&!a->hurt&&!fall&&(!player||(!dash&&!leap&&!guard))&&a->speed>.01f){
   float pace=ease(a->speed,.01f,.82f);
   float sway=supportRoll[id]*pace;
   float lift=supportRise[id]*pace;
   V rollBody=along(rise(zero,lift),rt,sway*.016f);
   neck=add(neck,rollBody);
   poseNow.hand=add(poseNow.hand,mul(rollBody,.68f));
   counterYaw+=.058f*sway;
  }
  // The returning wave collides at the end of its inward sweep. Let the
  // rib cage recoil before the sword drops and the head bows.
  if(state==PLAY&&ch==2&&id==1&&mirrorFlash&&magicType==2&&a->hp){
   float t=26-mirrorFlash;
   float hit=pulse(t,8,14,22),buck=pulse(t,12,19,26);
   V recoil=along(along(rise(zero,-.048f*hit-.11f*buck),fw,-.205f*hit+.078f*buck),rt,.105f*hit);
   neck=add(neck,recoil);
   hip=rise(along(hip,fw,-.06f*hit),-.064f*buck);
   counterYaw-=.27f*hit;
   poseNow.hand=rise(along(along(poseNow.hand,fw,-.11f*hit),rt,.135f*buck),-.196f*buck);
   turnSteel(&poseNow,along(rise(poseNow.axis,.24f*hit-.383f*buck),rt,.24f*buck));
  }
  if(counterYaw!=0){twist+=counterYaw;chestDir=dir(alpha+twist);crossDir=dir(alpha+twist+PI/2);}
  if(player&&state==TRAIL&&run.chapter==7){
   // Cut the loop out in front of the wrists, in a vertical plane
   // between the hands. Align the tip including the curve of Dawn.
   float settle=1-ease(len(sub(hero.p,princessPos)),2.2f,3.5f);
   float prepare=ease(signalTime+cutting,0,22);prepare+= (1-prepare)*ease(cutting,0,7);
   float release=ease(cutting,6,14),withdraw=ease(cutting,13,32);
   float arc=-.84f+.939f*prepare+.041f*ease(cutting,0,6)-.28f*release-.74f*withdraw;
   float lateral=(1-prepare)*.55f+withdraw*.42f;
   V forwardCut=unit(along(fw,rt,lateral));
   float curve=steels[poseNow.kind].curve,span=.143f+steels[poseNow.kind].length;
   float extension=sqrtf(curve*curve+span*span);
   float reach=clamp(len(sub(hero.p,princessPos))-.333f-extension,.35f,.66f);
   float guide=prepare*(1-withdraw);
   float dist=.464f+(reach-.464f)*guide;
   V hand=along(along(rise(hero.p,1.026f+.056f*(1-guide)),fw,dist),rt,.112f*(1-guide));
   float phi=arc-atan2f(curve,span);
   V edge=rise(mul(forwardCut,cosf(phi)),sinf(phi));
   poseNow.hand=between(poseNow.hand,hand,settle);
   poseNow.axis=unit(between(poseNow.axis,edge,settle));
   V side=unit(cross(forwardCut,up));
   poseNow.side=unit(between(poseNow.side,side,settle));
   poseNow.normal=unit(cross(poseNow.side,poseNow.axis));poseNow.side=unit(cross(poseNow.axis,poseNow.normal));
  }
  if(player&&state==FREE){
 float relax=ease(age,0,53);
 poseNow.hand=along(rise(hero.p,1.16f-.23f*relax),fw,.47f-.17f*relax);
 hip=rise(hip,.06f*relax);
 neck=rise(along(neck,fw,-.06f*relax),.074f*relax);
 poseNow.axis=unit(add(rt,mul(fw,.12)));poseNow.side=fw;poseNow.normal=up;}
 if(fall&&(!cinema||cut==7)){
 poseNow.hand=along(rise(poseNow.hand,-fall*.353),fw,.148*fall);
 poseNow.axis=unit(between(poseNow.axis,unit(add(add(fw,mul(rt,.77)),mul(up,-.435))),fall));
 poseNow.side=unit(cross(poseNow.axis,up));poseNow.normal=cross(poseNow.side,poseNow.axis);}
 if(state==PLAY)carryChest(id,pos,&alpha,twist,&chestDir,&crossDir,&neck);
 if(state==PLAY&&id>1&&!ground[id].time)trackEscort(id,chestDir);
 poseNow.gripRight=crossDir;poseNow.gripNeck=neck;
 figure[id]=(Figure){pos,fw,rt,chestDir,crossDir,hip,neck,alpha,twist,fall,trail,metal,gold,cloth,cheap,1,poseNow};
 makeHull(id);cheap=0;
}
#include "floorfinish.h"
static void arrange(void){
 memset(figure,0,sizeof figure);
 if(state==STUDY&&portrait==2)return;
 if(state==STUDY&&portrait>=3)skeleton(1);
 else loop(i,count+1)skeleton(i);
 restHulls();if(state!=FREE)solveAll();
 if(figure[0].active)weave();
 finishFloorPoses();
}
#include "strideworker.h"
#include "crowd.h"
void drawFighter(int id){
 Figure*g=figure+id;if(!g->active)return;
 Actor*a=mob+id;int player=!id,cinema=state==FINALE;
 V pos=g->pos,fw=g->fw,rt=g->rt,chestDir=g->chestDir,crossDir=g->crossDir,hip=g->hip,neck=g->neck;
 float alpha=g->alpha,twist=g->twist,fall=g->fall,trail=g->trail;
 int metal=g->metal,gold=g->gold,cloth=g->cloth;cheap=g->cheapMode;
 Pose poseNow=g->hand;tailorPose=poseNow;
   V head=rise(neck,.154f);
 if(!player)enemy(id,hip,neck,chestDir,crossDir,metal,gold,cloth);
 else if(!unseenRoyal(0))shawl(neck,chestDir,crossDir);
 if(player){
 if(!unseenRoyal(0))throat(neck,chestDir,crossDir,0);
 float focusYaw=state==FREE?yaw(sub(princessPos,hero.p)):alpha+twist*.36f;
 // Large torso windups can contain full revolutions. Do not interpolate
 // their unwrapped angles as though they were neck rotations.
 if(state==PLAY){
  float delta=wrap(twist);
  focusYaw=alpha+twist-.58f*delta*(1-ease(fabsf(delta),.92f,2.50f))
           +.38f*balance[id].neck;
 }
 // Look into the parry before the hips complete their turn. Lead
 // with the chin over three ticks, then let the ordinary pose resume.
 if(state==PLAY&&guard&&catchId>0&&catchId<=count&&mob[catchId].hp){
  float gap=wrap(yaw(sub(mob[catchId].p,hero.p))-alpha-twist);
  float turn=clamp(gap,-.80f,.80f);
  float load=ease((assist?20:17)-guard,0,3)*ease(guard,0,6);
  focusYaw+=wrap(alpha+twist+turn-focusYaw)*load*ease(fabsf(gap),.18f,.85f);
 }
 if(state==FREE)focusYaw+=wrap(.32f-focusYaw)*ease(age,394,458);
 if(state==FINALE)focusYaw+=clamp(wrap(yaw(sub(cuePosition(1,age),pos))-focusYaw),-.72,.72)*ease(age,18,57);
 royalHead(along(head,chestDir,.026),dir(focusYaw),dir(focusYaw+PI/2),0,chestDir);
 if(unseenRoyal(0)){armor(id,hip,neck,chestDir,crossDir,metal,gold,cloth);return;}
 silkTail();

 }
 int hi=(player&&state==TITLE)||state==STUDY||state==FINALE;
 int armStart=num;
 int dressed=receiveCostume(id,1);
 if(!dressed)arms(poseNow,neck,crossDir,hi,id,metal,gold);
 if(id&&id==litOpponent)lightGrip(armStart,0);
 if(player&&!dressed)armor(id,hip,neck,chestDir,crossDir,metal,gold,cloth);
 if(state==LESSON&&id){
  V p=poseNow.hand,d=poseNow.axis;
  tube(along(p,d,-.32),along(p,d,.91),.019,.018,0x824a27,9);
  tube(along(p,d,.87),along(p,d,.97),.045,.018,GOLD,9);
  tube(along(p,d,.97),along(p,d,1.06),.032,.001,JADE,7);
 }
 swordHand[id]=poseNow.hand;swordTip[id]=bladePoint(poseNow,1);sweep[id]=trail;cheap=0;
 if((!cinema&&(!a->atk||state!=PLAY||(player&&riftFlash>17)))||age<3)trailLength[id]=0;
 else if(!impact||state==FINALE){
 sampleEdge(id,poseNow);trailLength[id]=min(6,trailLength[id]+1);}
}
void fighter(int id){
 if(!figure[id].active)return;
 if(folds[id].weight<=0){drawFighter(id);return;}
 flush(0,brocade);floorDraw=id;
 drawFighter(id);flush(0,brocade);floorDraw=-1;
}
#if !defined(FIT_CAMERA) && !defined(PREPARE_DUELS)
#include "framing.h"
#endif
#include "lens.h"
void camera(){
 V target=hero.p;float dist=0;
 loop(i,count)if(mob[i+1].hp){V d=sub(mob[i+1].p,hero.p);target=along(target,d,.4f/max(alive,1));dist=max(dist,len(d));}
 if(state==PLAY&&threatId()){
 V danger=mob[threatId()].p;
 target=between(target,between(hero.p,danger,.5),.42);
 }
 centre=between(centre,target,.09f);
 range+=(clamp(4.6f+dist*.75f,6.f,9.6f)-range)*.045;
 zoom+=((hero.atk?.32f:0)-zoom)*.096;
 V look=rise(centre,.88f);
 float az=camYaw+.065f*sinf(frame*.009),elevation=.411f,rad=range-zoom;
 if(state==PLAY){
  // Raise the line of sight as a foreground combatant crosses the
  // player's silhouette. Ease over multiple frames, even on target changes.
  static float occlusion;
  float cover=0;
  V toward=dir(az),side=dir(az+PI*.5f);
  loop(k,count)if(mob[k+1].hp||mob[k+1].fall>7){
   V d=sub(mob[k+1].p,hero.p);
   float inFront=-dot(d,toward);
   float across=fabsf(dot(d,side));
   cover=max(cover,(1-ease(across,.08f,1.f))*ease(inFront,.08f,.83f));
  }
  if(age<=1)occlusion=0;
  occlusion+=(cover-occlusion)*(cover>occlusion?.105f:.046f);
  elevation+=occlusion*(count>1?.305f:.184f);
  if(count>2)elevation+=.067f*ease(age,0,22);
  look=rise(look,-.13f*occlusion);
  // In a duel, move in as the guard closes. The right stick still orbits
  // independently and keeps its exact orientation for directional inputs.
  float close=ease(age,5,39)*(1-ease(dist,2.1f,4.2f));
  // Ease the lens in only when both fighters are visible in profile.
  // Keep space for casts, jumps and additional assailants entering the frame.
  float clear=0;
  if(!calm&&!assist&&alive<=2&&alive>0&&!curse){
   float spread=0,depth=0;
   loop(i,count)if(mob[i+1].hp){
    V d=sub(mob[i+1].p,hero.p);
    spread=max(spread,fabsf(dot(side,d)));
    depth=max(depth,fabsf(dot(toward,d)));
   }
   clear=ease(spread,.54f,1.32f)*(1-ease(depth,1.1f,3.1f))*(1-ease(dist,2.35f,5.2f))*(1-occlusion);
  }
  static float follow;
  if(age<=1)follow=0;
  follow+=(clear-follow)*(clear>follow?.072f:.149f);
  rad-=(alive==1?.68f:.94f)*follow;
  elevation-=.104f*follow;
  if(alive==1&&count>1){rad-=.71f*close;elevation-=.067f*close;}
  rad-=.65+.87f*ease(age,0,28)*(1-ease(dist,2.7f,5.6f));look=rise(look,.084f);
 if(lockedSteel.id&&frame-lockedSteel.begin<19){
 float w=pulse(frame-lockedSteel.begin,0,5,19);rad-=.33*w;
 look=between(look,rise(between(hero.p,mob[lockedSteel.id].p,.5),1.14),.16*w);}}
 
 if(state==PLAY&&count==1){

 float tight=ease(age,6,42)*(1-ease(dist,1.95f,3.6f));
 rad-=.94f*tight;elevation-=.132f*tight;}
 if(state==PLAY&&!calm){
  // A low tracking move, eased off when another enemy obscures the hero.
  float weight=(assist?.32f:1.f)*(alive>1?.36f:1.f);
  float drive=pulse(15-dash,0,7,15);
  float settle=pulse(12-landTime,0,3,12);
  float apex=altitude/1.15f;
  float swing=hero.atk?pulse(swingTime(),.04f,.43f,.89f):0;
  float tuck=(.146f*drive+.104f*apex+.079f*swing+.055f*settle)*weight;
  elevation-=tuck;
  look.y+=(.34f+.28f*weight)*apex-weight*(.084f*drive+.072f*settle);
  rad+=weight*(.36f*apex-.34f*drive-.21f*swing+.16f*settle);
  look=along(look,roll,.196f*weight*drive);
 }
 if(state==PLAY)rad=max(rad,3.17f+.34f*altitude);
 ringside(&look,&az,&rad,&elevation);
 // Check the line to the predicted blade crossing as well as the hero.
 // A third fighter can mask the parry while both heads are still clear.
 // Ease the boom up early in the windup and keep that sightline through
 // the bind. No azimuth shift, so stick direction stays consistent.
 if(state==PLAY){
  static float lift,speed;
  static int previous;
  if(age<2||frame<previous||frame-previous>3)lift=speed=0;
  if(frame!=previous){
   int id=lockedSteel.id&&frame-lockedSteel.begin<7?lockedSteel.id:threatId();
   float target=0;
   if(!calm&&!assist&&alive>1&&id>0&&id<=count&&mob[id].hp&&elevation<.62f){
    V gap=sub(mob[id].p,hero.p);
    V strike=along(rise(between(hero.p,mob[id].p,.5f),1.59f),unit(cross(gap,up)),mob[id].type==1?-.082f:.082f);
    V origin=rise(along(look,dir(az),-rad*cosf(elevation)),rad*sinf(elevation));
    V sight=sub(strike,origin);sight.y=0;
    float span=len(sight);
    V ray=unit(sight);
    for(int j=1;j<=count;j++)if(j!=id&&mob[j].hp){
     V offset=sub(mob[j].p,origin);
     float across=fabsf(dot(offset,cross(ray,up)));
     float front=span-dot(offset,ray);
     float risk=(1-ease(across,.13f,.49f))*ease(front,.16f,.60f);
     float height=clamp(.13f+atan2f(.41f,max(front,.25f)),.38f,.62f);
     target=max(target,risk*max(0.f,height-elevation));
    }
    target*=1-ease(len(gap),2.15f,3.2f);
   }
   // Limit both boom velocity and acceleration when a new attacker
   // takes priority. A rising base camera can absorb the remaining lift.
   float rate=clamp(.21f*(min(.243f,target)-lift),-.012f,.017f);
   speed+=clamp(.39f*(rate-speed),-.0038f,.0038f);
   lift=max(0.f,lift+speed);
   previous=frame;
  }
  if(!calm&&!assist)elevation+=lift*(1-ease(elevation,.39f,.78f));
 }
 // Avoid snapping backwards on a cast and snapping in again on Mirror.
 // Limit the dolly, without smoothing aim or changing either input axis.
 // In all districts keep a guard who is still falling in the
 // framing calculation. Otherwise the boom can pass through his back.
 if(state==PLAY&&count>1){
  float cover=0;
  for(int i=1;i<=count;i++)if(mob[i].fall){
   V d=sub(mob[i].p,hero.p);
   float side=fabsf(dot(d,dir(az+PI*.5f)));
   float gap=-dot(d,dir(az));
   float risk=(1-ease(side,.36f,1.38f))*ease(gap,.10f,1.f)*ease(mob[i].fall,4,25);
   cover=max(cover,risk);
  }
  elevation+=cover*max(0.f,.66f-elevation);
  rad+=cover*max(0.f,4.39f-rad);
 }
 if(state==PLAY&&!calm&&!assist){
  static float radius,tilt;static int tick;
  if(age<=1||frame<tick||frame-tick>8||!radius){radius=rad;tilt=elevation;}
  else for(int i=tick;i<frame;i++){
   radius+=clamp((rad-radius)*.186f,-.084f,.094f);
   tilt+=clamp((elevation-tilt)*.229f,-.017f,.019f);
  }
  tick=frame;rad=radius;elevation=tilt;
 }
 // Give Bashir room to pass Zayd. Keep the centre of the charge
 // visible as the player clears the lane, including the planted heel.
 if(state==PLAY&&ch==4){
  static float track,pan;
  if(age<=1)track=pan=0;
  Actor*b=mob+1;
  float anticipate=secondPhase&&b->hp&&(b->wind||b->atk);
  track+=(anticipate-track)*(anticipate?.126f:.076f);
  float bias=0;
  if(anticipate&&!assist&&!calm&&alive==1){
   float across=dot(dir(b->ang),dir(camYaw+PI*.5f));
   float depth=dot(dir(b->ang),dir(camYaw));
   bias=.217f*clamp(across*3,-1.f,1.f)*clamp(depth*2,-1.f,1.f);
  }
  pan+=clamp((bias-pan)*.14f,-.023f,.023f);
  az+=pan;
  look.y-=.105f*track;
  rad+=.765f*track;
 }
 if(state==STUDY){Pose gp=pose(0,hero.atk);az=studyAngle+gp.torso;rad=.638;look=along(gp.hand,gp.axis,-.054);elevation=.29;
 // Rise above the forearms during a rear orbit. The target follows
 // the moving grip rather than the fighter's chest.
 float rear=ease(cosf(studyAngle),-.28f,.95f);
 elevation+=.98f*rear;rad-=.103f*rear;
 if(portrait){
  az=PI+studyAngle;
  rad=wide==1?(portrait==2?2.64f:2.97f):wide==2?1.24f:.684f;
  float headHeight=portrait==1?1.545f:portrait==2?1.515f:1.587f;
  // Compose each rival at eye level above the lower legend. Portrait
  // only. The stance, guard studies and gameplay keep their own cameras.
  if(!wide&&portrait>=3&&portrait<=9){
   static const float aim[]={1.606f,1.582f,1.572f,1.621f,1.595f,1.578f,1.599f};
   static const float distance[]={.650f,.615f,.692f,.650f,.710f,.648f,.654f};
   headHeight=aim[portrait-3];rad=distance[portrait-3]+.043f;headHeight-=.012f;
  }
  look=along(rise(hero.p,headHeight),dir(0),portrait==2?.035f:.098f);
  if(wide==1){
   look=rise(hero.p,portrait==2?.776f:.851f);
   if(portrait!=2)look=along(look,dir(0),.23f);
  }
  if(wide==2)look=along(rise(hero.p,portrait==2?1.24f:1.295f),dir(0),.135f);
  if(portrait==1&&wide==2){
   float high=ease(guardPhase,1,2);
   az-=.18f*pulse(guardPhase,0,1,2);
   look=along(rise(hero.p,1.30f+.24f*high),dir(0),.244f);
   rad=1.19f+.095f*high;
  }
  elevation=wide==1?.096f:wide==2?.048f:.014f;
 }}
 if(state==TITLE){az=2.49+.56*sinf(frame*.006);rad=2.85;look=rise(hero.p,1.01);elevation=.08;}
 if(state==FINALE){
  directShot(&look,&az,&rad,&elevation);
  float kick=0;
  if(cut!=7){
   kick=pulse(age-firstBind(),-2,2,11);
   if(cut==3||cut==6)kick+=pulse(age,40,42,49);
   if(cut==6)kick+=pulse(age,62,64,71);
  }
  int hit=cuts[cut].hit;
  float power=pulse(age,hit-1,hit+2,hit+16);
  float scale=calm?0:assist?.28f:1;
  float draw=cut==7?0:pulse(age,1,firstBind()-1,firstBind()+13);
  float follow=pulse(age,hit-8,hit+10,hit+39);
  float load=pulse(age,hit-18,hit-3,hit+8);
  rad+=scale*(.038f*kick+.061f*power-(cut==2||cut==3?.31f:.54f)*draw-.19f*load+.39f*follow);
  elevation+=scale*(.091f*follow-.058f*draw);
  if(draw>0)look=between(look,meetAt(firstBind()),(cut==2||cut==3?.21f:.39f)*draw*scale);
  elevation+=scale*.009f*(power-kick);
  float lower=ease(age-hit,7,cut==7?28:51);
  float recoil=pulse(age-hit,-4,9,31)*scale;
  // Pan across the line of action without cutting away from the fall.
  look=between(look,rise(cuePosition(1,age),1.12f),.115f*recoil);
  look=between(look,rise(between(cuePosition(0,age),cuePosition(1,age),.58f),.71f),lower*.83f);
  elevation+=.19f*lower;rad+=.69f*lower;
  rad-=.19f*pulse(age-hit,-10,1,18)*scale;
 }
   if(state==TRAIL){az=0;rad=6.05;elevation=.52;look=rise(centre,.74);look.z-=1.42;}
 if(state==FREE||(state==TRAIL&&(silkCount||cutting))){
 float t=state==FREE?ease(age,0,116):0;
 float enter=state==FREE?1:ease(signalTime+cutting,0,35);
 look=between(look,rise(between(princessPos,hero.p,.34f-t*.42f),1.12+t*.39),enter);
 az=(-1.13+.36*t)*enter;rad+=(3.19-2.19*t-rad)*enter;elevation+=(.11f-elevation)*enter;}
 if(state==RAIN||state==LESSON||state==SLUICE||state==GATE){
 az=0;rad=state==RAIN?7.1:5.69;elevation=state==RAIN?.58:.39;
 look=rise(hero.p,.71);look.z-=state==RAIN?1.34:1.55;
 if(state==RAIN){look.x*=.78;float drift=sinf(PI*riverRide*.01);az=.43*drift*(run.route==3?1:-1);rad-=1.42*drift;elevation-=.32*drift;}
 if(state==LESSON){look.z=-.2;rad=5.78;elevation=.326;}
 if(state==SLUICE){rad-=.75*ease(sluiceOpen,0,70);look.y+=.56*ease(sluiceOpen,0,70);}
 }
 if(state==EXPLORE){
  float release=ease(pathTicks,0,40)*(1-ease(pathTicks,52,90));
  az=0;rad=7.45-.74*release;elevation=.456-.11*release;
  look=rise(hero.p,.84);look.x*=.68;look.z-=1.97;
  if(ch==6){rad=6.35;look.y+=.65;look.z-=.55;elevation=.28;}
  if(pathTicks){look.z-=.65*release;look.x*=1-release*.46;look.y+=.48*release;}
 }
 if(state==TRUCE)saluteCamera(&look,&az,&rad,&elevation);
 if(state==FREE)eastShot(&look,&az,&rad,&elevation);
 // Keep both fighters readable even after the prone target's health
 // reaches zero. The envelope is evaluated in simulation time, so skipped
 // draws don't change the motion. Retain stick-relative azimuth.
 if(state==PLAY&&!calm){
  float strength=0;V floorLook=look;
  loop(i,count+1){
   Ground*g=ground+i;
   if(!g->time||(g->dead&&!((lastLow&&ground[0].low==i)||(!i&&defeatHold))))continue;
   float weight=ease(g->time,2,31)*(1-ease(g->rising,4,29));
   if(i)weight*=1-ease(len(sub(hero.p,mob[i].p)),2.1f,3.6f);
   if(weight<=strength)continue;
   strength=weight;
   if(i)floorLook=rise(between(hero.p,mob[i].p,.53f),.55f);
   else floorLook=rise(between(centre,hero.p,.37f),.62f);
  }
  if(strength>0){
   float close=alive<=1?1.f:.48f;
   look=between(look,floorLook,strength*close);
   elevation+=strength*(max(elevation,.76f)-elevation);
   rad+=strength*close*(3.78f-rad);
  }
 }
 skyAngle=az;
 eye=rise(along(look,dir(az),-rad*cosf(elevation)),rad*sinf(elevation));
 if(state==PLAY){look=rise(look,(calm?0.f:assist?.25f:1.f)*(frameKick+.0021f*shake*sinf(frame*2)));}
 view=unit(sub(look,eye));right=unit(cross(view,up));top=cross(right,view);
#if !defined(FIT_CAMERA) && !defined(PREPARE_DUELS)
 // A translation in camera space retains the original horizon and sightline.
 if(state==FINALE&&cut>=0&&cut<7&&age>=0&&age<cuts[cut].end&&!calm){
  const short *offset=framing[cut][age];
  float factor=assist?.00028f:.001f;
  eye=along(along(eye,view,-offset[0]*factor),top,offset[1]*factor);
 }
 for(int m=-1;m<=4;m++){bindMode(m>=3?m+5:m);glUniform3fv(loc[1],1,&eye.x);glUniform3fv(loc[2],1,&right.x);glUniform3fv(loc[3],1,&top.x);glUniform3fv(loc[4],1,&view.x);glUniform1f(loc[5],lens);}
#endif
}
V project(V p){V d=sub(p,eye);float z=dot(view,d);return v(480+270*lens*dot(d,right)/z,270-270*lens*dot(d,top)/z,z);}
void effects(){
 orderLight();
 if(state!=FINALE)sorcery();else finishingLight();
 loop(i,count+1){Actor*a=&mob[i];if(!a->hp&&!a->fall)continue;if(state==FINALE&&i&&i!=fallen)continue;
 V p=rise(state==FINALE?cuePosition(i!=0,age):a->p,.024);
 groundedShade(i);
 if(!i&&state!=FINALE&&state!=STUDY&&state!=FREE&&state!=TRUCE){
  // The copper-inlaid guard mark rests on the paving. Its inner
  // arc contracts with the parry window. The point marks facing.
  if(state!=PLAY||assist)ring(p,.62,.026,0,TAU,JADE,210,32);
  if(guard&&state==PLAY){
   float heading=hero.ang,part=guard/(assist?19.f:16.f);
   float width=.26f+.62f*part;
   V d=dir(heading),edge=dir(heading+PI/2);
   V mid=along(p,d,.764f);
   ring(p,.699f,.047f,heading-.89f,heading+.89f,0x132126,188,22);
   ring(p,.710f,.024f,heading-width,heading+width,JADE,235,20);
   plane(along(mid,d,.087f),along(mid,edge,.046f),along(mid,d,-.066f),along(mid,edge,-.046f),zero,0xf9d189,244);
  }else if(state==PLAY&&!assist&&answerTicks>0)
   ring(p,.62,.018,hero.ang-.86f,hero.ang+.86f,JADE,190,16);
  else if(guard)ring(rise(p,.91),.89,.06,0,TAU,JADE,235,36);
 }
 else if(state==PLAY&&a->wind){
 float f=1-a->wind/(float)steelWind(a);ring(p,.61,.068,0,TAU*f,RED,247,28);
 ring(p,2.18,.064,a->ang-1.13,a->ang+1.13,0xff4324,180,23);
 ring(p,.6,1.54,a->ang-1.13,a->ang+1.13,0xff2600,50*f,16);
 V gl=swordTip[i];loop(j,2){V big=mul(j?right:top,.162),small=mul(j?top:right,.019);
 plane(add(gl,big),add(gl,small),sub(gl,big),sub(gl,small),zero,0xffba5f,225);}}
 }
  loop(i,350){Spark*s=&sparks[i];if(!s->life)continue;
 if(state!=PAUSE)s->life--;V base=s->p;
 if(state!=PAUSE){s->vel=mul(rise(s->vel,-.0049f),.955f);s->p=add(s->p,s->vel);}
 // Orient the camera-facing taper across the projected trajectory.
 V span=cross(view,s->vel);float r=.0014f+.0022f*min(1.f,s->life*.1f);
 V w=mul(unit(span),r);
 V tail=along(base,s->vel,-.53f);
 plane(tail,sub(s->p,w),along(s->p,s->vel,.08),add(s->p,w),zero,s->c,min(255,s->life*29));}
 roseEffects();westEffects();eastEffects();waypoints();districtMarks();flush(2,0);cinderPass();
}
#include "interface.h"
#include "journeyui.h"
#include "pledgeui.h"
#include "cabinet.h"
#include "hearth.h"
#include "focus.h"
static int studioWeapon;
// The paving sits over a continuous stone base. Draw that base last
// with a strict depth test so the tilework still wins every depth tie.
// The sky then shades only the untouched pixels between the arches.
// The narrow windows are registered to the tower panorama, including
// its yaw offset. Keep the depth test at the far plane so the gate,
// flags, Layla and Zayd all occlude the reply naturally.
static float eveningDrift(void){return 34*(sinf(skyAngle)-sinf(.68f));}
static void quietSky(void){
 // Light the skyline from the full moon reflected in the tower floor.
 // Reflect the camera pan on both layers. A crossfade masks the skyline
 // change under the bell close-up. Keep the sky behind the parapet.
 float fade=ease(age,17,79);
 if(fade<=0)return;
 glEnable(GL_BLEND);
 float dx=eveningDrift();
 // Extend the outer cloud bank beyond even the largest pan without
 // stretching the moon. The black letterbox begins at 51 screen units.
 rect(-326+dx,0,1140,719.5f,0xf3f6ff,255*fade,0,0,1140.f/1240,1);
 rect(814+dx,0,220,719.5f,0xf3f6ff,255*fade,1140.f/1240,0,100.f/1240,1);
 flush(3,sky[1]);
 loop(i,137){
  unsigned q=rcHash(4417u+1531u*i);
  float x=dx+180+(q%794),y=51+((q>>11)%164);
  if(x-dx<185||(x-dx<582&&y>104)||(x-dx<663&&y>157))continue;
  float d=x-dx-732.f;
  if(d*d+(y-112)*(y-112)<1600)continue;
  float k=((q>>20)&255)/255.f;
  float shine=calm?1:.84f+.16f*sinf(i+age*.043f);
  uiGem(x,y,.51f+.71f*k,.65f+1.02f*k,0xfff4d8,fade*(84+145*k)*shine);
 }
 flush(5,0);glDisable(GL_BLEND);
}
// The right-hand court arch frames the same moon on the final page.
// Each row follows the masonry and Layla's veil in the portrait.
static void lastArch(void){
 static const short edge[][3]={
 {4,790,808},{11,763,835},{18,746,845},{26,740,858},{34,731,865},
 {44,720,873},{58,714,878},{77,704,881},{96,704,881},{111,703,883},
 {122,691,891},{144,693,899},{165,694,904},{191,696,912},
 {224,701,910},{256,704,910},{295,706,910},{336,718,909},{380,750,907},{396,758,904}};
 for(int i=1;i<sizeof(edge)/sizeof(*edge);i++){
  const int a[]={0,0,1,0,1,1},b[]={1,2,2,1,2,1};
  loop(j,6){
   const short *row=edge[i-1+a[j]];
   float x=row[b[j]],y=row[0];
   put(v(x,y,0),zero,0xefedff,255,(x-15)/920.f,(y+4)/517.5f);
  }
 }
 // Two slivers of sky remain visible through the smaller arches.
 static const short spans[][3]={
  {35,538,554},{40,526,566},{45,517,577},{50,512,561},
  {61,501,538},{80,493,520},{99,488,507},{119,488,493}};
 for(int i=1;i<8;i++){
  const int a[]={0,0,1,0,1,1},b[]={1,2,2,1,2,1};
  loop(j,6){
   const short *row=spans[i-1+a[j]];
   float x=row[b[j]],y=row[0];put(v(x,y,0),zero,0xdbedff,255,(x-15)/920.f,(y+4)/517.5f);
  }
 }
 for(int y=42;y<397;y+=2){
  float x=y<108?954:y<151?950:y<184?947:y<235?943:y<377?941:946;
  rect(x,y,960-x,2,0xd2e5ff,255,.93f,(y+4)/517.5f,(960-x)/920,2/517.5f);
 }
 flush(3,sky[1]);
}
static void answerWindows(void){
 if(state!=FREE||ch!=6||age<416||!savedHomes())return;
 glEnable(GL_BLEND);
 
 const float offset=eveningDrift();
 loop(i,2){
  int t=age-(i?514:486);
  if(!(run.lights&(i?COURT:ARCH))||t<0)continue;
  float w=ease(t,0,calm?20:8);
  float flare=calm?0:pulse(t,0,9,38);
  float x=(i?526:202)+offset,y=i?267:313;
  loop(j,9){
   float a=(j+1)/9.f;
   inkOval(x,y,a*(33+19*flare),a*(35+15*flare),0xffa038,w*(1-a)*(37+14*flare));
  }
  loop(j,2){
   float u=x+(j?3:-3);
   inkOval(u,y-6,2,3,0xffe192,251*w);
   box(u-2,y-6,4,13,0xffdf79,255*w);
   box(u-1,y-5,2,11,0xfff9dd,255*w);
  }
  if(flare>0)inkOval(x,y,39*flare,1.1,0xffde83,100*flare);
 }
 flush(5,0);glDisable(GL_BLEND);
}
static void background(void){
 glDepthFunc(GL_LESS);subfloor();glDepthFunc(GL_LEQUAL);
 glDepthRangef(1,1);
 if(ch==2){
  rect(-116+88*sinf(skyAngle),-64,1192,640,0x939ec0,state==FINALE?119:123,0,0,1,1);flush(7,sky[stage]);
 }else if(state==FINALE){
  float snap=calm||assist?0:pulse(age-cuts[cut].hit,-9,0,18);
  int base=ch==1?0x615b9b:ch==3?0x7796a7:0xa2929b;
  int fade=(int)(snap*27);
  rect(-116+88*sinf(skyAngle),-64,1192,640,base-0x010101*fade,180,0,0,1,1);flush(7,sky[stage]);
 }else{
 rect(-116+88*sinf(skyAngle),-64,1192,640,state==PLAY?(ch==1?0x8077b8:ch==3?0xa8ceda:0xbab9ca):ch==1?0x968cda:ch==3?0xd3ffff:0xe8e8f0,255,0,0,1,1);flush(3,sky[stage]);if(ch==6&&state==FREE){quietSky();answerWindows();}}
 glDepthRangef(0,1);
}
static void releaseDepth(void){
#ifdef __linux__
 typedef void (*Drop)(GLenum,GLsizei,const GLenum*);
 extern void (*eglGetProcAddress(const char *))(void);
 static Drop drop;
 static GLenum which;
 static int checked;
 if(!checked){
  checked=1;
  if(strstr((const char*)glGetString(GL_EXTENSIONS),"GL_EXT_discard_framebuffer")){
   drop=(Drop)eglGetProcAddress("glDiscardFramebufferEXT");
   GLint fbo;glGetIntegerv(GL_FRAMEBUFFER_BINDING,&fbo);
   which=fbo?GL_DEPTH_ATTACHMENT:0x1801; // GL_DEPTH_EXT
  }
 }
 if(drop)drop(GL_FRAMEBUFFER,1,&which);
#endif
}
void render(){
 studioWeapon=-1;
 glDepthMask(1);
 // Keep the primary target untouched until the reflected pass is complete.
 if(ch!=2||(state!=PLAY&&state!=FINALE))glClear(GL_DEPTH_BUFFER_BIT|GL_COLOR_BUFFER_BIT);
 if(state==FORGE&&!winchJob){showSmith();return;}
 if(state==STUDY&&armory>=0){showArsenal();return;}
 camera();
 static int currentRain=-1;
 int withRain=(ch==2&&state!=TITLE&&state!=ENDING&&state!=STUDY);
 if(withRain!=currentRain){
  currentRain=withRain;
  loop(i,11)if(courtGrade[i]>=0){glUseProgram(programs[i]);glUniform1f(courtGrade[i],withRain);}
  glUseProgram(shader);
 }
 glDisable(GL_BLEND);glDisable(GL_DEPTH_TEST);
 if(state==ENDING||state==TITLE){rect(0,0,960,540,state==ENDING?0xc6d9ff:WHITE,255,0,0,1,1);flush(3,sky[4]);if(state==ENDING)lastArch();glEnable(GL_BLEND);hud();titleNotice();return;}
 wetReady=0;
 int duel=state==PLAY||state==FINALE;
 int mirrored=ch==2&&duel;
 if(mirrored){
  nearDetail=0;deferLegs=1;arrange();
  // Prepare the two costumes while submitting the mirrored scene.
  fitCrowd();
  if(!num)reflectDuel();else if(testing){printf("Reflection batch conflict %d\n",num);exit(5);}
  glClear(GL_DEPTH_BUFFER_BIT|GL_COLOR_BUFFER_BIT);
 }
 // The opaque bars cover 38/540 at each edge during the finish.
 // Scissor only the main target, after the reflection FBO and before UI.
 if(state==FINALE){glEnable(GL_SCISSOR_TEST);glScissor(0,49,1280,622);}
 int studio=state==STUDY&&portrait;
 int aa=studio&&highRes();
 if(aa){glBindFramebuffer(GL_FRAMEBUFFER,metalFbo);glViewport(0,0,2560,1440);glClear(GL_DEPTH_BUFFER_BIT|GL_COLOR_BUFFER_BIT);}
 int refocus=((state==FREE&&age>=114&&age<404)||(state==TRUCE&&((age>=66&&age<164)||age>=240)))&&focusCourt();
 if(studio){
  rect(-265+183*sinf(skyAngle),-89,1490,760,WHITE,255,0,0,1,1);flush(7,sky[stage]);
  if(wide==1){
   glEnable(GL_DEPTH_TEST);
   loop(i,64){
    V x=along(hero.p,dir(TAU*i/64.f),5.8f),y=along(hero.p,dir(TAU*(i+1)/64.f),5.8f);
    put(hero.p,up,0xf5d8b5,255,0,0);
    put(x,up,0x826c67,0,(x.x-hero.p.x)/2,(x.z-hero.p.z)/2);
    put(y,up,0x826c67,0,(y.x-hero.p.x)/2,(y.z-hero.p.z)/2);
   }
   glEnable(GL_BLEND);flush(1,stone);glDisable(GL_BLEND);
  }
 }else if(!duel){
 glEnable(GL_DEPTH_TEST);nearDetail=0;scenery=1;court();roseCourt();westCourt();eastCourt();scenery=0;
 if(refocus){background();releaseCourt();}
 }
 glEnable(GL_DEPTH_TEST);nearDetail=state==STUDY;
 if(!mirrored){deferLegs=state==PLAY||state==FINALE;arrange();}
 fieldPass=(state==PLAY||state==FINALE);actorKey(1);
 recording=shadowFbo&&(studio||(state==FREE&&age<114));
 if(ch==6&&run.chapter>=7&&(state==FREE||state==TRAIL||state==CLEAR)){
 V h=princessPos;
 float freeing=state==FREE?1:cutting?ease(cutting,10,38):0;
 if(state==FREE)h=along(h,v(.06,0,.25),ease(age,0,87));
 float face=PI-.51f;
 float toward=yaw(sub(hero.p,princessPos));
 face+=wrap(toward-face)*(1-ease(len(sub(hero.p,princessPos)),2.2f,4.f))*(state==FREE?1-ease(age,0,34):1);
 if(state==FREE)face+=wrap(yaw(sub(hero.p,h))-face)*ease(age,98,159);
 if(state==FREE)face+=wrap(-.31f-face)*ease(age,384,447);
 dressPos=h;dressYaw=face;dressFreedom=freeing;}
 if(!mirrored)fitCrowd();
 if(state==FREE&&ch==6&&run.chapter>=7&&figure[0].active&&!unseenRoyal(0)&&!unseenRoyal(1)&&!unavailable&&(opened||openAtelier())){
  finishHand(0);finishHand(1);dressingRoyals=fittingPair=1;
  loop(i,LANES)SDL_SemPost(atelierCPU[i].start);
 }
 startBoots();
 if(state==STUDY&&portrait==2)princess(hero.p,0,1);
 else if(state==STUDY&&portrait>=3)fighter(1);
 else loop(i,count+1)fighter(i);
 submitBoots();finishCrowd();orderCase();
 if(ch==6&&run.chapter>=7&&(state==FREE||state==TRAIL||state==CLEAR))princess(dressPos,dressYaw,dressFreedom);
 dressingRoyals=0;
 
 flush(0,brocade);
 if(recording){
  V center=studio?hero.p:state==FREE?between(hero.p,princessPos,.5f):between(cuePosition(0,age),cuePosition(1,age),.5f);
  seal(rise(center,studio&&!wide?1.54f:.98f),studio?(wide?1.34f:.56f):2.35f);
 }
 if(state!=FREE){
  // Portraits populate slot 1 independently of the encounter count.
  loop(i,N+1)if(figure[i].active&&!(state==LESSON&&i)){
   int base=num;
   if(studio&&!wide)continue;
   mountSaif(figure[i].hand,i,state==STUDY?2:state==FINALE?1:0);
   floorMesh(i,base);
   if(i&&i==litOpponent)lightGrip(base,1);
   if(studio&&num>base)studioWeapon=i;
  }
  if(num)lightMetal(keyStrength,strikePoint);
 }
 // Front-to-back for opaque combat. The water, carving and mosaic
 // never shade samples already covered by the nearer fighters.
 if(duel){
  scenery=1;court();roseCourt();westCourt();eastCourt();scenery=0;
 }
 if(!studio&&!refocus)background();
 glDepthMask(0);glEnable(GL_BLEND);
 if(!studio)effects();
 else if(wide==1){
  if(portrait==2)penumbra(rise(hero.p,.012f),v(.76,0,0),v(0,0,.73),212,26);
  else groundedShade(portrait==1?0:1);
  flush(2,0);
 }
 fieldPass=0;actorKey(0);
 if(aa){
  glDisable(GL_BLEND);glDisable(GL_DEPTH_TEST);glBindFramebuffer(GL_FRAMEBUFFER,0);
  glViewport(0,0,1280,720);rect(0,0,960,540,WHITE,255,0,1,1,-1);flush(3,metalColor);glEnable(GL_BLEND);
 }
 if(state==FINALE)glDisable(GL_SCISSOR_TEST);
 glDisable(GL_DEPTH_TEST);releaseDepth();frameShade();if(state==TRUCE||(state==PLAY&&accordWait))uiSignal();else if(!roseHud())hud();}
void capture(int n){
 static unsigned char pixels[1280*720*4];char path[72];
 glReadPixels(0,0,1280,720,GL_RGBA,GL_UNSIGNED_BYTE,pixels);
 sprintf(path,"/tmp/atlas%d.raw",n);FILE*f=fopen(path,"wb");if(f){fwrite(pixels,1,sizeof pixels,f);fclose(f);}}

int aimTo(V d){
 float x=dot(unit(d),dir(camYaw+PI/2)),z=dot(unit(d),dir(camYaw));
 return (fabsf(x)>.382f?(x>0?RIGHT:LEFT):0)|(fabsf(z)>.382f?(z>0?UP:DOWN):0);
}
int control(int role,int phase){
 if(role&&state==PLAY&&ground[0].time)return (old&B)?0:B;
 if(role&&state==PLAY&&lowTarget()&&!guardWindow())return (old&A)?0:A;
 if(!role)return (frame%9?0:A)|(frame%30==phase?X:0);
 if(state!=PLAY)return state==FINALE&&age>32?A:0;
 int k=0;
 if(role==2&&hero.hp<65&&potions)k|=Y;
 if(role==3&&focus>=30&&curse&&curse>=35)k|=L;
 if(curse&&magicType>=3)return k|reactToField();
 if(curse&&magicType==2&&curse<28&&!leap)k|=SEL;
 if(curse&&magicType==1&&curse<23&&len(sub(hero.p,rune))<1.65f&&!dash){
  return k|B|aimTo(len(hero.p)>3.f?mul(hero.p,-1):v(1,0,0));
 }
 if(guardWindow()&&!guard&&!recover){
  return k|((role==4)?(B|RIGHT):X|aimTo(sub(mob[threatId()].p,hero.p)));
 }
 int id=0;float best=100;
 for(int n=1;n<=count;n++){
  if(!mob[n].hp||heldBack(n))continue;
  float score=len(sub(mob[n].p,hero.p));
  if((ch==0||ch==2)&&n==1&&!exposed)score+=10;
  if(score<best)best=score,id=n;
 }
 if(id){
  V d=sub(mob[id].p,hero.p);
  if(len(d)>1.69f)k|=aimTo(d);
  else if((frame%6==0)&&((ch!=2&&ch!=0)||id>1||exposed))k|=A;
 }
 return k;
}
int bot(){
 if(state==CLEAR||state==LOST)return age==6?A:0;
 if(state!=PLAY)return 0;
 return control(2,0);
}
#include "trials.h"
#include "validation.h"
#include "specials.h"
#include "jurycheck.h"
#include "views.h"
#include "cast.h"
#include "nourclock.h"
static int timing[20],samplesAt[20];
int main(int argc,char**argv){
 setbuf(stdout,NULL);testing=argc>1;
 if(testing&&!strcmp(argv[1],"checks"))return checks();
 if(testing&&!strcmp(argv[1],"jury"))return juryCheck();
 if(SDL_Init(SDL_INIT_VIDEO|SDL_INIT_GAMECONTROLLER)){puts(SDL_GetError());return 1;}
 SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK,SDL_GL_CONTEXT_PROFILE_ES);
 SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION,2);SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION,0);
 SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE,24);SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER,1);
 SDL_Window*w=SDL_CreateWindow("The Rose of Alhamra",0,0,1280,720,SDL_WINDOW_OPENGL|SDL_WINDOW_FULLSCREEN_DESKTOP);
 if(!w){puts(SDL_GetError());return 2;}SDL_GLContext context=SDL_GL_CreateContext(w);
 if(!context){puts(SDL_GetError());return 3;}
 SDL_GL_SetSwapInterval(1);SDL_ShowCursor(0);SDL_DisableScreenSaver();
 int width,height;SDL_GL_GetDrawableSize(w,&width,&height);
 printf("%s / %s / %dx%d\n",glGetString(GL_RENDERER),glGetString(GL_VERSION),width,height);glViewport(0,0,width,height);
 setup();pad=SDL_GameControllerOpen(0);printf("pad %s\n",pad?SDL_GameControllerName(pad):"none");
 if(!SDL_InitSubSystem(SDL_INIT_AUDIO))audio();
 if(!testing)readSettings();
 loadGame();titleScreen();loadVows();music(0);
 if(testing&&!strcmp(argv[1],"views"))return districts(w);
 if(testing&&!strcmp(argv[1],"steel"))return inspectSteel(w);
 if(testing&&!strcmp(argv[1],"ember"))return inspectEmbers(w);
 if(testing&&!strcmp(argv[1],"cast"))return inspectCast(w);
 int spar=testing&&!strcmp(argv[1],"spar");
 int drill=testing&&!strcmp(argv[1],"drill");
 int reel=testing&&!strcmp(argv[1],"reel");
 int realRun=testing&&!strcmp(argv[1],"journey");
 int snap=testing&&!strcmp(argv[1],"preview"),bench=testing&&!strcmp(argv[1],"bench"),verify=realRun||(testing&&!strcmp(argv[1],"verify"));
 CutClock cutClock={0};
 double debt=0;int n=0,hist[251]={0},wins=0;double freq=SDL_GetPerformanceFrequency(),last=SDL_GetPerformanceCounter()/freq,epoch=last,next=last;
 while(!quit){
 SDL_Event event;while(SDL_PollEvent(&event))if(event.type==SDL_QUIT)quit=1;
 int k=controls();if((k&8192)&&(state==PLAY||state==LESSON))k|=SEL;
 if(pad&&!testing&&(state==PLAY||state==STUDY)){
 float stick=SDL_GameControllerGetAxis(pad,SDL_CONTROLLER_AXIS_RIGHTX)/32768.f;
 if(fabsf(stick)>.17){if(state==STUDY)studyAngle+=stick*.04;else camYaw+=stick*.04;}}
 if(testing){
 if(spar){
 if(n==0){run=fresh;startFight();hero.p=v(0,0,1);mob[1].p=v(0,0,-.62);mob[1].delay=140;mob[1].hp=mob[1].maxhp=800;camYaw=1.39;}
 k=bot();if(n>=200)break;}
 if(drill){
 if(!n){run=fresh;startFight();hero.p=v(0,0,1);mob[1].p=v(0,0,-.66);mob[1].delay=4;mob[1].hp=900;camYaw=1.29;}
 k=mob[1].wind==5?X:n==84?B|RIGHT:n==124?B|DOWN:n==166?B|LEFT:0;
 if(n>195){printf("Drill counters %d\n",parries);if(!parries)return 83;break;}}
 if(reel){
 if(!n){run=fresh;cycleCuts=1;watchCut(0);}
 if(state==STUDY){if(ch!=6||cycleCuts)return 85;break;}
 k=0;}
 if(snap){
 if(!n){run=fresh;titleScreen();}
 k=n==2||n==112||n==134||n==136||n==138||n==160||n==162||n==164?X:n==8||n==61?Y:n==19||n==70?A:n==49||n==123||n==149||n==178?UP:0;
 if(n==200){run.chapter=2;startFight();}
 if(n>=200)k=bot();
 if(n==533)break;}
   if(bench){
 int j=n%300;
 if(!j){if(n>=2100)break;int ids[]={0,1,2,3,4,5,6};run=fresh;run.chapter=ids[n/300];startFight();
 loop(i,count)mob[i+1].hp=mob[i+1].maxhp=100000;
 memset(hist,0,sizeof hist);maxThreat=maxOverlap=recordHit=peak=0;epoch=last;}
 k=n%9?0:A;camYaw+=.009;hero.hp=125;}
 if(verify){if(!n){unitTrials();motionTrials();}k=trialInput();
 if(state==ENDING){loadGame();printf("rescue checkpoint %d, %d victories, %d retries, %d mirrors, %d rifts\n",run.chapter,wonTrials,rests,returned,phased);
 wins=(wonTrials==7&&run.chapter==8&&!saveError&&cutMask==127);break;}
 if(n>18000){printf("timeout state=%d ch=%d trail=%d pos=%.2f %.2f menu=%d hp=%d\n",state,ch,trail,hero.p.x,hero.p.z,menu,hero.hp);break;}}
 }
  update(k);score();
 halfSpeed=!testing&&((state==FINALE&&((replay&&(k&R))||(!calm&&age>=cuts[cut].hit-5&&age<cuts[cut].hit+16)))||
 (state==PLAY&&!calm&&((lastLow&&guardExit>50)||defeatHold>30)));
 if(!testing&&state==FINALE){
  advanceCut(&cutClock,k);
  debt=0;
 }else cutClock=(CutClock){0};
 if(!testing&&debt>=1&&(state==PLAY||state==FREE||state==TRUCE)){
  // Pose history belongs to the 60 Hz combat clock. Without this
  // solve, two updates in one render discard the parry's first arc.
  if(state==PLAY){skipLegMesh=1;arrange();skipLegMesh=0;}
  int former=state;debt-=1;update(k);
  if(former==FREE||former==TRUCE)score();
 }
 if(!verify||realRun){render();
 if(spar&&(n==15||n==28||n==140))capture(n+1200);
 if(drill&&(n==87||n==92||n==98||n==130||n==173||(lockedSteel.ready&&frame==lockedSteel.begin)))capture(n+400);
 if(snap&&(n==5||n==12||n==40||n==46||n==24||n==51||n==65||n==106||n==119||n==128||n==142||n==153||n==171||n==181||n==254||n==324))capture(n);
 if(snap&&state==FINALE&&(age==16||age==35||age==59||age==80))capture(500+age);
  SDL_GL_SwapWindow(w);
 next+=(halfSpeed?2.:1.)/60;double now=SDL_GetPerformanceCounter()/freq,delay=next-now;
 if(delay>.001)SDL_Delay((Uint32)(delay*1000));if(delay<-.04)next=now;
 now=SDL_GetPerformanceCounter()/freq;int delta=(now-last)*1000+.5;if(!testing&&state==FINALE)tallyCut(&cutClock,now-last);else if(!testing){debt+=(now-last)*(halfSpeed?30.:60.)-1.;debt=clamp(debt,-.8,2.0);}last=now;
 if(reel||realRun)hist[min(250,delta)]++;
 if(realRun&&state<20){timing[state]+=delta;samplesAt[state]++;}
 if(bench){hist[min(250,delta)]++;if(n%300==299){int p95=0,sum=0;loop(j,251){sum+=hist[j];if(sum>=285){p95=j;break;}}
 printf("%s | %d foes %.2f fps p95 %d ms peak %d vertices concurrent windups %d final 12 ticks %d multi-hit %d GL %x\n",places[ch],count,300/(now-epoch),p95,peak,maxThreat,maxOverlap,recordHit,glGetError());}}}
 n++;}
 reportFit();
 printf("Redirects %d\n",redirects);
 printf("Edge frames %d adjusted %d own %d other %d floor %d body overlap %d max intrusion %.4f min height %.4f\n",testedEdges,adjustments,ownFaults,piercing,groundFaults,overlaps,worstDepth,lowestPoint);
 printf("Enemy responses %d high %d low %d heavy %d\n",reactions,highHits,lowHits,heavyHits);
 if(reel||realRun){int t=0;loop(j,251){t+=hist[j];if(t*100>=95*n){printf("95th percentile render interval %d ms\n",j);break;}}}
 if(reel)printf("Finisher playback %.2f FPS\n",n/(last-epoch));
 if(realRun)loop(q,20)if(samplesAt[q])printf("State %d frames %d mean %.1f ms\n",q,samplesAt[q],timing[q]/(float)samplesAt[q]);
 if(realRun)printf("Rendered campaign %.2f FPS\n",n/(last-epoch));printf("boss mask %x\n",cutMask);printf("cue mask %x\n",scoreSeen);printf("weapon contacts %d counters %d\n",landed,parries);printf("end frames=%d wins=%d GL=%x\n",n,wins,glGetError());closeAtelier();SDL_GL_DeleteContext(context);SDL_DestroyWindow(w);SDL_Quit();return verify&&!wins?4:0;
}
