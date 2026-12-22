// The royal quarter. The intarsia, silk, water and ash share the simulation
// clock so pauses, camera cuts and scripted replays retain the same motion.
static int westActive(void){return ch==0||ch==1||ch==3;}
static int westAzure(void){return ch==0?0x771929:ch==1?0x34234d:0x107570;}
static int westBrass(void){return ch==0?0xffbc51:ch==1?0xd9ad7b:0xfce4b5;}
static V westArc(V p,float a,float r){return add(p,v(r*cosf(a),r*sinf(a),0));}
static void westSpan(V a,V b,float w,int color){
 V h=mul(unit(cross(sub(b,a),v(0,0,1))),w);
 plane(sub(a,h),add(a,h),add(b,h),sub(b,h),zero,color,255);
}
static void westCircle(V p,float r,float w,int col){
 V a=westArc(p,0,r);
 loop(i,24){
  V b=westArc(p,(i+1)*TAU/24,r);
  plane(a,b,between(p,b,1+w/r),between(p,a,1+w/r),zero,col,255);a=b;
 }
}
static void westJewel(V p,float r,int c){
 loop(j,8){
  V a=westArc(p,j*PI/4,r),b=westArc(p,(j+.5f)*PI/4,r*.57f);
  V d=westArc(p,(j+1)*PI/4,r);
  plane(p,a,b,p,zero,j%2?c:0xffedbf,255);
  plane(p,b,d,p,zero,c,255);
 }
}
// Continuous strips share boundaries. The radial stone UVs are in world
// space. No coplanar decals or depth flicker at the points of a star.
static void westFloor(void){
 V center=v(0,.009,0);
 int brass=westBrass(),rim=westAzure();
 int dark=ch==0?0x352332:ch==1?0x151e3a:0x154652;
 int stoneColor=ch==0?0x6c4b44:ch==1?0x394465:0x628682;
 int n=ch==0?72:64;
 loop(i,n){
  V a=center,b=center;
  float ra[2][13];
  loop(k,2){
   int j=i+k;
   float petal=ch==0?(j%2?.87f:j%4?1.68f:2.26f):
               ch==1?(j%4?j%2?.71f:1.05f:1.77f):1.29f+.48f*cosf(j*PI/8);
   float line=ch==0?2.49f:ch==1?(j%4?1.82f:2.35f):petal+.37f;
   float rr[]={.32f,.39f,petal-.046f,petal,line,line+.065f,2.77f,2.82f,6.26f,6.31f,j%2?6.45f:6.72f,6.82f,6.91f};
   memcpy(ra[k],rr,sizeof rr);
  }
  int colors[]={rim,brass,i%2?rim:(ch==0?0xb7532d:ch==1?0x604276:0x1c9286),brass,dark,brass,
                rim,brass,stoneColor,brass,rim,dark,brass};
  V da=dir(TAU*i/n),db=dir(TAU*(i+1)/n);
  loop(j,13){
   if(j<8)colors[j]=dye(colors[j],j<6?.64f:.79f);
   V c=along(center,da,ra[0][j]),d=along(center,db,ra[1][j]);
   if(j==8||j==6||j==4){
    V p[]={a,c,d,a,d,b};
    loop(l,6)put(p[l],zero,colors[j],230,p[l].x*.245f,p[l].z*.245f);
   }else plane(a,c,d,b,zero,colors[j],255);
   a=c;b=d;
  }
 }
 if(ch==3){
  ring(center,6.92,.105,0,TAU,0x369e98,255,64);
  ring(center,7.025,1.94,0,TAU,0x0d5157,255,64);
  ring(center,8.97,.12,0,TAU,brass,255,64);
 }
 flush(0,stone);
}
// Hanging paired silk panels. Individual folds move with a lag down the
// cloth. A plated edge and a brocade stripe catch the light on each fold.
static void westCurtain(V p,V tangent,V inward,int sign,float phase){
 V last[3];
 loop(i,12){
  float t=i/11.f,s=sinf(PI*t),wave=sinf(frame*.038f-3*t+phase);
  V midpt=along(rise(p,4.95f-4.22f*t),inward,.17f+s*(.13f+.083f*wave));
  float drape=.65f*(1-smooth(t*1.6f))+.29f*ease(t,.63f,1);
  midpt=along(midpt,tangent,sign*(.21f+drape+.042f*wave*t));
  float width=.125f+.63f*drape;
  V row[3];
  loop(j,3){
   row[j]=along(rise(midpt,j==1?-.10f:0),tangent,(j-1)*width);
   if(i&&j){
    V a=last[j],b=row[j];
    if(j==2){
     a=between(last[1],last[2],.88f);b=between(row[1],row[2],.88f);
     plane(a,last[j],row[j],b,zero,0xebac4d,255);
    }
    rcEnamel(last[j-1],a,b,row[j-1],j==1?0xd02130:0x921428,230,.58f,.33f);
   }
  }
  if(i==7||i==10){
   V a=along(row[0],inward,.06),b=along(row[2],inward,.06);
   plane(a,b,rise(b,.068),rise(a,.068),zero,GOLD,255);
  }
  memcpy(last,row,sizeof row);
 }
}
static void westBrazier(V p,int fxPass){
 int ash=ch==1;
 float h=ash?.78f:1.11f;
 if(!fxPass){
  tube(p,rise(p,.18),.55,.39,0x6d4541,8);
  tube(rise(p,.18),rise(p,h-.27),.28,.16,0xa4754a,8);
  tube(rise(p,h-.31),rise(p,h-.21),.19,.26,0xffbc58,8);
  tube(rise(p,h-.21),rise(p,h),.23,.5,0x7a4331,10);
  tube(rise(p,h),rise(p,h+.06),.54,.53,0xcf8c47,10);
  disc(rise(p,h+.068),.43,ash?0xc889ff:0xffcd73,255);
  return;
 }
 V origin=rise(p,h+.06);
 loop(j,8){
  float t=frame*.135f+8*j+p.x;
  V base=along(origin,dir(j*2.4f),.23f*sinf(j*1.56f));
  V midpt=along(rise(base,.23f+.059f*cosf(t)),right,.06f*sinf(t));
  V tip=along(rise(midpt,.21f+.12f*cosf(1.28f*t)),right,.105f*sinf(t-1.33f));
  V w=mul(right,.13f);
  plane(sub(base,w),add(base,w),along(midpt,w,.65),along(midpt,w,-.65),zero,ash?0xcd7fff:0xff8121,155);
  plane(along(midpt,w,-.65),along(midpt,w,.65),tip,tip,zero,ash?0xa97eff:0xf86015,139);
  plane(along(base,w,-.6),along(base,w,.6),midpt,midpt,zero,ash?0xfdeaff:0xffffa0,190);
 }
 loop(j,8){
  float t=((frame+j*13)%66)/66.f;
  sprite(along(rise(origin,.22f+t*1.58f),right,.33f*sinf(7*j+t*3)),.022f*(1-t*.7f),ash?VIO:GOLD,227*(1-t));
 }
 loop(k,5)disc(rise(p,.016f),.37f+.27f*k,ash?0x964dff:0xff6721,(37-5*k)*(1+.21f*sinf(frame*.23+p.x)));
}
// The two blackened screens at Ash Gate are real openwork: intersecting
// diagonal slats leave the mountains and sunset visible through the gaps.
static void westScreen(V p,V x){
 int brass=westBrass();
 loop(k,2){
  V a=along(p,x,k?.83f:-.83f);
  tube(a,rise(a,3.67),.125,.088,0x46303b,6);
  tube(rise(a,3.59),rise(a,3.76),.141,.015,brass,6);
 }
 loop(i,3){
  V a=rise(p,.12f+1.64f*i);
  V b=along(a,x,.83),c=along(a,x,-.83);
  plane(b,c,rise(c,.09),rise(b,.09),zero,brass,255);
 }
 loop(i,2)loop(k,2)loop(j,7){
  float y=.2f+1.64f*i,offset=.40f*(j-3);
  float lo=max(-.8f,-.8f+offset),hi=min(.8f,.8f+offset);
  V a=rise(along(p,x,k?lo:-lo),y+.8f+lo-offset);
  V b=rise(along(p,x,k?hi:-hi),y+.8f+hi-offset);
  plane(a,b,rise(b,.047),rise(a,.047),zero,k?0xa06538:0x804436,255);
 }
}
// The white stone aqueduct sits outside the duel. Water is emitted across
// its whole lip. Gravity spreads the individual glossy streaks as they fall.
static void westFall(V p,V x,V inward,int k,int fxPass){
 float h=k%2?2.15f:3.33f;
 V lip=rise(along(p,inward,.15),h);
 if(!fxPass){
  loop(j,2){
   V q=along(p,x,j?1.31:-1.31);
   tube(q,rise(q,.43),.36,.31,0x6e9d82,8);
   tube(rise(q,.43),rise(q,h),.263,.213,0xd5cba9,8);
   tube(rise(q,h-.15),rise(q,h+.22),.25,.32,0xa6b79c,8);
   tube(rise(q,h+.19),rise(q,h+.27),.335,.34,GOLD,8);
   tube(rise(q,h+.255),rise(q,h+.7),.24,.019,0x1a8777,8);
   loop(b,6){
    V a=rise(q,h+.31f);
    float phase=k+b*2.57f+j;
    V d=dir(phase),e=add(a,mul(d,.67f));
    V b0=rise(between(a,e,.47),.23+.14f*sinf(b*6+k));
    V edge=mul(cross(d,up),.11);
    plane(a,sub(b0,edge),rise(e,-.17f-.11f*cosf(phase)),add(b0,edge),zero,b%2?0x558749:0x1e604b,255);
   }
  }
  V a=along(lip,x,-1.29),b=along(lip,x,1.29);
  rcEnamel(a,b,rise(b,-.27),rise(a,-.27),0x97f6da,247,3.67,.5);
  plane(a,b,rise(b,.07),rise(a,.07),zero,0xffedab,255);
  V c=along(a,inward,-.09),d=along(b,inward,-.09);
  rcEnamel(c,d,rise(d,-h),rise(c,-h),0x247473,230,1.4,1.6);
  return;
 }
 float open=(rcState()==EXPLORE&&pathChoice)?ease(pathTicks,3,61):0;
 loop(j,20){
  float offset=(j-9.5f)*.113f;
  V q=along(lip,x,offset);
  q=along(q,inward,.033*sin(j*17.6+k));
  V a=along(rise(q,-.161f),inward,.27f);
  V b=along(rise(q,.039f-h),inward,.69f+.13f*cosf(3*j));
  V w=mul(x,.061f);
  int color=j%3?0x77e0cc:0xcafaff;
  int strength=110+40*sinf(frame*.16f+13*j+k);
  plane(sub(q,w),add(q,w),add(a,w),sub(a,w),zero,0xe9fff8,160);
  plane(sub(a,w),add(a,w),add(b,w),sub(b,w),zero,color,strength);
  float t=((frame+13*j+9*k)%42)/42.f,u=max(.0f,t-.22f);
  V m=between(a,b,t*t),n=between(a,b,u*u);
  w=mul(w,j%2?.41f:.15f);
  plane(sub(n,w),add(n,w),add(m,w),sub(m,w),zero,0xdbfff2,145);
  float f=((frame+j*23)%31)/31.f;
  V spray=along(rise(b,1.28f*f*(1-f)),inward,.53f*f);
  sprite(spray,.043f*(1-f),WHITE,192*(1-f));
  if(j%3==0){
   V pt=along(b,inward,.18);
   ring(pt,.11f+f*.47f,.036,0,TAU,0xbcf5f4,151*(1-f),12);
  }
 }
 // Thin ribbons of mist. Each point has its own opacity.
 V start=along(p,inward,.9f);
 loop(i,8){
  float t=(i-4)*.34f;
  V a=along(start,x,t),b=along(start,x,t+.34);
  V u=rise(a,.31f+.12f*sinf(frame*.096f+i)),w=rise(b,.31f+.12f*sinf(frame*.096f+i+1));
  int alpha=108+39*open;
  put(a,zero,0xa2e8d1,alpha,0,0);put(b,zero,0xa2e8d1,alpha,0,0);put(w,zero,WHITE,0,0,0);
  put(a,zero,0xa2e8d1,alpha,0,0);put(w,zero,WHITE,0,0,0);put(u,zero,WHITE,0,0,0);
 }
}
static float westOpening(void){
 return rcState()==GATE?ease(pathTicks,0,83):rcState()==EXPLORE&&pathChoice?ease(pathTicks,0,44):0;
}
// Each portal has an individual archivolt, spandrels, tiled skirting and
// cut-brass doors. Recessed layers sit in front of the original balustrade.
static V westArchPoint(V o,float a,float r){
 float y=sinf(a),x=cosf(a);
 if(ch==0){x*=1+.52f*y;y*=1.12f;}
 if(ch==1){y+=.37f*(1-fabsf(x));}
 if(ch==3){float lobe=1+.09f*fabsf(sinf(a*9));x*=lobe;y*=lobe;}
 return add(o,v(x*r,y*r,0));
}
static void westPortal(void){
 if(!rcAtRim(v(0,1.5,-7.79),2.8))return;
 int brass=westBrass(),ink=westAzure(),stone=ch==0?0xb97445:ch==1?0x5e4e69:0xc7d6b6;
 float open=westOpening();
 // The tunnel's warm far plane remains visible between the opening leaves.
 rcBlock(v(0,0,-8.71),1.68,.13,3.65,0x191722);
 loop(i,3){
  float w=1.14f-.27f*i,h=2.21f-.16f*i;
  V a=v(-w,0,-8.49f+i*.056f),b=v(w,0,a.z);
  plane(a,b,rise(b,h),rise(a,h),zero,0x37202d+i*0x1a0b01,255);
  V m=v(0,h,a.z),prev=rise(b,h);
  loop(j,16){
   V q=westArchPoint(m,(j+1)*PI/16,w);
   plane(m,prev,q,m,zero,0x37202d+i*0x1a0b01,255);prev=q;
  }
 }
 // A hanging lamp and the steps that lead up to it.
 V lamp=v(0,2.06,-8.24);
 rod(lamp,rise(lamp,1.05),.017,brass);
 tube(rise(lamp,-.24),lamp,.028,.15,0xffb342,8);
 tube(lamp,rise(lamp,.23),.152,.016,0xffebae,8);
 westJewel(add(lamp,v(0,0,.166)),.129,0xffde82);
 if(open>0)loop(i,5){
  V s=v(0,0,-6.69f-i*.36f);
  float h=open*(i+1)*.129;
  rcBlock(s,1.24,.185,h,stone);
  rcFloor(0,s.z,h+.012f,1.25,.181,ink);
  rcFloor(0,s.z+.155f,h+.014f,1.25,.028,brass);
 }
 V center=v(0,2.36,-7.68);
 // Diagonally planked doors, chased brass and split medallion.
 loop(k,2){
  float sign=k?1:-1,step=sign*open*1.36f;
  V a=v(step,0,-7.99),b=along(a,v(sign,0,0),1.31);
  rcEnamel(a,b,rise(b,2.45),rise(a,2.45),ch==1?0x443650:0x6d3423,230,1,1.9);
  V c=rise(a,2.43f),q=rise(b,2.43f);
  loop(i,18){
   V t=westArchPoint(c,(i+1)*PI/36,1.31f);t.x=step+sign*(t.x-step);
   plane(c,q,t,c,zero,ch==1?0x352943:0x603522,255);q=t;
  }
  V base=add(a,v(0,0,.04));
  loop(j,6){
   V p=along(base,v(sign,0,0),j*.217f);
   float h=2.35+sqrtf(1.64f-.046f*j*j);
   westSpan(p,rise(p,h),j?.013f:.033f,j?0x2b1a24:brass);
  }
  loop(j,3){
   V t=rise(base,.23f+j*1.02f);
   V s=along(t,v(sign,0,0),1.29);
   westSpan(t,s,.055,0xb68550);
   loop(n,5)westJewel(add(between(t,s,.12f+n*.194f),v(0,0,.037)),.048,0x783d1c);
  }
  V lock=add(base,v(sign*.31,1.18,.097));
  westJewel(lock,.28,brass);westCircle(add(lock,v(0,-.139,.053)),.118,.026,0xe6a64c);
  V pier=v(sign*1.73,0,-7.6);
  // Side leaves disappear behind the piers.
  rcBlock(add(pier,v(.46*sign,0,-.13)),.96,.22,3.55,stone);
  V edge=add(pier,v(-sign*.1,0,.26));
  tube(edge,rise(edge,3.17),.24,.21,stone,10);
  loop(j,4){
   float h=(float[]){.02,.31,2.13,2.31}[j];
   tube(rise(edge,h),rise(edge,h+(j?.11f:.27f)),.31,.29,brass,10);
  }
  V m=add(pier,v(.32*sign,.083,.14)),n=add(m,v(.89*sign,0,0));
  rcEnamel(m,n,rise(n,3.26),rise(m,3.26),ch==3?0x8cd9c4:ch==1?0xcbafff:0xffc087,247,1,4);
  loop(j,4){
   V g=rise(add(between(m,n,.5),v(0,0,.045)),.45+j*.76);
   westJewel(g,.301,ink);westCircle(g,.31,.018,brass);
  }
  V top1=add(pier,v(sign*.38,3.53,-.12));
  rcBlock(top1,1.1,.32,.16,brass);
  tube(rise(top1,.16),rise(top1,.57),.49,.32,ink,12);
  tube(rise(top1,.57),rise(top1,.78),.32,.018,brass,12);
  tube(rise(top1,.78),rise(top1,1.19),.043,.006,brass,6);
 }
 // A back arch blocks distant railings even in low-angle shots.
 loop(j,36){
  float a=j*PI/36,b=(j+1)*PI/36;
  V l=westArchPoint(center,a,1.26),r=westArchPoint(center,b,1.26);
  V p=add(l,v(0,0,-.4)),q=add(r,v(0,0,-.4));
  plane(l,r,q,p,zero,0x734b39,255);
  V u=westArchPoint(center,a,1.72),w=westArchPoint(center,b,1.72);
  plane(l,r,between(r,w,.16f),between(l,u,.16f),zero,brass,255);
  plane(between(r,w,.16f),between(l,u,.16f),u,w,zero,j%2?ink:ch==1?0xc5a886:0xfad6a7,255);
  plane(u,w,between(center,w,1.036f),between(center,u,1.036f),zero,brass,255);
 }
 if(rcState()==GATE){
  float release=pathTicks?1:ease(cutting,11,29);
  V q=v(0,.99,-4.7),post=v(0,3.72,-7.4);
  V t=between(q,post,release*.73f);
  rod(t,post,.043f,0xce9752);rcKnots(t,2);
  if(release<1)rod(v(0,0,-4.7),v(.85*release,.99*(1-release),-4.7),.052,0x995432);
 }
}
static void westObjects(void){
 if(rcState()!=EXPLORE)return;
 // Ash Gate's iron latch and bronze key. Jade Cascade's capstan and mirror.
 loop(j,2){
  V p=v(j?3:-3,0,-.5);
  float used=pathChoice==j+1?westOpening():0;
  int bronze=0xcb8742,gold=westBrass(),ink=westAzure();
  int metal=ch==1?0x38425b:0x367772;
  disc(rise(p,.024),.64,0x192037,255);
  tube(p,rise(p,.16),.53,.46,metal,8);
  tube(rise(p,.16),rise(p,.205),.46,.446,gold,8);
  tube(rise(p,.205),rise(p,.66),.401,.29,ink,8);
  tube(rise(p,.66),rise(p,.717),.43,.43,gold,8);
  V hub=rise(p,1.22);
  if(ch==1){
   if(!j){
    // Crossbar held by the hasp until the pillar hits.
    loop(k,2){
     V q=add(p,v(k?.32:-.32,.7,0));
     rcBlock(q,.089,.139,.626,metal);
     tube(rise(q,.62),rise(q,.759),.096,.018,gold,6);
     V base=add(p,v((k?.12:-.12)*used,.98-.72*used,.15));
     V end=add(base,v(k?.55:-.55,.31f*used,0));
     rod(base,end,.105,metal);
     rcBlock(add(end,v(0,-.127,0)),.04,.254,.22,bronze);
    }
    if(used<.96){
     V t=add(hub,v(0,-.174-.79*used,.2));
     rcBlock(add(t,v(0,-.14,0)),.162f,.078f,.3,bronze);
     westJewel(add(t,v(0,0,.089)),.137f,VIO);
     westCircle(add(t,v(0,.2f,.023)),.096,.036,gold);
    }
   }else if(used<.99){
    V center=rise(hub,.278+.053*sinf(frame*.065)+.33*used);
    westCircle(center,.164f,.056f,gold);westCircle(center,.126,.019,bronze);
    rod(rise(center,-.16),rise(center,-.625),.044,bronze);
    loop(k,3)rod(rise(center,-.452-.075f*k),add(center,v(k==1?.125:.18,-.452-.075f*k,0)),.03,gold);
   }
  }else if(!j){
   V center=rise(hub,.031);
   float theta=used*PI*.48f+pathStep*TAU/60.f;
   tube(hub,rise(hub,-.55),.071,.119,bronze,6);
   tube(center,add(center,v(0,0,.246)),.113,.12,gold,8);
   westCircle(center,.432,.102,0x66331e);westCircle(center,.492,.031,gold);
   loop(k,8){
    float a=theta+PI*k/4;
    V end=westArc(center,a,.604);
    rod(center,end,.031,bronze);
    rod(westArc(center,a,.544),end,.043,gold);
    V b=westArc(center,a,.465);
    plane(b,rise(b,.07),add(rise(b,.07),v(0,0,-.24)),add(b,v(0,0,-.24)),zero,bronze,255);
   }
  }else{
   V center=rise(hub,.065);
   tube(hub,rise(hub,-.577),.091,.119,bronze,6);
   westCircle(center,.449,.06,gold);westCircle(center,.512,.013,bronze);
   float t=pathAction==2?(pathTime-64)*.055f:frame*.041f;
   loop(k,24){
    float a=k*PI/12;
    V q=westArc(center,a,.451),r=westArc(center,a+PI/12,.451);
    put(q,zero,0x146f78,255,0,0);put(r,zero,0x32afb1,255,0,0);
    put(center,zero,used?0xffffef:0x93cfe6,255,0,0);
    if(k%3==0)westJewel(westArc(center,a,.539),.066,0xefb26e);
   }
   float x=.327f*sinf(t),l=sqrtf(.448*.448-x*x);
   V m=add(center,v(x,0,.014));
   westSpan(rise(m,-l*.92f),rise(m,l*.92f),.019f,0xc4fffe);
  }
 }
}
static void westRim(int fxPass){
 // The north face belongs to the gate. Fire bowls, screened
 // galleries or cascades rhythmically frame the three court plans.
 for(int k=1;k<8;k++){
  float angle=k*PI/4;
  V d=dir(angle),inward=mul(d,-1),x=dir(angle+PI/2);
  V p=mul(d,ch==3?8.48f:7.84f);
  if(!rcAtRim(p,2.5f))continue;
  if(ch==3){westFall(p,x,inward,k,fxPass);continue;}
  if(!fxPass){
   V q=along(p,d,.84);
   if(ch==1)westScreen(q,x);
   else{
    V a=rise(q,4.95f);
    rod(along(a,x,-2.35),along(a,x,2.35),.045,0xa77848);
    loop(j,2)westCurtain(along(q,x,j?1.21:-1.21),x,inward,j?-1:1,angle+j);
   }
  }
  westBrazier(p,fxPass);
 }
}
static void westCourt(void){
 if(!westActive())return;
 int oldCheap=cheap;cheap=0;
 westFloor();
 westPortal();
 westRim(0);
 westObjects();qantara();
 flush(0,brocade);cheap=oldCheap;
}
static void westSluice(void){
 // The Jade door is sealed by a falling sheet. Turn the wheel to drain it,
 // or send a reflection through the sluice to split it from the middle.
 if(rcState()!=EXPLORE)return;
 if(pathAction==2&&pathTime>=46&&pathTime<=82){
  V p=v(3,1.285,-.40);
  float t=sinf(PI*(pathTime-45)/38.f);
  loop(i,4){
   V d=add(mul(right,cosf(i*PI/2)),mul(top,sinf(i*PI/2)));
   V n=mul(cross(d,view),.047);
   V q=along(p,d,t*(i%2?.69f:.38f));
   plane(sub(p,n),q,add(p,n),p,zero,0xffffed,241);
  }
  sprite(p,.066,WHITE,233);
 }
 float drain=pathChoice==1?1:pathStep/60.f;
 float split=pathChoice==2?westOpening():0;
 if(drain>=1||split>=1)return;
 loop(j,22){
  float x=(j-10.5f)*.117f;
  float a=max(0.f,1-drain-ease(split,.59f*fabsf(x),.59f*fabsf(x)+.23f));
  if(a<=.01f)continue;
  float t=((frame+j*37)%47)/47.f;
  V high=v(x,2.37,-7.46),low=v(x,.02,-7.11),w=v(.06f*a,0,0);
  plane(sub(high,w),add(high,w),add(low,w),sub(low,w),zero,j%2?0x47adab:0x96dcc3,107);
  V p=between(high,low,t*t),q=between(high,low,t*t*.62f);
  w.x*=.21f;
  plane(sub(q,w),add(q,w),add(p,w),sub(p,w),zero,0xc2faff,172);
  sprite(rise(low,.09f*t),.07f*a,0xb5fff6,136*(1-t));
 }
}
static void westEffects(void){
 if(!westActive())return;
 westRim(1);
 if(ch==3){
  westSluice();
  loop(i,60){
   float a=TAU*i/60;
   V p=mul(dir(a),7.66);
   if(!rcAtRim(p,.78))continue;
   float t=((frame+i*13)%76)/76.f;
   ring(v(0,.018f,0),7.1f+1.48f*t,.035f,a,a+.101f,0x9beadc,149*sinf(PI*t),3);
  }
  if(rcState()==EXPLORE&&pathChoice==2){
   V src=v(3,1.272,-.51),dest=v(0,3.54,-7.56);
   V w=mul(right,.038f);
   plane(add(src,w),sub(src,w),sub(dest,w),add(dest,w),zero,0xabffff,126);
   loop(i,6){
    float t=((frame+i*13)%71)/71.f;
    sprite(between(src,dest,t),.046,WHITE,192);
   }
  }
 }
 if(ch==1){
  // The copper crescent sits on the violet central tile.
  loop(i,36){
   float a=i*PI/18,b=(i+1)*PI/18;
   V c=v(0,.018,0),f=v(.082,.018,-.04);
   V p=along(c,dir(a),.27),q=along(c,dir(b),.27);
   V l=along(f,dir(a),.179),r=along(f,dir(b),.179);
   plane(l,p,q,r,zero,0xf3ce8a,230);
  }
  // Rotating flakes cross the cold uplight of the violet coals.
  loop(i,123){
   unsigned tick=frame+i*31,cycle=180+i%21;
   unsigned seed=rcHash(i*277+tick/cycle);
   float t=(tick%cycle)/(float)cycle;
   float x=(seed&0xffff)*.000234f-7.68f,z=(seed>>16)*.000231f-7.53f;
   V p=v(x+.97*t+.24*sinf(i+8*t),5.6f*(1-t),z+.22*cosf(13*t+i));
   if(!rcVisible(p,.13))continue;
   V w=mul(right,.031*sinf(frame*.09f+i));
   plane(rise(p,.019),add(p,w),rise(p,-.023),sub(p,w),zero,i%4?0xc9b5d0:0x752839,165);
  }
 }else if(!ch){
  loop(i,72){
   float t=((frame+i*37)%138)/138.f;
   V p=mul(dir(7.31f*i+t*.18f),1.7f+5.1f*fabsf(sinf(i*3.7f)));
   p.y=t*5.44f;
   if(!rcVisible(p,.15))continue;
   V end=add(p,v(.012,.059,.015)),w=mul(right,.011);
   plane(sub(p,w),add(p,w),end,end,zero,i%2?0xff9233:0xffda7e,230*sinf(t*PI));
  }
 }
}
