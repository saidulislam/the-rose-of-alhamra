// Rain Court. All decoration follows simulation ticks. No random draws here:
// a recorded duel must play identically with and without scenery.
static int rcState(void){return state==PAUSE?paused:state;}
static int rcVisible(V p,float r){
 V d=sub(p,eye);float z=dot(d,view);
 return z>1.45f && fabsf(dot(d,right))*lens*.5625f < z+2*r;
}
// The camera may swing outside the perimeter during a chase or execution.
// Omit anything on its side of the perimeter before it can hide a fighter.
static int rcAtRim(V p,float r){
 return dot(p,view)>-2.5f&&rcVisible(p,r);
}
static void rcFloor(float x,float z,float y,float w,float d,int col){
 plane(v(x-w,y,z-d),v(x+w,y,z-d),v(x+w,y,z+d),v(x-w,y,z+d),zero,col,255);
}
static void rcEnamel(V a,V b,V c,V d,int color,int material,float nx,float ny){
 put(a,zero,color,material,0,0);put(b,zero,color,material,nx,0);put(c,zero,color,material,nx,ny);
 put(a,zero,color,material,0,0);put(c,zero,color,material,nx,ny);put(d,zero,color,material,0,ny);
}
static void rcPaving(float x,float z,float y,float w,float d,int color,int mat,float nx,float ny){
 rcEnamel(v(x-w,y,z-d),v(x+w,y,z-d),v(x+w,y,z+d),v(x-w,y,z+d),color,mat,nx,ny);
}
static void rcBlock(V p,float w,float d,float h,int col){
 V a=add(p,v(-w,0,-d)),b=add(p,v(w,0,-d)),c=add(p,v(w,0,d)),e=add(p,v(-w,0,d));
 if(eye.y>p.y+h)plane(rise(a,h),rise(b,h),rise(c,h),rise(e,h),up,col,255);
 if(eye.x<p.x-w)plane(a,e,rise(e,h),rise(a,h),v(-1,0,0),col,255);
 if(eye.x>p.x+w)plane(b,c,rise(c,h),rise(b,h),v(1,0,0),col,255);
 if(eye.z<p.z-d)plane(b,a,rise(a,h),rise(b,h),v(0,0,-1),col,255);
 if(eye.z>p.z+d)plane(e,c,rise(c,h),rise(e,h),v(0,0,1),col,255);
}
// A single pass combines the painted garden, wind ripples and the
// tessellated marble below. Tangential views catch the most reflected light.
static GLuint rcProgram,rcWind;
static GLint rcUniform[10];
static GLuint wetImage;static int wetReady;
// Tileable superposition of ripples. Bake once so low-end fragment shaders
// can sample two sets of moving crests without per-pixel trig.
static GLuint rcWaveMap(void){
 float sine[128];unsigned char field[128*128];
 loop(i,128)sine[i]=sinf(i*TAU/128);
 loop(y,128)loop(x,128){
  int k=y+(int)(6*sine[(x*2+y)&127]+3*sine[(x*5-y*2)&127]);
  float a=128+43*sine[(x+5*k)&127]+31*sine[(3*x-7*k)&127]+26*sine[(7*x+9*y)&127]
    +19*sine[(4*x+13*k)&127]+8*sine[(13*x-21*y)&127];
  field[y*128+x]=(unsigned char)a;
 }
 return texture(128,128,field,GL_LUMINANCE,1);
}
static void rcWaterSetup(void){
 const char *src[]={
 "attribute vec3 p;attribute vec4 tint;uniform vec3 e,r,u,f;uniform float zoom;"
 "varying mediump vec3 ray,col;varying mediump vec2 tile;"
 "void main(){vec3 q=p-e;float z=dot(q,f);"
 "gl_Position=vec4(dot(q,r)*zoom*.5625,dot(q,u)*zoom,z*1.004-.24,z);"
 "ray=vec3(dot(q,r)-.14*r.z*length(q),e.y,dot(q,cross(vec3(0.,1.,0.),r)));tile=p.xz;col=tint.rgb;}",
 "precision mediump float;uniform sampler2D garden,grain,actors;uniform float t,wet;"
 "varying mediump vec3 ray,col;varying mediump vec2 tile;"
 "void main(){vec3 d=normalize(ray);"
 "float a=texture2D(grain,tile*vec2(.14,.61)+vec2(1.,-4.)*t).r-.5;"
 "float b=texture2D(grain,tile*vec2(.19,.31)+vec2(-3.,2.)*t).r-.5;"
 "vec2 uv=vec2(.50+.53*d.x,.79-.84*d.y)+vec2(a*.047,(a+b)*.081);"
 "vec3 sky=texture2D(garden,uv,1.65).rgb;"
 "float edge=1.-clamp(d.y,0.,1.);vec3 water=sky*vec3(.45,.68,.92)+vec3(.013,.039,.062);"
 "vec2 block=abs(fract(tile*1.37)-.5);float joint=smoothstep(.484,.5,max(block.x,block.y));"
 "vec3 tileColor=col*(.83+.23*b+.12*a-.18*joint);"
 "vec3 floorColor=mix(tileColor,water,.16+.59*edge*edge);"
 "if(wet>.5){"
 "vec2 screen=gl_FragCoord.xy*vec2(.00078125,.001388889);"
 ""
 "vec2 perturbed=screen+vec2(.010*(a+b),.021*b);"
 "vec4 person=texture2D(actors,perturbed);"
 "float gloss=.35+.30*edge;"
 "floorColor=floorColor*(1.-person.a*gloss)+person.rgb*gloss*vec3(.9,.98,1.);}"
 "gl_FragColor=vec4(floorColor+vec3(.15,.22,.28)*smoothstep(.48,.82,a+b),1.);}"};
 GLuint program=glCreateProgram();
 loop(i,2){
  GLuint s=glCreateShader(i?GL_FRAGMENT_SHADER:GL_VERTEX_SHADER);
  glShaderSource(s,1,&src[i],0);glCompileShader(s);glAttachShader(program,s);glDeleteShader(s);
 }
 glBindAttribLocation(program,0,"p");glBindAttribLocation(program,2,"tint");
 glLinkProgram(program);GLint ok;glGetProgramiv(program,GL_LINK_STATUS,&ok);
 if(!ok){
  char log[512];glGetProgramInfoLog(program,sizeof log,NULL,log);
  printf("Rain Court: using plain marble (%s)\n",log);glDeleteProgram(program);return;
 }
 rcProgram=program;rcWind=rcWaveMap();
 const char *names[]={"e","r","u","f","zoom","t","garden","grain","actors","wet"};
 loop(i,10)rcUniform[i]=glGetUniformLocation(rcProgram,names[i]);
 glUseProgram(program);glUniform1i(rcUniform[6],0);glUniform1i(rcUniform[7],1);glUniform1i(rcUniform[8],7);
 glUseProgram(shader);
}
static void rcWater(void){
 static int tried;
 if(!tried){tried=1;rcWaterSetup();}
 // Eight-point zellij rose. Adjacent rings share their boundary vertices
 // so the grout, enamel and ivory star all sit in a single depth plane.
 static GLuint roseMesh;static int roseCount;
 if(!roseMesh){
 V midpt=v(0,.007,0);
 loop(i,32){
  V a=dir(i*PI/16),b=dir((i+1)*PI/16);
  float x=i%4==0?2.58f:i%2?1.65f:1.98f;
  float y=(i+1)%4==0?2.58f:(i+1)%2?1.65f:1.98f;
  float r=i%4==0?1.26f:i%2?.82f:.52f,s=(i+1)%4==0?1.26f:(i+1)%2?.82f:.52f;
  float ra[]={0,.205f,r,r+.037f,x*.68f,x*.73f,x-.064f,x,2.91f,2.96f,6.34f,6.4f,6.78f,6.88f};
  float rb[]={0,.205f,s,s+.037f,y*.68f,y*.73f,y-.064f,y,2.91f,2.96f,6.34f,6.4f,6.78f,6.88f};
  int c[]={0xe9b964,i%4<2?0xb03e48:0x79273d,0xe0a455,0x16465b,0x539a94,i%4<2?0x226576:0x1b5568,
           0xb99765,0x183b52,0x86a393,0x225260,0xb19763,i%2?0x347276:0x13364a,0xb99258};
  V l=midpt,h=midpt;
  loop(j,13){
   V m=along(midpt,a,ra[j+1]),n=along(midpt,b,rb[j+1]);
   plane(l,m,n,h,zero,c[j],255);l=m;h=n;
  }
 }
 if(!rcProgram){flush(0,brocade);return;}
 glGenBuffers(1,&roseMesh);
 glBindBuffer(GL_ARRAY_BUFFER,roseMesh);
 roseCount=num;
 glBufferData(GL_ARRAY_BUFFER,roseCount*sizeof(Vertex),data,GL_STATIC_DRAW);
 num=0;
 }else glBindBuffer(GL_ARRAY_BUFFER,roseMesh);
 glVertexAttribPointer(0,3,GL_FLOAT,0,sizeof(Vertex),0);
 glVertexAttribPointer(2,4,GL_UNSIGNED_BYTE,1,sizeof(Vertex),(void*)24);
 glUseProgram(rcProgram);
 glUniform3fv(rcUniform[0],1,&eye.x);glUniform3fv(rcUniform[1],1,&right.x);
 glUniform3fv(rcUniform[2],1,&top.x);glUniform3fv(rcUniform[3],1,&view.x);
 glUniform1f(rcUniform[4],lens);glUniform1f(rcUniform[5],(frame%7200)/7200.f);
 glUniform1f(rcUniform[9],wetReady);
 glActiveTexture(GL_TEXTURE7);glBindTexture(GL_TEXTURE_2D,wetReady?wetImage:sky[3]);glActiveTexture(GL_TEXTURE0);
 glBindTexture(GL_TEXTURE_2D,sky[3]);glActiveTexture(GL_TEXTURE1);glBindTexture(GL_TEXTURE_2D,rcWind);
 glDrawArrays(GL_TRIANGLES,0,roseCount);
 glBindBuffer(GL_ARRAY_BUFFER,buffer);
 glVertexAttribPointer(0,3,GL_FLOAT,0,sizeof(Vertex),0);
 glVertexAttribPointer(2,4,GL_UNSIGNED_BYTE,1,sizeof(Vertex),(void*)24);
 glBindTexture(GL_TEXTURE_2D,sky[7]);glActiveTexture(GL_TEXTURE0);glUseProgram(shader);
}
// Layla's silk. Countable knots and two weighted tails stay legible at distance.
static void rcKnots(V p,int knots){
 loop(i,knots){
  V q=rise(p,-.19f*i);
  tube(q,rise(q,.12),.15,.155,0x208bea,8);
  tube(rise(q,.09),rise(q,.12),.161,.161,0x84eeff,8);
  V k=add(q,v(.01,.06,.148));
  tube(k,add(k,v(.03,.02,.083)),.089,.065,0x4aceff,6);
 }
 loop(i,2){
  V base=add(p,v(0,-.19f*(knots-1),.13)),prev=base;
  V w=v(.052,.027,0);
  loop(j,6){
   float t=(j+1)/6.f,f=frame*.095f-4*t+i;
   V next=add(base,v((.32f-.58f*i)*t+.082f*sinf(f)*t,-t*(.51f+i*.16f),.09f*t+.06f*t*cosf(f)));
   plane(sub(prev,w),add(prev,w),add(next,w),sub(next,w),zero,j==4?0xffde84:i?0x1787df:0x50c9ff,255);
   prev=next;
  }
 }
}
static void rcLanding(void){
 // Tiled quays. The west notch admits the skiff, and the east path
 // has traversable stepping stones all the way to the opposite edge.
 loop(k,2){
  float z=k?-2.12f:1.1f,sign=k?-1:1;
  float extent=k?4.08f:5.98f;
  float gap=k&&run.route==3?.005f:1.35f;
  rcPaving(0,z+sign*(extent+gap)*.5f,.011,4.58,(extent-gap)*.5f,0x827468,230,2.25f,(extent-gap)*.25f);
  loop(j,2){
   float signX=j?1:-1;
   float x=j?1.15f:-4.15f,w=j?3.43f:.43f;
   rcPaving(x,z+sign*gap*.5f,.011,w,gap*.5f,0x827468,230,w*.5f,gap*.25f);
   rcPaving(x,z+sign*.19,.014,w,.19,0xd7f5ee,247,2*w,.5f);
   rcFloor(x,z+sign*.398,.015,w,.026,0xd0a469);
   rcFloor(x,z+sign*.033,.015,w,.033,0xedbf7b);
   rcFloor(-3+signX*.747f,z+sign*gap*.5f,.015,.027f,gap*.5f,0xd1a065);
   rcPaving(signX*4.41f,z+sign*extent*.5f,.013,.17,extent*.5f,0xf6e9bf,247,.33f,extent);
   rcFloor(signX*4.23f,z+sign*extent*.5f,.015,.027,extent*.5f,0xd1a065);
  }
  rcFloor(-3,z+sign*(gap+.03f),.015,.774,.03,0xd1a065);
  rcPaving(0,z+sign*(extent-.17f),.014,4.58,.17,0xd7f5ee,247,9.0f,.5f);
 }
 // Three blue knots warn of the exposed stepping stones.
 loop(j,7){
  float z=1.08f-j*.52f;
  rcFloor(3,z,.016,.615,.245,0xab976c);
  rcPaving(3,z,.018,.576,.218,0x6a918d,230,.239,.232);
  rcPaving(3,z,.019,.113,.113,0xfff9d4,247,.5,.5);
 }
 loop(i,2){
  V p=v(i?3.88:-3.88,0,1.16);
  tube(p,rise(p,1.33),.109,.086,0x623622,8);
  tube(rise(p,1.29),rise(p,1.49),.142,.029,0xf6b856,8);
  tube(p,rise(p,.19),.19,.145,0xac7144,8);
  rcKnots(rise(p,1.09f),i?3:2);
 }
 // The third silk marker is visible from both quays, behind the lesson trigger.
 V lesson=v(0,0,-4.28);
 tube(lesson,rise(lesson,1.35),.13,.075,0x673c2d,8);
 tube(lesson,rise(lesson,.23),.32,.19,0xbd874c,8);
 tube(rise(lesson,1.3),rise(lesson,1.57),.14,.018,GOLD,8);
 rcKnots(rise(lesson,1.18f),2);
 // Winding drum and spokes under load, connected to the skiff by a towline.
 V hub=v(-4.41,.78,1.16),ax=v(0,0,1);
 tube(along(hub,ax,-.23),along(hub,ax,.18),.22,.22,0x9d6840,10);
 tube(rise(hub,-.77),hub,.122,.11,0x573124,6);
 loop(j,2)tube(along(hub,ax,j?.18:-.27),along(hub,ax,j?.22:-.23),.275,.275,0xd3994a,12);
 V crank=along(hub,ax,.25);
 float ride=run.route==3?0:smooth(.01f*riverRide);
 loop(j,6){
  float a=j*PI/3+ride*14;
  V t=add(crank,v(.39*cosf(a),.39*sinf(a),0));
  rod(crank,t,.04,0x75472c);tube(t,along(t,ax,.09),.052,.04,GOLD,5);
 }
 float z=1.4f-ride*3.8f;
 rod(along(hub,ax,-.2),v(-3.52,.26,z+.32),.018,0xb69559);
 // Low pointed teak hull; only the prow and stern rise above ankle level.
 loop(i,10){
  float a=-1+i*.2f,b=a+.2f;
  float wa=.675f*(1-a*a*.91f),wb=.675f*(1-b*b*.91f);
  V l=v(-3-wa,.02,z+a),r=v(-3+wa,.02,z+a),m=v(-3-wb,.02,z+b),n=v(-3+wb,.02,z+b);
  rcEnamel(l,r,n,m,i%2?0xf9dbbb:0xd1a999,249,.98,.19);
  float lift=1.f-.98f*ease(ride,.84f,1.f);
  loop(s,2){
   V h=s?r:l,k=s?n:m;
   V e=rise(h,lift*(.087f+.31f*a*a*a*a)),f=rise(k,lift*(.087f+.31f*b*b*b*b));
   rcEnamel(h,k,f,e,0xf49462,247,.21,.3);
   plane(e,f,rise(f,.027),rise(e,.027),zero,0xe0a558,255);
  }
  if(i==0||i==9){
   V p=i?m:l,q=i?n:r;
   V h=rise(p,lift*.397f),k=rise(q,lift*.397f);
   plane(p,q,k,h,zero,0x512a1b,255);
   plane(h,k,rise(k,.027),rise(h,.027),zero,0xffcc73,255);
  }
 }
 flush(0,stone);
}
static void rcGate(void){
 int active=rcState()==SLUICE||rcState()==GATE;
 float opening=active?ease(sluiceOpen,3,86):0;
 if(rcAtRim(v(0,1.2,-7.92),2.4)){
  // Horseshoe gate framed by two glazed piers, with a lifting brass grille.
  // The concentric doorway blocks the old courtyard railing and reads as a
  // short, deep passage. Its far lamp comes into view as the stair rises.
  rcBlock(v(0,0,-8.86),1.62,.06,3.67,0x2d2331);
  loop(j,4){
   float w=1.21f-.16f*j,h=2.22f-.087f*j,z=-8.73f+.021f*j;
   int col=(int[]){0x101926,0x302631,0x4b2721,0x7f3e21}[j];
   V a=v(-w,0,z),b=v(w,0,z);
   plane(a,b,rise(b,h),rise(a,h),zero,col,255);
   V c=rise(between(a,b,.5f),h),last=rise(b,h);
   loop(i,12){
    V p=add(c,v(w*cosf((i+1)*PI/12),w*sinf((i+1)*PI/12),0));
    put(c,zero,col,255,0,0);put(last,zero,col,255,0,0);put(p,zero,col,255,0,0);
    last=p;
   }
  }
  V lamp=v(0,2.17,-8.49);
  int dark=rcState()==SLUICE&&riverEcho()<0;
  rod(lamp,rise(lamp,.72),.023,0xbd914d);
  tube(rise(lamp,-.16),lamp,.03,.143,dark?0x613928:0xffc362,6);
  tube(lamp,rise(lamp,.22),.143,.102,dark?0x875840:0xffd984,6);
  plane(add(lamp,v(-.04,0,.147)),add(lamp,v(.04,0,.147)),add(lamp,v(.04,.2,.113)),add(lamp,v(-.04,.2,.113)),zero,dark?0xb89465:WHITE,255);
  rcBlock(v(0,3.57,-8.28),1.86,.62,.14,0xcba76b);
  rcBlock(v(0,3.71,-8.28),1.95,.68,.08,0x4d705d);
  rcEnamel(v(-1.85,3.54,-7.64),v(1.85,3.54,-7.64),v(1.85,3.72,-7.64),v(-1.85,3.72,-7.64),0xfac591,247,6,.3);
  loop(k,2){
   V p=v(k?1.46:-1.46,0,-7.97);
   rcBlock(add(p,v(0,2.4,-.21)),.24,.18,1.2,0xb48553);
   rcBlock(p,.24,.23,2.57,0x187074);
   rcBlock(p,.33,.29,.33,0xb38858);rcBlock(rise(p,2.21),.32,.32,.20,0xca9353);
   rcBlock(rise(p,2.41),.28,.27,.18,0x3a5361);
   tube(rise(p,2.59),rise(p,3.11),.27,.013,GOLD,8);
   V q=add(p,v(0,0,.24)),edge=v(.205,0,0);
   rcEnamel(sub(q,edge),add(q,edge),rise(add(q,edge),2.27f),rise(sub(q,edge),2.27f),0x5bdeeb,230,1,3.5f);
   q.z+=.014;
   loop(j,4){
    V c=rise(q,.58f+.46f*j),w=v(.12,0,0);
    rcEnamel(sub(c,w),rise(c,.19),add(c,w),rise(c,-.19),0xffdf88,247,.5,.5);
   }
  }
  V c=v(0,2.2,-7.76),b=add(c,v(1.25,0,0));
  loop(j,24){
   float a=(j+1)*PI/24;
   V t=add(c,v(1.25*cosf(a),1.25*sinf(a),0));
   plane(b,t,between(c,t,1.23),between(c,b,1.23),zero,j%2?0xd79055:0xffdb99,255);
   plane(b,t,between(c,t,.95),between(c,b,.95),zero,0x6e462b,255);
   b=t;
  }
  loop(i,9){
   V p=v((i-4)*.273,opening*2.48,-7.98);
   float h=2.25f+sqrtf(1.56f-p.x*p.x)-opening*2.43f;
   rcBlock(p,.037,.06,h,0x6e4528);
   tube(p,rise(p,.2),.012,.079,0xfec177,5);
  }
  loop(i,3)rcBlock(v(0,.24f+i*.78f+opening*(2.37f-i*.58f),-7.86),1.21,.053,.067,0xe5a96b);
  // The first tread starts outside the arena and beyond the exit trigger.
  if(opening>0)loop(i,7){
   float h=opening*(i+1)*.155f;
   V p=v(0,0,-6.79f-.33f*i);
   rcBlock(p,1.11,.167,h,0x218286);
   rcFloor(0,p.z,h+.003,1.12,.164,0xd8b588);
   rcFloor(0,p.z+.124f,h+.005,1.12,.033,0xffdf9a);
   rcFloor(0,p.z,h+.007,.63,.165,i%2?0x9e3e43:0x832b39);
   loop(j,2)rcFloor(j?.56:-.56,p.z,h+.01,.029,.165,0xeed496);
  }
 }
 if(!active)return;
 float release=rcState()==SLUICE&&sluiceOpen?1:ease(cutting,11,29);
 V knot=v(0,.87,-4.7),c=rise(knot,release*1.81f);
 // The wheel stays attached to the lintel throughout the lift.
 V wheel=v(1.25f,3.46f,-7.58f);
 V hub=add(wheel,v(0,0,.089f));
 tube(add(wheel,v(0,0,-.38f)),wheel,.081f,.081f,0x593522,10);
 tube(wheel,hub,.176f,.169f,0x825127,14);
 tube(hub,add(hub,v(0,0,.035f)),.126f,.126f,0xc79142,14);
 rod(hub,add(hub,v(0,0,.072f)),.052f,0x452838);
 // Wall lanterns relay the reply. The bracket, wick and housing
 // remain in the scene when unlit, including after a resume.
 loop(i,2){
  float facing=i?1.f:-1.f;
  V q=v(facing*1.47f,1.77f,-7.46f);
  int lit=riverEcho()>=heard.gap+42+i*11;
  rod(add(q,v(0,-.17,-.38)),rise(q,-.17),.029,0x81552f);
  tube(rise(q,-.22f),rise(q,-.10f),.046,.114,0x8c5d32,8);
  tube(rise(q,-.10f),rise(q,.12f),.10,.10,lit?0xffde96:0x63412a,8);
  tube(rise(q,.12f),rise(q,.24f),.136,.031,0xb78042,8);
  loop(k,4){
   V post=along(q,dir(PI*.5f*k),.102f);
   rod(rise(post,-.132f),rise(post,.12f),.012,0x442633);
  }
 }
 {
  V t=between(knot,rise(hub,-.32f),.50f*release+.50f*opening);
  rod(t,hub,.031,0x95663c);
  // Two turns of silk, with an indigo selvedge and a single short tail.
  V d=unit(sub(hub,t));
  loop(i,2){
   V a=along(t,d,i*.086f);
   tube(a,along(a,d,.082f),.071,.068,0x1265a0,9);
   tube(a,along(a,d,.011f),.074,.072,0xbb935a,9);
  }
  V last=along(t,v(0,0,1),.052f),w=v(.049,0,.005);
  loop(j,10){
   float f=(j+1)*.1f;
   V next=add(t,v(-.09f*f+.047f*sinf(frame*.053f-5*f)*f,-.35f*f,.052f+.038f*f));
   V edge=v(.049-.011f*f,.006*sinf(6*f),.021*cosf(6*f));
   plane(sub(last,w),add(last,w),add(next,edge),sub(next,edge),zero,j==8?0xebc278:0x247eb1,255);
   last=next;w=edge;
  }
  V anchor=v(0,.025,-4.7);
  if(!release)rod(anchor,knot,.052,0x936032);
  else if(release<1)rod(anchor,add(anchor,v(.75f*release,.84f*(1-release),.19f*release)),.047,0x936032);
 }
}
// Four perimeter fountains. Rendering the two halves separately lets the water
// jets blend without changing the global depth state.
static void rcFountains(int spray){
 loop(i,4){
  V p=mul(dir((i+.5f)*PI/2),8.06f);
  if(!rcAtRim(p,1.4f))continue;
  if(!spray){
   tube(p,rise(p,.32),.82,.91,0x64827b,12);
   tube(rise(p,.32),rise(p,.37),.956,.956,0xe8bf85,12);
   disc(rise(p,.376),.84,0x277e88,255);
   tube(rise(p,.38),rise(p,1.12),.29,.143,0xc5a172,8);
   tube(rise(p,1.05),rise(p,1.27),.16,.57,0xe6c492,10);
   tube(rise(p,1.27),rise(p,1.32),.58,.58,0xad7245,10);
   disc(rise(p,1.33),.52,0x75bfc0,255);
   continue;
  }
  loop(j,5){
   V flow=dir(j*TAU/5),last=rise(p,1.33f),w=mul(right,.014);
   loop(k,8){
    float t=(k+1)/8.f;
    V q=along(rise(p,1.33f+2.58f*t-3.53f*t*t),flow,.77f*t);
    plane(sub(last,w),add(last,w),add(q,w),sub(q,w),zero,0xb8edf4,139);
    last=q;
   }
   float t=((frame+j*13+i*7)%58)/58.f;
   sprite(along(rise(p,1.36f+2.58f*t-3.53f*t*t),flow,.78f*t),.026,0xfff9dd,217);
  }
 }
}
#include "crossings.h"
static void roseCourt(void){

 if(ch!=2)return;
 int oldCheap=cheap;cheap=0;
 rcWater();
 if(rcState()==RAIN)rcLanding();
 rcGate();rcFountains(0);qantara();
 flush(0,brocade);cheap=oldCheap;
}
static unsigned rcHash(unsigned x){
 x=(x^(x>>16))*0x45d9f3bu;x=(x^(x>>16))*0x45d9f3bu;return x^(x>>16);
}
static void roseEffects(void){
 if(ch!=2)return;
 riverLights();rcFountains(1);
 if(rcState()==SLUICE&&riverEcho()>=0){
  V source=v(0,2.24,-8.23);
  float glow=lampAnswer();
  riverRadial(source,.68f+.61f*glow,0xff9832,56+103*glow);
  riverRadial(source,.28f+.23f*glow,0xffedac,112+132*glow);
  // The high lamp belongs to Layla. Two smaller responses on the
  // piers change color with the crossing chosen.
  float after=riverEcho()-heard.gap;
  loop(i,2){
   float k=ease(after,42+i*11,53+i*11);
   if(k<=0)continue;
   float x=(i?1:-1)*1.47f;
   float y=1.77f;
   V q=v(x,y,-7.326f);
   int hue=run.route==1?0xff8c37:run.route==2?0x6eefff:0xffca83;
   riverRadial(q,.52f,hue,131*k);
   riverRadial(q,.13f,0xfff6ce,250*k);
  }
  loop(j,6){
   V q=v(.018f*sinf(frame*.07f+j),.024f,-5.57f+j*.141f);
   riverRadial(q,.16f+.089f*glow,0xffbe68,(37+78*glow)*(1-j*.123f));
  }
 }
 int landing=rcState()==RAIN;
 if(landing&&run.route&&run.route!=3&&riverRide<100){
  float speed=sinf(PI*riverRide*.01f);
  loop(side,2)loop(i,4){
   float t=((frame+17*i)%68)/68.f,sign=side?1:-1;
   V q=add(hero.p,v(sign*(.59f+.36f*t),.036f,-.42f+t*1.5f));
   ring(q,.061f+.23f*t,.026f,side?.25f:-2.62f,side?2.62f:-.25f,0xc7efff,speed*(1-t)*190,7);
  }
 }
 if(rcState()==SLUICE&&sluiceOpen<79){
  // Strands of water fall away from the centre as the sluice opens.
  float open=ease(sluiceOpen,3,79);
  loop(i,18){
   float x=(i-8.5f)*.128f;
   float strength=1-ease(open,.72f*fabsf(x),.72f*fabsf(x)+.20f);
   if(strength<=0)continue;
   float phase=((frame+17*i)%32)/32.f;
   V a=v(x,.044,-7.61),b=v(x,2.18,-7.69);
   V w=v(.068*strength,0,0);
   plane(sub(a,w),add(a,w),add(b,w),sub(b,w),zero,i%2?0x599ea8:0x65b9c3,132*strength);
   V q=between(b,a,phase),k=between(b,a,max(0,phase-.33f));
   w.x*=.26;
   plane(sub(k,w),add(k,w),add(q,w),sub(q,w),zero,0xd4f6ff,163*strength);
   sprite(rise(a,.096*phase),.12*strength,0xb5edff,84*(1-phase));
  }
 }
 // A streak lands at a deterministic point, turns into a widening ring,
 // then respawns in another part of the courtyard. No effect crosses the UI.
 loop(i,312){
  unsigned tick=(unsigned)frame+i*23u,cycle=37+i%9,phase=tick%cycle;
  unsigned seed=rcHash(i*104729u+tick/cycle);
  float x=(seed&65535)*.000238f-7.8f,z=(seed>>16)*.000238f-7.8f;
  V p=v(x,.022,z);
  if(!rcVisible(p,.55f))continue;
  if(phase>=31){
   if(x*x+z*z>43 || (landing&&(z>1 || z<-2.07 || fabsf(fabsf(x)-3)<.74)))continue;
   float t=(phase-31.f)/(cycle-31);
   ring(p,.019f+.146f*t,.013f-.006f*t,0,TAU,0xc5efff,142*(1-t),8);
   if(phase==31)sprite(rise(p,.029),.016,0xffffff,162);
  }else{
   float y=(31-phase)*.177f;
   V t=add(p,v(-.14f*y,y,.029f*y)),u=add(t,v(-.023,.164,.006)),w=mul(right,.005f);
   plane(sub(t,w),add(t,w),u,sub(u,w),zero,0xc8ecff,37+i%54);
  }
 }
 if(rcState()==FINALE||rcState()==STUDY||landing)return;
 loop(i,count+1){
  Actor *a=mob+i;
  if(!a->hp || a->speed<.18f || (!i&&altitude>.1f))continue;
  float t=((frame+i*6)%25)/25.f;
  V p=rise(along(a->p,dir(a->ang),-.19f*t),.021f);
  ring(p,.17f+t*.41f,.024f,0,TAU,0xb2ecff,(1-t)*108,14);
 }
}
