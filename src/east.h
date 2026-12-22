// Three upper districts. All animation uses the simulation clock so a paused
// game keeps the bell, the silk, the mirrors and the ripples in phase.
static int eastTour(void){return rcState()==EXPLORE;}
static float eastOpen(void){return !eastTour()?1.f:pathChoice?ease(pathTicks,1,52):0.f;}
static const V eastX={1,0,0},eastZ={0,0,1};
static const int eastGold=0xeeb96d;
static V eastPalm;

// Lower tower: the moon and the fortress break across the surface. In the
// keep and tower, retain just the rough-specular response of polished stone.
static GLuint eastProgram;
static GLint eastUniform[8];
static void eastSetup(void){
 const char *src[]={
 "attribute vec3 p;attribute vec4 tint;uniform vec3 e,r,u,f;uniform float zoom;"
 "varying mediump vec3 ray,col;varying mediump vec2 uv;"
 "void main(){vec3 d=p-e;float z=dot(d,f);gl_Position=vec4(dot(d,r)*zoom*.5625,dot(d,u)*zoom,z*1.004-.24,z);"
 "ray=vec3(dot(d,r),e.y,dot(d,cross(vec3(0.,1.,0.),r)));uv=p.xz;col=tint.rgb;}",
 "precision mediump float;uniform sampler2D city,marble;uniform vec3 clock;"
 "varying mediump vec3 ray,col;varying mediump vec2 uv;"
 "void main(){vec3 a=normalize(ray);float t=clock.x;"
 "float n=texture2D(marble,uv*.263).r;"
 "float b=texture2D(marble,uv*vec2(.14,.81)+vec2(1.,-3.)*t).r-.4;"
 "float c=texture2D(marble,uv*vec2(.17,.58)+vec2(-2.,4.)*t).r-.4;"
 "vec2 q=vec2(.5+.52*a.x,.83-.75*a.y)+vec2(b*.084,(c+b)*.107)*clock.y;"
 "float r=1.-a.y;vec3 ref=texture2D(city,q).rgb;vec3 base=col*(.66+.89*n+.39*clock.y*(b+c));"
 "gl_FragColor=vec4(mix(base,ref,clock.z*(.18+.52*r*r))+.14*clock.y*smoothstep(.44,.83,b+c),1.);}"};
 GLuint program=glCreateProgram();
 loop(i,2){
  GLuint sh=glCreateShader(i?GL_FRAGMENT_SHADER:GL_VERTEX_SHADER);
  glShaderSource(sh,1,src+i,0);glCompileShader(sh);glAttachShader(program,sh);glDeleteShader(sh);
 }
 glBindAttribLocation(program,0,"p");glBindAttribLocation(program,2,"tint");
 glLinkProgram(program);GLint ok;glGetProgramiv(program,GL_LINK_STATUS,&ok);
 if(!ok){glDeleteProgram(program);puts("East palace: dry marble fallback");return;}
 const char *names[]={"e","r","u","f","zoom","clock","city","marble"};
 loop(i,8)eastUniform[i]=glGetUniformLocation(program,names[i]);
 glUseProgram(program);glUniform1i(eastUniform[6],0);glUniform1i(eastUniform[7],1);
 glUseProgram(shader);eastProgram=program;
}
static void eastPavement(void){
 static int tried;if(!tried){eastSetup();tried=1;}
 // Each eastern district has a fixed floor mesh. Animate only its
 // reflection and lights. Never put queued geometry in a persistent VBO.
 if(num)flush(0,brocade);
 static GLuint tileVbo[3];
 static int tileSize[3];
 int district=ch-4;
 int lake=ch==4,keep=ch==5;
 if(!tileVbo[district]){
 int dark=lake?0x103447:keep?0x151b32:0x272134,deep=lake?0x145b70:keep?0x39324e:0x721e32;
 int light=lake?0x60ccdd:keep?0x919eca:0xe9ac57,edge=lake?0xbb9c5a:keep?0xb4b5cf:0xf1bb67;
 int petals=lake?10:keep?8:12;
 // Alternating split kites, a raised divider, faceted borders and two bands
 // of fine bronze wire. Share the endpoints of every adjoining tile.
 V base=v(0,.007,0);
 loop(i,petals*4){
  V l=dir(i*TAU/(petals*4)),r=dir((i+1)*TAU/(petals*4));
  float a=i%4==0?1:i%2?.46:.68,b=(i+1)%4==0?1:(i+1)%2?.46:.68;
  float t=lake?2.52f:keep?4.67f:3.26f;
  float la[]={.24,.29,a*1.19f,a*1.28f,a*t-.057f,a*t,4.87f,4.92f,5.03f,6.37f,6.43f,6.74f,6.82f,7.32f};
  float lb[]={.24,.29,b*1.19f,b*1.28f,b*t-.057f,b*t,4.87f,4.92f,5.03f,6.37f,6.43f,6.74f,6.82f,7.32f};
  int tile[]={edge,dark,i%2?deep:light,edge,i%4<2?deep:dark,edge,i%2?dark:lake?0x164257:keep?0x1e2338:0x322335,light,dark,dark,edge,i%2?dark:deep,light,dark};
  V x=base,y=base;
  loop(j,14){
   if(j<6)tile[j]=dye(tile[j],.67f);
   V m=along(base,l,la[j]),n=along(base,r,lb[j]);plane(x,m,n,y,zero,tile[j],255);x=m;y=n;
  }
 }
 if(!eastProgram){flush(0,brocade);return;}
 glGenBuffers(1,&tileVbo[district]);
 glBindBuffer(GL_ARRAY_BUFFER,tileVbo[district]);
 glBufferData(GL_ARRAY_BUFFER,num*sizeof(Vertex),data,GL_STATIC_DRAW);
 tileSize[district]=num;num=0;
 }
 bindArcade(tileVbo[district]);
 glUseProgram(eastProgram);
 glUniform3fv(eastUniform[0],1,&eye.x);glUniform3fv(eastUniform[1],1,&right.x);
 glUniform3fv(eastUniform[2],1,&top.x);glUniform3fv(eastUniform[3],1,&view.x);
 glUniform1f(eastUniform[4],lens);
 glUniform3f(eastUniform[5],(frame%5400)/5400.f,lake?1.f:.11f,lake?.98f:keep?.45f:.28f);
 glBindTexture(GL_TEXTURE_2D,sky[ch==6&&rcState()==FREE&&age>=50?1:stage]);glActiveTexture(GL_TEXTURE1);glBindTexture(GL_TEXTURE_2D,stone);
 glDrawArrays(GL_TRIANGLES,0,tileSize[district]);
 bindArcade(buffer);
 glBindTexture(GL_TEXTURE_2D,sky[7]);glActiveTexture(GL_TEXTURE0);glUseProgram(shader);
}

static void eastHalo(V c,float radius,int hue,int a){
 // Radial alpha falloff. Interpolating on triangles avoids the
 // conspicuous hard edges of stacked square sprites against the sky.
 V prev=along(c,right,radius);
 for(int i=1;i<=16;i++){
  float angle=TAU*i/16;
  V next=along(along(c,right,radius*cosf(angle)),top,radius*sinf(angle));
  put(c,zero,hue,min(a,220),0,0);
  put(prev,zero,hue,0,0,0);put(next,zero,hue,0,0,0);prev=next;
 }
}
static void eastLight(V c,float h,int col){
 tube(rise(c,-.59f*h),rise(c,-.36f*h),.033f*h,.29f*h,0xc4883a,6);
 tube(rise(c,-.36f*h),rise(c,.31f*h),.29f*h,.29f*h,col,6);
 tube(rise(c,.31f*h),rise(c,.68f*h),.31f*h,.027f*h,eastGold,6);
 loop(i,6){
  V a=along(c,dir(i*PI/3),.255f*h),b=along(c,dir(i*PI/3+.095f),.258f*h);
  plane(rise(a,-.36f*h),rise(b,-.36f*h),rise(b,.31f*h),rise(a,.31f*h),zero,0x503217,255);
 }
}
// A shallow bevel around a moving reflection. Broken shards keep
// the same source UVs as the plate. The reply travels out along the rim.
static float glassAnswer(V c){
 if(state!=TRUCE)return 0;
 float t=age-1.55f*fabsf(c.z);
 return (pulse(t,21,25,47)+pulse(t,49,53,82))*(calm?.18f:.72f);
}
static void silverPoint(V p,V c,V rt,float w,float h,float pan,float glow){
 float u=dot(sub(p,c),rt)/w,t=(p.y-c.y)/h;
 float spec=1.f-ease(fabsf(u+.42f*t+pan*.87f-.32f),.02f,.16f);
 float rim=ease(u*u+t*t,.46f,1.f);
 int value=clamp((state==TRUCE?128:217)-63*rim+25*t,0,255);
 int blue=clamp(5+glow*(172.f+56.f*rim),0,255);
 int gleam=clamp(12+76*spec+31*rim,0,255);
 put(p,zero,(value<<16)|(blue<<8)|gleam,225,.51f+.238f*pan-.169f*u+.018f*c.z,.486f-.422f*t);
}
static void eastGlass(V c,V rt,float w,float h,float broken){
 V face=cross(rt,up);
 float pan=dot(unit(sub(eye,c)),rt),glow=glassAnswer(c);
 V prev=add(c,mul(rt,w));
 loop(j,16){
  float a=(j+1)*TAU/16;V next=add(rise(c,h*sinf(a)),mul(rt,w*cosf(a)));
  V x=between(c,prev,1.12),y=between(c,next,1.12);
  plane(prev,next,y,x,face,j%2?0x83532e:0x664028,255);
  V pi=between(c,prev,1.03f),qi=between(c,next,1.03f);
  plane(prev,next,qi,pi,zero,state==TRUCE?0x8a6a51:j%4==0?0xfde6aa:0xdca771,255);
  V gem=between(x,y,.5f),mid=between(prev,next,.5f);
  plane(mid,between(x,prev,.48f),gem,between(y,next,.48f),zero,j%2?0xe3bf74:0x408487,255);
  plane(x,y,between(c,y,1.037),between(c,x,1.037),zero,eastGold,255);

  V tip=along(rise(c,h*.12),rt,pan*w*.47);
  float f=broken*(.5+.5*sinf(j*2.45f));
  if(broken<.99||j%4==2){
   V m=rise(between(tip,prev,.017+f),-f*.4),n=rise(between(tip,next,.017+f),-f*.4);
   V vtx[]={m,prev,next,m,next,n};
   loop(k,6)silverPoint(vtx[k],c,rt,w,h,pan,glow);
  }
  prev=next;
 }
}
static void eastWheel(V c,float w,float phase,int bell){
 V p=add(c,v(0,0,.076));
 tube(c,p,.14,.12,eastGold,10);
 loop(i,12){
  float a=phase+i*TAU/12,b=a+TAU/12;
  V x=add(p,v(w*sinf(a),w*cosf(a),0)),y=add(p,v(w*sinf(b),w*cosf(b),0));
  plane(x,y,between(p,y,.86f),between(p,x,.86f),eastZ,i%2?0xad682c:0xf3cc75,255);
  if(i%2)continue;
  rod(p,x,.034f,0xbc8b4d);
  if(bell)tube(x,along(x,eastZ,.12),.045,.041,GOLD,5);
  else tube(x,along(x,eastZ,.12),.074,.026,0x9ef9f9,7);
 }
}
static void eastProps(void){
 if(!eastTour())return;
 float open=eastOpen();
 if(ch==6){
  if(open>=1)return;
  V q=v(0,-1.27f*open,-4.93);
  tube(q,rise(q,.94),.106,.071,0x643a23,8);
  tube(q,rise(q,.21),.29,.19,eastGold,8);
  tube(rise(q,.93),rise(q,1.26),.135,.018,GOLD,8);
  rcKnots(rise(q,.85),2);
  if(!pathChoice)rod(rise(q,.92),v(-.9,1.65,-7.27),.027,0x2196db);return;
 }
 loop(i,2){
  V p=v(i?3:-3,0,-1.08);
  tube(p,rise(p,.17),.67,.57,0x40405a,8);
  tube(rise(p,.17),rise(p,.225),.57,.57,eastGold,8);
  if(ch==4&&i){
   loop(j,7){
    V k=along(p,eastX,(j-3)*.22);
    float h=2.1f-.063f*(j-3)*(j-3);
    V t=rise(k,h*(1-.84f*(pathChoice==2?open:0)));
    tube(k,t,.055,.044,0x59758b,6);tube(t,rise(t,.19),.084,.004,GOLD,6);
   }
  }else{
   tube(rise(p,.22),rise(p,ch==5&&!i?.45:1.04),.16,.075,0x634728,8);
   if(ch==5&&!i){
    eastGlass(add(p,v(0,1.14,.035)),eastX,.53,.8,pathChoice==1?open:0);
    if(pathChoice==1)loop(j,12){
     V q=add(p,v(.51*sinf(j*2.4),.231,.32*cosf(j*2.4)));
     plane(q,rise(along(q,eastX,.11),.021),along(q,eastZ,.105),q,zero,0xa4d9ff,255);
    }
   }else{
    float turns=pathChoice==i+1?1.f:pathAction==i+1?
       (ch==4?pathStep/60.f:pathStep*.5f):0.f;
    eastWheel(rise(p,1.01),.533,turns*PI*2.3f,ch==4);
   }
  }
 }
}
// Brass profile turned in a single continuous section. The outer bell has
// embossed bands and a flared shadowed inner skirt rather than a capped base.
static void eastBronze(V origin,float size,float lean){
 const float lip[][2]={{.88,.077},{1.02,.005},{1.07,.064},{1.049,.147},{.932,.224},{.82,.346},{.794,.402},
  {.807,.434},{.773,.47},{.726,.681},{.704,1.205},{.713,1.24},{.711,1.304},{.684,1.326},{.66,1.493},
  {.56,1.66},{.358,1.787},{.306,1.8},{.302,1.865},{.059,1.88}};
 int n=sizeof lip/sizeof lip[0];
 V axis=v(sinf(lean),cosf(lean),0),side=v(axis.y,-axis.x,0);
 int steps=size>.75?28:16;
 V a=eastZ;
 loop(i,steps){
  float angle=(i+1)*TAU/steps;
  V b=add(mul(side,sinf(angle)),mul(eastZ,cosf(angle)));
  V beam=unit(add(a,b));
  if(dot(beam,sub(eye,origin))>-.3f||size>.75f){
   V x=origin,y=origin;
   loop(j,n){
    V o=along(origin,axis,lip[j][1]*size),p=along(o,a,lip[j][0]*size),q=along(o,b,lip[j][0]*size);
    float slope=j?(lip[j-1][0]-lip[j][0])/max(.018f,lip[j][1]-lip[j-1][1]):0;
    int c=j<2?0x31191b:j==3||j==7||j==12||j==18?0xffda78:j<6?0xb8733d:j==8||j==11?0x642f24:0xbf7740;
    if(j==10&&size>.75f){
     V m=between(o,along(origin,axis,.681f*size),.5f),center=along(m,beam,.717f*size);
     V g=between(x,p,.5),h=between(y,q,.5);
     plane(x,y,q,p,beam,c,255);
     plane(along(between(x,y,.5),beam,.033),along(g,beam,.015),along(between(p,q,.5),beam,.03),along(h,beam,.015),beam,0xfec56b,255);
     V k=along(center,beam,.025);
     plane(along(k,axis,.116),between(k,along(g,beam,.048),.55),along(k,axis,-.116),between(k,along(h,beam,.048),.55),beam,i%2?0x751b24:0x096460,255);
    }else if(j)plane(x,y,q,p,unit(along(beam,axis,slope)),c,255);
    x=p;y=q;
   }
  }
  a=b;
 }
 V crown=along(origin,axis,1.855f*size);
 tube(crown,along(crown,axis,.242*size),.15*size,.103*size,eastGold,8);
}
static void eastPiers(int tower){
 int lake=ch==4;
 float w=tower?2.19:lake?1.79:1.57,h=tower?4.96:lake?4.23:3.67;
 int trim=lake?0x279fa3:tower?0x9b3336:0x434976;
 V mid=v(0,0,-8.15);
 loop(i,2){
  int d=i?1:-1;
  V a=along(mid,eastX,w*d);
  rcBlock(a,.29,.31,h,0x52372f);
  rcBlock(a,.42,.44,.38,0x34202a);
  rcBlock(rise(a,.38),.413,.43,.115,eastGold);
  rcBlock(rise(a,h-.34),.39,.39,.124,eastGold);
  rcBlock(rise(a,h-.22),.46,.46,.26,0x803e34);
  V p=add(a,v(-.247,.49,.318)),q=along(p,eastX,.494);
  rcEnamel(p,q,rise(q,h-.84),rise(p,h-.84),trim,230,1,5);
  loop(j,7){
   V k=add(a,v(0,.71f+(h-1.26f)*j/6,.323));
   V g=v(.186,0,0);
   rcEnamel(sub(k,g),rise(k,.208),add(k,g),rise(k,-.208),0xfac276,247,1,1);
   plane(along(k,eastZ,.005),rise(add(k,v(.065,0,.005)),.025),add(k,v(0,.1,.005)),add(k,v(-.065,.025,.005)),zero,trim,255);
  }
  V lamp=add(a,v(.015*d,h+.69,0));eastLight(lamp,.61,0xffdc7c);
  rod(rise(a,h+.07),lamp,.05,eastGold);
  V diagonal=along(rise(mid,h-.13),eastX,d*(w-1.04));
  tube(along(rise(a,h-1.21),eastX,-.19*d),diagonal,.126,.12,0x7a472c,6);
 }
 rcBlock(rise(mid,h),w+.47,.41,.264,0x822f1f);
 rcBlock(rise(mid,h+.264),w+.57,.48,.11,eastGold);
 V b=add(mid,v(-w-.4,h+.007,.416)),c=along(b,eastX,2*w+.8);
 rcEnamel(b,c,rise(c,.24),rise(b,.24),0xf6d890,247,7,.41);
}
static void eastArch(void){
 int lake=ch==4;
 V p=v(0,0,-8.62);
 float w=lake?1.49:1.28;
 rcBlock(p,w+.08,.1,3.6,lake?0x132331:0x140f29);
 float open=eastTour()?eastOpen():0.f;
 V base=v(0,0,-8.49);
 loop(i,2){
  float dirn=i?1:-1;
  V x=along(base,eastX,dirn*open*w),y=along(base,eastX,w*dirn);
  V k=between(x,y,.5);
  if(open<.998){
   rcEnamel(x,y,rise(y,3.56),rise(x,3.56),lake?0x296079:0x463867,230,1.7,3.3);
   loop(j,5){
    V q=add(k,v(0,.1+.768*j,.022));
    rcBlock(q,.5*w*(1-open),.03,.048,eastGold);
   }
   V v1=along(k,eastZ,.027);
   rod(v1,rise(v1,3.48),.032,0xfed479);
  }
 }
 if(!lake){
  V c=v(0,2,-7.92),prev=along(c,eastX,1.28);
  loop(j,16){
   float a=(j+1)*PI/16;
   V t=add(c,v(1.28*cosf(a),1.35*sinf(a),0));
   plane(prev,t,between(c,t,1.2),between(c,prev,1.2),zero,j%2?0x8b8ec6:0xffcd84,255);prev=t;
  }
  loop(j,5){
   float y=(j+1)*.092f;
   V a=v(0,0,-7.12-.28*j);
   rcBlock(a,1.27,.148,y,0x807282);
   rcBlock(rise(a,y-.036),1.28,.155,.037,eastGold);
  }
 }else{
  // A suspended bell brakes at the natural bottom of its arc.
  float t=frame*.041f;
  float angle=.46f*sinf(t)*(pathChoice&&eastTour()?1-open:eastTour()?.95f:pathChoice==1?0.f:.25f);
  V topHook=v(0,4.25,-7.84),axis=v(sinf(angle),cosf(angle),0);
  V pivot=along(topHook,axis,-3.18);
  eastBronze(pivot,.682,angle);
  tube(topHook,along(pivot,axis,1.34),.063,.052,eastGold,8);
  loop(i,8){
   V q=along(topHook,axis,-.1f-i*.211f);
   tube(q,along(q,axis,-.095),.095,.091,0x643326,6);
  }
  V clapper=along(pivot,axis,-.36);
  rod(pivot,clapper,.054,0x503733);
  tube(clapper,along(clapper,axis,.172),.099,.135,0xe88536,9);
  tube(along(clapper,axis,-.062),clapper,.05,.099,0xd69750,9);
 }
}
static V eastClapper(void){
 // The last swing loses its energy as Layla opens her hand.
 float t=rcState()==FREE?age:0;
 float a=-.56f*cosf(t*.063f)*(1-ease(t,4,46));
 return v(.949f*sinf(a),2.304f-.949f*cosf(a),-7.95f);
}
static void eastTower(void){
 V pivot=v(0,2.064,-7.95),q=eastClapper();
 eastBronze(pivot,1.19,0);
 tube(rise(pivot,2.36),rise(pivot,2.98),.086,.117,eastGold,8);
 tube(rise(pivot,.24),q,.083,.058,0x5b3529,8);
 tube(rise(q,.235),rise(q,.121),.068,.186,0xd5ac69,10);
 tube(rise(q,.121),rise(q,-.104),.186,.192,0xae7442,10);
 tube(rise(q,-.104),rise(q,-.19),.192,.046,eastGold,10);
 tube(rise(q,.015),rise(q,-.027),.197,.197,0xffcf68,10);
}
// The silent keep has broken silver lancets and low crenellations. The tower
// has open railings and narrow red silks, leaving the city skyline visible.
static void eastPennant(V a,V rt,float h,int flip){
 V sl=mul(rt,.414f),last=a;
 loop(j,9){
  float f=(j+1.f)/9;
  float phase=frame*.037-j*.52+flip*1.74;
  V t=add(rise(a,-h*f),v(.22f*sinf(phase)*f,0,.22f*f*cosf(phase)));
  V w=mul(sl,j==8?.04f:1);
  rcEnamel(sub(last,sl),add(last,sl),add(t,w),sub(t,w),j==1||j==7?0xfcc064:flip?0xb1223b:0x8e2432,230,1,.34f);
  loop(m,2){
   int d=m?1:-1;
   plane(along(last,sl,d*.92),along(last,sl,d),along(t,w,d),along(t,w,d*.92),zero,GOLD,255);
  }
  last=t;
 }
}
// One source for each brass fixture, its glass and the pool of light.
// The watch lights the outer posts. The ferryman answers from the low rail.
static V railLamp(int bay,int slot){
 float t=(bay+.5f)*TAU/14;
 return rise(along(mul(dir(t),8.58f),dir(t+PI/2),1.30666667f*(slot-1)),.85f);
}
static float wick(int bay,int slot){
 unsigned hash=rcHash((bay*3+slot)*179u+587u);
 float start=410+(hash%59);
 if(council()&&slot!=1)start-=23;
 if(ferrymen()&&slot==1)start-=29;
 float flame=calm?1:.967f+.023f*sinf(age*.108f+bay*5+slot)+.01f*sinf(age*.222f+slot*7);
 return ease(age,start,start+19+((hash>>12)%16))*flame;
}
static void eastRim(void){
 int keep=ch==5,lake=ch==4;
 int bays=lake?8:14;
 loop(i,bays){
  V n=dir((i+.5f)*TAU/bays),r=dir((i+.5f)*TAU/bays+PI/2);
  V p=mul(n,8.58f);
  if(!rcAtRim(rise(p,1.15),1.8))continue;
  if(lake){
   // Mooring winches and the reflection of the watch lamps.
   V post=mul(n,7.94);
   tube(post,rise(post,.66),.39,.23,0x193343,8);
   tube(rise(post,.65),rise(post,.71),.271,.27,eastGold,8);
   eastLight(rise(post,.97),.55,0x77f9fb);
   loop(k,2){
    float d=k?1:-1;
    V prev=rise(post,.51);
    loop(j,8){
     float t=(j+1)/8.f;
     V q=along(rise(post,.51f-.15f*t-.49f*sinf(t*PI)),r,2.08f*t*d);
     rod(prev,q,.022f,eastGold);prev=q;
    }
   }
   continue;
  }
  if(keep){
   V a=along(p,r,-1.96),b=along(p,r,1.96);
   rcEnamel(a,b,rise(b,.659),rise(a,.659),0x34405d,230,2,.47);
   plane(rise(a,.66),rise(b,.66),rise(b,.74),rise(a,.74),zero,0x92959b,255);
   loop(j,6){
    V s=between(a,b,j/6.f),u=along(s,r,.29);
    plane(rise(s,.74),rise(u,.74),rise(u,1.07),rise(s,1.07),zero,0x444058,255);
   }
   if(i==0||i==bays-1)continue;
   float h=i%2?1.63f:2.15f;
   tube(p,rise(p,2*h),.184,.078,0x4a4462,6);
   tube(rise(p,2*h),rise(p,2*h+.45f),.202,.004,eastGold,6);
   V mirror=along(rise(p,h+.22f),n,-.215);
   eastGlass(mirror,r,-.73f,.78f*h,0);
   loop(k,2){
    int sign=k?1:-1;
    V x=along(p,r,sign*1.39f);
    tube(rise(x,.62),rise(x,h+.48),.167,.117,0x433c5e,6);
    tube(rise(x,h+.48),rise(x,h+.77),.118,.005,0xc7b1ab,6);
   }
  }else{
   V a=along(p,r,-1.96),b=along(p,r,1.96);
   if(i!=0&&i!=bays-1){
    tube(p,rise(p,4.21),.097,.055,0x573627,6);
    V m=rise(p,3.95);
    rod(along(m,r,-.84),along(m,r,.84),.036,eastGold);
    eastPennant(along(m,r,i%2?.43:-.43),r,2.74,i%2);
    eastLight(rise(p,4.42),.56,0xffcb63);
   }
   if(rcState()==FREE){
    loop(k,3){
     V light=railLamp(i,k);
     float f=wick(i,k);
     int glass=((int)(57+198*f)<<16)|((int)(40+169*f)<<8)|(int)(35+83*f);
     tube(rise(light,-.212f),rise(light,-.107f),.071f,.047f,0x94512d,8);
     eastLight(light,.26f,glass);
    }
   }
   tube(a,rise(a,.81),.165,.098,0xb27d46,7);
   tube(rise(a,.78),rise(a,.97),.119,.005,eastGold,6);
   rod(rise(a,.69),rise(b,.69),.054,eastGold);
   rod(rise(a,.08),rise(b,.08),.042,0x573727);
   loop(j,8){
    V q=between(a,b,(j+.5f)/8),d=mul(r,.25);
    plane(rise(q,.09),rise(add(q,d),.38),rise(q,.68),rise(sub(q,d),.38),zero,j%2?0x632535:0x3d3141,255);
    d=mul(d,.28);q=along(q,n,-.012f);
    plane(rise(q,.26),rise(add(q,d),.38),rise(q,.5),rise(sub(q,d),.38),zero,eastGold,255);
   }
  }
 }
}
static void eastCourt(void){
 if(ch<4)return;
 int priorDetail=cheap;cheap=0;
 eastPavement();
 eastRim();eastProps();qantara();
 if(rcAtRim(v(0,1.88,-7.96),3.17)||rcState()==FREE){
  eastPiers(ch==6);
  if(ch==6)eastTower();else eastArch();
 }
 flush(0,stone);cheap=priorDetail;
}
static void eastKeepFx(void){
 if(eastTour()&&pathChoice==1&&pathTicks<46)loop(i,18){
  float t=pathTicks/46.f;
  V p=v(-3+.83f*t*sinf(i*7.1),1.04+1.13f*t-2.2f*t*t+.09f*cosf(i),-.99f+.62f*t*cosf(i*2.37));
  V r=mul(right,.042f),w=mul(top,.119f*cosf(i+frame*.21f));
  plane(add(p,r),add(p,w),sub(p,r),p,zero,0xbedfff,(1-t)*241);
 }
 if(eastTour()&&pathAction==2){
  V p=v(3,1,-.94);
  float size=.23f+.64f*(pathTime%90)/90.f;
  V last=along(p,eastX,size);
  loop(i,24){
   float a=(i+1)*TAU/24;
   V q=add(p,v(size*cosf(a),size*sinf(a),0));
   plane(last,q,between(p,q,1.04),between(p,last,1.04),zero,pathTime>=24&&pathTime<=64?JADE:VIO,239);last=q;
  }
 }
 // Glass dust hangs between the reflections.
 loop(i,73){
  V p=mul(dir(i*2.39f),7.68);
  float t=(frame+i*171)%233/233.f;
  p.x+=.47f*sinf(i+t*TAU);
  p.y=.14f+3.57f*t;
  if(!rcAtRim(p,.2f))continue;
  V w=mul(right,.021f),a=mul(top,.059f);
  plane(add(p,w),add(p,a),sub(p,w),sub(p,a),zero,0xbbddff,173*sinf(t*PI));
 }
}
static void eastLakeFx(void){
 loop(i,8){
  V p=mul(dir((i+.5f)*TAU/8),7.94f);
  if(rcAtRim(rise(p,1),1.3)){
   eastHalo(along(rise(p,1),unit(sub(eye,p)),.17),.301,0x87f0ff,44);
   loop(j,7){
    V q=along(rise(p,.024),unit(mul(p,-1)),1.1f+.31f*j);
    float s=.085f*(1+sinf(frame*.059f+j*4+i));
    V w=mul(right,s),z=mul(unit(p),.066);
    plane(add(q,w),add(q,z),sub(q,w),sub(q,z),zero,0xa2f8ff,85-9*j);
   }
  }
 }
 loop(i,27){
  float t=(frame+i*23)%96/96.f;
  V p=rise(mul(dir(i*2.138f),6.06f+.707f*cosf(i*8.21f)),.019f);
  if(rcVisible(p,.69))ring(p,.08f+.56f*t,.024f-.017f*t,0,TAU,0xb9eefe,87*(1-t),13);
 }
 if(rcState()==STUDY||rcState()==FINALE)return;
 loop(i,count+1){
  Actor*a=mob+i;
  if(!a->hp||a->speed<.17f||(!i&&altitude>.06f))continue;
  float t=((frame+i*13)%31)/31.f;
  V center=rise(along(a->p,dir(a->ang),-.22f*t),.021);
  ring(center,.1f+t*.51f,.032,0,TAU,0xaeecff,123*(1-t),19);
 }
}
static void eastCityFx(void){
 // The city's three signal fires converge on the opened ward. The
 // embers follow the captain as he recoils. No extra combat random calls.
 if(rcState()==PLAY&&ch==6&&rallyTicks&&mob[1].hp){
  float clock=126-rallyTicks;
  loop(j,3){
   V p=mul(dir((j-1)*1.18f),7.25f);
   V target=rise(mob[1].p,.07f);
   float t=(clock-8*j)/39.f;
   if(t<0)continue;
   if(t<1.4f)loop(k,15){
    float u=t-.027f*k;if(u<0||u>1)continue;
    V ember=rise(between(p,target,u),1.9f*(1-u)+2.35f*sinf(PI*u));
    if(rcVisible(ember,.26f)){
     if(!k)eastHalo(ember,.24f,GOLD,100);
     sprite(ember,.064f-.0027f*k,k<3?0xffefa7:0xff9129,211-13*k);
    }
   }
   float a=(clock-39-8*j)/40.f;
   if(a>=0&&a<1)ring(target,.35f+1.71f*a,.054f*(1-a),0,TAU,GOLD,180*(1-a),40);
  }
 }
 // Let light settle on the parapet without releasing particles.
 if(rcState()==FREE){
  float pull=ease(age,11,32)*(1-ease(age,39,64));
  if(pull>0){
   eastHalo(eastPalm,.105f+.037f*pull,0x88fff4,94*pull);
   eastHalo(along(eastClapper(),unit(sub(eye,eastClapper())),.21f),.38f,0x88fff4,97*pull);
  }
  loop(i,14)loop(k,3){
   V w=railLamp(i,k);
   float glow=wick(i,k);
   if(glow<=.001f||!rcVisible(w,.35f))continue;
   V glass=along(w,unit(sub(eye,w)),.085f);
   eastHalo(glass,.248f,0xffa23e,91*glow);
   eastHalo(glass,.083f,0xffde85,135*glow);
  }
  // House lights are fixed to the panorama by answerWindows().
 }
 loop(i,(rcState()==FREE||rcState()==TRAIL||rcState()==CLEAR?0:115)){
  float t=((frame+i*79)%182)/182.f;
  float radius=7.38+.74f*cosf(2*i);
  V p=rise(mul(dir(i*2.31f+.113f*t),radius),.14f+4.f*t);
  if(!rcAtRim(p,.1))continue;
  sprite(p,.019f+.008f*cosf(i),0xffc977,sinf(t*PI)*185);
 }
 if(eastTour()&&pathAction){
  float t=pathTime/26.f;
  ring(v(0,.034,-4.5),.66f+2.84f*t,.078f,0,TAU,GOLD,224*(1-t),44);
 }
}
static void eastEffects(void){
 if(ch<4)return;
 if(ch==4)eastLakeFx();else if(ch==5)eastKeepFx();else eastCityFx();
}
static void eastShot(V*look,float*az,float*rad,float*elevation){
 if(state!=FREE||ch!=6)return;
 // From the silenced bell to the hand, rise to Layla's eyes and finally
 // give the city time to answer. Keep the hero outside the close-up.
 float follow=ease(age,0,49),resolve=ease(age,46,90),riseOut=ease(age,399,550);
 V catchAt=add(princessPos,v(.05,1.45,.29));
 V portrait=add(princessPos,v(.123,1.56,.28));
 V opening=v(-.29,1.623,-6.31);
 *look=between(between(between(opening,catchAt,follow),portrait,resolve),v(0,2.06,-5.67),riseOut);
 float side=hero.p.x<-.17f?-1:1;
 *az=side*(1.069f-.389f*follow-.238f*resolve+.233f*ease(riseOut,0,.15f)-1.048f*ease(riseOut,.31f,1.f));
 *rad=3.71f-2.29f*follow-.401f*resolve+6.59f*riseOut;
 // Follow the hand to eye level as the thread is released.
 float reveal=ease(age,81,113),gestureRoom=pulse(age,35,75,113);
 *rad+=.21f*gestureRoom-.18f*reveal;
 look->y+=.03f*reveal-.038f*gestureRoom;
 *elevation=.123f+.085f*pulse(age,5,43,84)-.044f*follow-.063f*resolve+.084f*riseOut;
 // Cut from the open hand to a shared eye line, then reveal the lamps.
 if(age>=114){
  // Keep the conversation on one side of the line. Let the person
  // speaking come into three-quarter view, then return to the pair.
  if(age<339){
   V z=rise(hero.p,1.61f),l=add(princessPos,v(.06f,1.553f,.25f));
   float bearing=yaw(sub(princessPos,hero.p));
   int reply=age>=251;
   float t=reply?ease(age,251,357):ease(age,114,248);
   *look=between(reply?l:z,reply?z:l,.072f+.032f*(1-t));
   *az=bearing+(reply?.65f:2.43f)+(reply?.09f:-.14f)*t;
   // Start wide enough for the count. Move in through the pause.
   // Leave space for his counting fingers, then settle before the
   // answer. Hold her last look without moving into the cut.
   float resolve=reply?ease(age,267,319):ease(age,153,224);
   *rad=(reply?.938f:1.007f)-(reply?.221f:.286f)*resolve;
   look->y+=(reply?.023f:.035f)*resolve;
   // Track toward the clear side as Zayd closes the distance.
   // Keep his near pauldron off the lens until the shared shot.
   *az+=(reply?.176f:.114f)*resolve;
   if(reply)look->y+=.032f*resolve;
   *elevation=reply?.045f:.012f;
   return;
  }
  V a=hero.p,b=along(princessPos,v(.06,0,.25),1);
  // Let the two performances meet in profile before the city answers.
  if(age<404){
   float close=ease(age,339,403);
   *az=yaw(sub(b,a))+1.52f-.095f*close;
   *look=rise(between(a,b,.51f),1.632f+.014f*close);
   *rad=.92f-.059f*close;
   *elevation=.043f;
   return;
  }
  V both=rise(between(a,b,.53f+.05f*ease(age,232,285)),1.456f);
  float axis=yaw(sub(b,a))+1.47f;
  *az=axis-.18f*ease(age,114,360)+wrap(.68f-axis+.18f)*riseOut;
  *look=between(both,v(0,2.06,-5.67),riseOut);
  *rad=1.78f+.53f*(len(sub(a,b))-1.2f)-.22f*ease(age,112,361)+5.61f*riseOut;
  *elevation=.051f+.072f*riseOut;
 }
}
