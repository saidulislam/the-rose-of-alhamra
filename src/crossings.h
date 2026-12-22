// The processional routes use the same z and opening clock as the
// collision plane. All high masonry stays off the central sightline.
// No extra batches, random state, input handling or saved fields.
static void crossPanel(float x,float y,float z,float w,float h,int stone,int glaze,int gold){
 V a=v(x-w,y,z),b=v(x+w,y,z);
 rcEnamel(a,b,rise(b,h),rise(a,h),glaze,247,2*w,h);
 rcBlock(v(x,y+h,z-.09),w+.024,.125,.05,stone);
 rcBlock(v(x,y+.017,z-.055),w,.069,.036,gold);
}
static void crossPier(float x,float z,float h,int body,int gold,int flame){
 V p=v(x,0,z);
 rcBlock(p,.225,.224,.14,body);
 tube(rise(p,.13),rise(p,h-.08),.168,.129,body,8);
 tube(rise(p,h-.12),rise(p,h-.05),.216,.18,gold,8);
 tube(rise(p,h-.05),rise(p,h+.07),.13,.148,flame,8);
 tube(rise(p,h+.07),rise(p,h+.2),.184,.013,gold,8);
}
// Side doors in Ash Gate and the elevated grain hoist at the cascade.
// The window remains lit after a reload even if the two taps were skipped.
static void crossWindow(float x,float z,int gold,int body,int glaze){
 int help=run.lights&(ch==1?ARCH:COURT);
 float t=help?(watchCall==2?ease(watchAge,14,89):1):0;
 float sill=ch==3?1.47:.24;
 V c=v(x,sill+1.17,z);
 rcBlock(v(x,0,z-.24),.93,.22,sill+1.92,body);
 rcBlock(v(x,sill,z),.54,.043,1.25,help?0xffbc69:0x332436);
 loop(i,16){
  float a=i*PI/16,b=(i+1)*PI/16;
  V d=v(cosf(a),sinf(a),0),e=v(cosf(b),sinf(b),0);
  V p=along(c,d,.55),q=along(c,e,.55);
  plane(c,p,q,c,zero,help?0xffbc69:0x332436,255);
  plane(p,q,along(c,e,.72),along(c,d,.72),zero,i%2?gold:glaze,255);
 }
 loop(i,2){
  float s=i?1:-1;
  rcBlock(v(x+s*(.275+.308*t),sill,z+.09),.272,.033,1.18,glaze);
  loop(j,3)rcBlock(v(x+s*(.275+.308*t),sill+.08+.495*j,z+.134),.272,.017,.039,gold);
  rcBlock(v(x+s*.665,0,z+.03),.104,.10,sill+1.19,body);
 }
 rcBlock(v(x,sill+1.88,z-.16),1.03,.43,.097,gold);
 rcBlock(v(x,sill+1.98,z-.16),.98,.39,.192,glaze);
 if(ch==3){
  // A recessed panel below the pulley marks the cistern.
  crossPanel(x,.105,z+.166,.70,1.25,body,glaze,gold);
  loop(i,2){
   float k=i?1:-1;
   rcBlock(v(x+k*.83,.02,z+.11),.092,.092,sill+1.7,glaze);
   rcBlock(v(x+k*.83,sill+.97,z+.11),.12,.115,.086,gold);
   rcBlock(v(x+k*.83,.18,z+.11),.12,.115,.087,gold);
  }
  rcBlock(v(x,sill-.07,z+.12),1,.247,.11,gold);
  float y=1.69-1.05*t;
  V basket=v(x,y,z+.54);
  rcBlock(v(x,2.55,z+.25),.046,.4,.08,0x503324);
  rod(rise(basket,.27),v(x,2.56,z+.54),.016,0xd8a369);
  loop(i,2)rod(rise(basket,.27),add(basket,v(i?.159:-.159,0,0)),.015,gold);
  tube(rise(basket,-.19),basket,.127,.191,0xb66d3d,10);
  tube(basket,rise(basket,.042),.198,.18,gold,10);
 }
}
static void qantara(void){
 int s=rcState();
 if(s!=GATE&&s!=EXPLORE&&s!=SLUICE)return;
 float z=crossZ();
 int stone[]={0x9d4330,0x60405b,0x477789,0x8fa693,0x346884,0x453c61,0x8b443a};
 int glaze[]={0x6d1e2b,0x30284c,0x22516c,0x0e7269,0x1c3a5a,0x21223e,0x561a32};
 int b=stone[ch],m=glaze[ch],gold=ch==5?0xc3ac8c:0xd39b53;
 float open=crossOpen();
 float w=crossWidth(),outer=s==EXPLORE?(ch==6?4.7:6.12):5.44;
 // Continuous causeway in the direction of travel. Pair the enamel
 // borders with existing city colors and carry them up to the doorway.
 float stop=ch==6?-7.22:-6.53;
 float begin=ch==0||ch==6?3.55:z+1.14;
 float l=(begin-stop)*.5f,mid=(begin+stop)*.5f;
 rcPaving(0,mid,.018,w,l,m,230,1.4,3.1);
 loop(i,2){
  float d=i?1:-1;
  rcFloor(d*(w-.052),mid,.021,.022,l,gold);
  rcPaving(d*(w-.2),mid,.022,.101,l,0xe8bb86,247,.45f,l*2);
  float dx=(outer-w)*.5;
  float x=d*(w+dx);
  // Functional gates below the sightline. Behind the player only
  // the top of the rail is visible.
  float h=ch==5?.84:ch==3?.41:ch==1?.78:.515;
  rcBlock(v(x,0,z),dx,.155,h,b);
  crossPanel(x,.045,z+.158,dx,h-.062,b,m,gold);
  int answer=ch==2?riverEcho()>=heard.gap+14*i:
             ch==6?(run.lights&(i?COURT:ARCH)):open>.6;
  crossPier(d*(w+.13),z,h+.42,b,gold,answer?0xffde98:0x533430);
  if(ch==1||ch==3){
   if(!i&&ch==1)crossWindow(-4.06,-5.23,gold,b,m);
   if(i&&ch==3)crossWindow(4.06,-5.3,gold,b,m);
  }
  if(ch==0){
   // Slatted copper fire shutters retract beneath the cut knot.
   float lift=1-open;
   if(lift>0){
    loop(j,5){
     float xx=d*(.21+j*(w-.2)/5);
     rcBlock(v(xx,0,z),.086,.037,lift*(.47+j*.079),b);
     rcBlock(v(xx,lift*(.47+j*.079),z),.087,.039,.038,gold);
    }
   }
  }else if(ch==2){
   // A newly exposed stair over the central sluice. Outboard lights
   // answer from the piers in the same rhythm as the grille.
   loop(j,5){
    float q=z-.25-j*.338;
    rcFloor(d*(w-.365),q,.026,.04,.119,answer?0xffe2a9:0x5fb1ac);
   }
  }else if(ch==6){
   // City watch. Each responding home throws open a bronze shutter.
   if(answer)loop(k,3)rcBlock(v(d*(w+.58+k*.46),.212,z+.18),.093,.035,.182,0xffd581);
  }else if(ch==4){
   // The brake draws weighted chains into the pier.
   loop(k,12){
    float f=k/12.f;
    float drape=pathAction==1?pathStep/60.f:pathChoice==1?1:open;
    float y=h+.23-.21*(1-drape)*sinf(f*PI);
    V p=v(d*(w+.23+f*2.4),y,z);
    rod(p,v(p.x+d*.2,h+.23-.21*(1-drape)*sinf((f+1.f/12)*PI),z),.029,gold);
   }
   crossPier(d*(w+2.63),z,h+.26,b,gold,m);
  }else if(ch==5){
   // In the keep, glass embedded in the parapet answers each echo.
   int lit=pathChoice==2?3:pathAction==2?1+pathStep:0;
   loop(k,3){
    V a=v(d*(w+.48+k*.54),.42,z+.185);
    V u=v(.206,0,0);
    plane(sub(a,u),rise(a,.307),add(a,u),rise(a,-.307),zero,k<lit?0xffe7b0:0x7086aa,255);
   }
  }
 }
 // The heavy grilles vanish below the coping. The signal post
 // and brake on the tower remain untouched.
 if(open<1&&ch!=0){
  float h=(1-open)*(ch==6?.43f:ch==3?.3f:ch==2?.37f:.76f);
  if(ch==2||ch==3||ch==5){
   crossPanel(0,.002,z+.032,w,h,b,ch==3?0x229797:ch==2?0x47607d:0x635897,gold);
  }else{
   loop(i,11)rcBlock(v((i-5)*w/5,0,z),.029,.039,h,b);
   rcBlock(v(0,h,z),w,.06,.059,gold);
  }
 }
}
