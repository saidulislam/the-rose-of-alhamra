// The steel uses its own program. Draw each visible weapon once, in one
// depth-tested batch after the sleeves. No bloom or screen-space decals.
static GLuint billets;
static GLint sunLoc,hitLoc;
static const char *metalVS=
"attribute vec3 p,n;attribute vec4 tint;attribute vec2 st;"
"uniform vec3 eye,rt,vert,fw; uniform float f; uniform vec4 glint;"
"varying mediump vec3 N,D; varying mediump vec4 albedo; varying highp vec2 coord; varying mediump float flash;"
"void main(){vec3 d=p-eye;float z=dot(fw,d);gl_Position=vec4(dot(rt,d)*f*.5625,dot(vert,d)*f,z*1.004-.24,z);"
"albedo=tint;coord=st; N=n;D=-d;vec3 s=p-glint.xyz; flash=glint.w/(1.+14.*dot(s,s));}";
static const char *metalFS=
"uniform lowp float rainCourt;"
"precision highp float;uniform sampler2D image; uniform vec3 daylight;"
"varying mediump vec3 N,D; varying mediump vec4 albedo; varying highp vec2 coord; varying mediump float flash;"
"void main(){vec3 v=normalize(D),n=normalize(N);if(dot(v,n)<0.)n=-n;"
"vec3 r=reflect(-v,n);vec3 c=albedo.rgb;"
"float grain=0.,foil=0.,hot=0.;"
"if(albedo.a<.9939){vec3 tex=texture2D(image,coord).rgb;grain=tex.r-.5;foil=tex.g; hot=tex.b-.5;"
"c*=1.+grain*.43+hot*.095;vec3 inlay=albedo.a>.99?vec3(1.,.714,.305):albedo.a>.986?vec3(.75,.89,.96):vec3(.94,.53,.25);"
"if(albedo.a<.982)foil=0.;c=mix(c,inlay,foil);}"
"float facing=clamp(dot(n,v),0.,1.);"
"float patina=0.;"
"if(albedo.a>.994){vec2 g=coord*vec2(1.17,14.);"
"patina=texture2D(image,fract(g)).a-.5;float fine=texture2D(image,fract(g*.31)).a-.5;"
"c*=.94+.45*patina+.32*fine;grain+=.45*patina+.3*fine;}"
"float window=dot(r,vec3(.46,.78,-.42))+.06*grain;"
"float soft=smoothstep(-.62,.48,window);"
"float strip=exp(-abs(window-.48)*21.)+.62*exp(-abs(window+.42)*32.);"
"float horizon=exp(-abs(r.y-.04)*8.);"
"float lateral=.63+.37*sin(r.x*12.+r.z*9.);"
"vec3 sky=mix(vec3(.34,.28,.265),vec3(.91,1.03,1.19),soft);"
"vec3 reflected=sky+daylight*(strip*.69+horizon*lateral*.61);"
"reflected*=.80+.20*smoothstep(-.5,.6,r.x)+.17*sin(r.x*27.+r.y*9.)*smoothstep(.08,.8,abs(r.x));"
"vec3 spec=daylight*1.02*pow(max(0.,dot(r,vec3(.463,.815,.35))),38.);"
"vec3 lit=c*(.18+.85*reflected)+spec*(.23+c*.8)+.055*pow(1.-facing,3.);"
"if(albedo.a>.994&&albedo.a<.998){lit=c*(.29+.55*facing+.51*max(n.y,0.))*(1.+.57*patina)+vec3(.92,.77,.68)*.18*pow(max(0.,dot(r,vec3(.4,.74,.54))),8.)+spec*.13;}"
"lit+=vec3(1.,.69,.31)*flash*(.26+.65*facing);if(rainCourt>.5&&albedo.a<.9939){"
"float edge=clamp((c.r+c.g+c.b-.72)*.56,0.,1.);"
"lit+=vec3(.18,.23,.26)*edge+vec3(.08,.078,.066)*strip;}"
"gl_FragColor=vec4(lit,1.);}";
// Texture coordinates measure the full length and the cross-section of the
// blade. The water pattern and inlay remain fixed when the blade rolls.
static float wireLine(float d,float w){return 1-ease(fabsf(d),w*.47f,w);}
static void makeSteel(void){
 static Uint8 map[128][2048][4];unsigned seed=60821;
 loop(y,128)loop(x,2048){
  float u=(x+.5f)/2048.f,v0=(y+.5f)/128.f;
  float wave=61*v0+4*sinf(23*u+v0*6)+2*sinf(74*u+v0*4)+sinf(121*u+12*v0);
  float band=sinf(wave*1.45f+.89f*sinf(wave*.71f))+sinf(wave*2.41f);
  float polished=1-ease(v0,.03,.165);
  seed=1664525u*seed+1013904223u;
  float fiber=(seed>>12)/1048576.f-.5f;
  float grain=(.135f*band+.058f*sinf(205*v0+5*sinf(31*u)))*(1-.92f*polished)+.081f*fiber;
  // Fine gilded interlace at the throat, with a pointed terminal and two
  // narrow chasing lines around the longitudinal fuller.
  float s=(v0-.591f),a=fabsf(s),foil=0;
  float envelope=1-ease(u,.164f,.245f);
  float lines=wireLine(a-.147f,.012f)*ease(u,.016f,.023f)*(1-ease(u,.61f,.65f));
  float z=(u-.036f)*TAU*10.6f;
  float lobes=.105f*sinf(z)*envelope;
  float bud=wireLine(a-fabsf(lobes),.015f)*envelope;
  float gilt=wireLine(a-.105f*envelope,.010f)*envelope;
  float central=wireLine(a-.044f*(1-cosf(z*2))*.50f,.011f)*envelope;
  float rx=(u-.056f)*20.5f,rr=sqrtf(rx*rx+s*s),angle=atan2f(s,rx);
  if(rr<.34f){
   bud=gilt=central=lines=0;
   foil=wireLine(rr-.265f,.021f)+wireLine(rr-.182f-.051f*cosf(8*angle),.022f)+wireLine(rr-.107f,.018f)+wireLine(rr,.064f);
   grain-=.11f;
  }
  if(u>.015f)foil=max(foil,max(lines,max(central,max(bud,gilt))));
  float scratch=wireLine(sinf(451*u+2.3f*v0)+.79f,.035f)*wireLine(sinf(137*u+12*v0),.49f);
  map[y][x][0]=clamp((.5f+grain)*255,0,255);
  map[y][x][1]=clamp(foil*255,0,255);
  map[y][x][2]=clamp(128+96*fiber+140*scratch,0,255);
  map[y][x][3]=clamp(127+184*fiber+12*sinf(14*v0+220*u)+31*sinf(43*v0+sinf(88*u))+17*band,0,255);
 }
 billets=texture(2048,128,map,GL_RGBA,1);
 glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_CLAMP_TO_EDGE);
 glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_CLAMP_TO_EDGE);
 bindMode(6);sunLoc=glGetUniformLocation(shader,"daylight");hitLoc=glGetUniformLocation(shader,"glint");
}
