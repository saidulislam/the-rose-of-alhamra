// Two batches per page. Draw screen geometry first, then the existing letter atlas.
// No calls to the random stream used by combat, even on the animated title.
static int uiWidth(int f,const char*s){
 int w=0;for(;*s;s++)w+=widths[f][*s-32];return w;
}
static void uiFade(int y0,int y1,int color,int a0,int a1){
 V p=v(0,y0,0),q=v(960,y0,0),r=v(960,y1,0),s=v(0,y1,0);
 put(p,zero,color,a0,0,0);put(q,zero,color,a0,0,0);put(r,zero,color,a1,0,0);
 put(p,zero,color,a0,0,0);put(r,zero,color,a1,0,0);put(s,zero,color,a1,0,0);
}
static void uiStroke(V a,V b,float w,int c,int alpha){
 V d=sub(b,a),h=mul(v(-d.y,d.x,0),w*.5f/max(.001f,len(d)));
 plane(add(a,h),sub(a,h),sub(b,h),add(b,h),zero,c,alpha);
}
static void uiGem(float x,float y,float w,float h,int col,int alpha){
 plane(v(x-w,y,0),v(x,y-h,0),v(x+w,y,0),v(x,y+h,0),zero,col,alpha);
}
static void uiBand(int x,int y,int w,int h,int bevel,int c,int a){
 box(x+bevel,y,w-2*bevel,h,c,a);
 loop(i,2){
  int start=i?x+w:x,edge=start+(i?-bevel:bevel);
  plane(v(start,y+bevel,0),v(edge,y,0),v(edge,y+h,0),v(start,y+h-bevel,0),zero,c,a);
 }
}
static void uiRule(int x,int y,int w,int a){
 box(x,y,w,1,GOLD,a);uiGem(x,y+.5,4,2.5,GOLD,a);uiGem(x+w,y+.5,4,2.5,GOLD,a);
}
static void uiScroll(int x,int y,int w,int h){
 uiFade(0,540,0x020611,60,130);
 uiBand(x,y,w,h,20,0x080f1c,237);
 uiRule(x+26,y+8,w-52,150);uiRule(x+26,y+h-9,w-52,150);
 loop(i,4){
  int ax=i&1?x+w-8:x+8,ay=i&2?y+h-26:y+26;
  uiStroke(v(ax,ay,0),v(ax+(i&1?-18:18),ay+(i&2?18:-18),0),1,GOLD,140);
  uiGem(ax,ay,3,5,GOLD,165);
 }
}
static V uiRay(V p,float angle,float r){
 return add(p,v(sinf(angle)*r,-cosf(angle)*r,0));
}
static void uiTri(V a,V b,V c,int col,int alpha){
 put(a,zero,col,alpha,0,0);put(b,zero,col,alpha,0,0);put(c,zero,col,alpha,0,0);
}
// Eight carved petals. The outer star and inner corolla are offset by half a petal.
static void uiSeal(float x,float y,float radius){
 V center=v(x,y,0);
 loop(i,8){
  float t=TAU*i/8.f,k=TAU/16.f;
  V tip=uiRay(center,t,radius),l=uiRay(center,t-k,.67f*radius),r=uiRay(center,t+k,.67f*radius);
  plane(center,l,tip,r,zero,0x120e19,238);
  uiStroke(l,tip,1.6,GOLD,234);uiStroke(tip,r,1.6,0xb57a38,255);
  V bead=uiRay(center,t+k,.86f*radius);uiGem(bead.x,bead.y,1.8,1.8,WHITE,240);
  V base=uiRay(center,t,.27f*radius),peak=uiRay(center,t,.83f*radius);
  l=uiRay(center,t-.32f,.58f*radius);r=uiRay(center,t+.32f,.58f*radius);
  uiTri(base,l,peak,0xcc3e3e,255);uiTri(base,r,peak,0x762037,255);
  uiStroke(l,peak,1.4,0xffaf66,252);uiStroke(peak,r,1,0xf37f49,250);
  V p=uiRay(center,t+k,radius*.56f),q=uiRay(center,t,radius*.27f),s=uiRay(center,t+2*k,radius*.27f);
  uiTri(q,p,s,i%2?0xe24c37:0xff7341,255);
  uiStroke(q,p,1,GOLD,230);
 }
 uiGem(x,y,radius*.25,radius*.25,GOLD,255);uiGem(x,y,radius*.15,radius*.15,0x991c33,255);
 uiGem(x,y-1,radius*.06,radius*.06,WHITE,255);
}
// Button labels use one measured advance per glyph, including SELECT.
typedef struct {const char*key,*label;} UiKey;
static void uiKeys(int y,int gap,const UiKey*keys,int n){
 int total=(n-1)*gap;
 loop(i,n)total+=uiWidth(0,keys[i].key)+uiWidth(1,keys[i].label)+30;
 loop(pass,2){
  int x=(960-total)/2;
  loop(i,n){
   int w=uiWidth(0,keys[i].key)+20;
   if(!pass){
    uiBand(x,y-16,w,32,8,i?0xdbaa64:0xffdda1,255);
    if(i)uiBand(x+1,y-15,w-2,30,7,0x121925,255);
   }else{
    if(i)text(x+w/2,y-15,0,GOLD,keys[i].key,1);
    else{
     // A dark initial on pale gold needs a single pass, without the usual drop shadow.
     int j=*keys[i].key-32;
     rect(x+5,y-15,96,80,DARK,255,(j%16)/16.f,(j/16)/24.f,1/16.f,1/24.f);
    }
    text(x+w+10,y-20,1,i?WHITE:0xffdb92,keys[i].label,0);
   }
   x+=w+10+uiWidth(1,keys[i].label)+gap;
  }
  if(!pass)flush(5,0);
 }
}
// Centre a tracked inscription. Tint passes from ivory to burnished gold.
static int uiInscription(int x,int y,int f,int tracking,const char*word){
 for(;*word;word++){
  int j=*word-32;float u=(j%16)/16.f,t=(f*6+j/16)/24.f;
  rect(x-5,y+3,96,80,0,235,u,t,1/16.f,1/24.f);
  V p=v(x-5,y,0),q=v(x+91,y,0),r=v(x+91,y+80,0),s=v(x-5,y+80,0);
  int topColor=0xfffee7,bottomColor=f==3?0xffbe5d:0xff9d2b;
  float u1=u+1/16.f,t1=t+1/24.f;
  put(p,zero,topColor,255,u,t);put(q,zero,topColor,255,u1,t);put(r,zero,bottomColor,255,u1,t1);
  put(p,zero,topColor,255,u,t);put(r,zero,bottomColor,255,u1,t1);put(s,zero,bottomColor,255,u,t1);
  x+=widths[f][j]+tracking;
 }
 return x-tracking;
}
static void uiTitle(void){
 uiFade(215,342,0x030716,0,146);uiFade(342,465,0x040918,146,246);uiFade(465,540,0x040918,246,242);
 loop(i,24){
  float t=fmodf(frame*(.0012f+.00025f*(i%3))+i*.381966f,1.f);
  float x=34+(73*i)%893+10*sinf(i*.87f+t*6),y=449-199*t;
  float a=sinf(PI*t);
  uiGem(x,y,3,4,0xff9c44,a*35);uiGem(x,y,1,1.6,0xffce81,a*223);
 }
 loop(i,2){
  int d=i?1:-1;
  loop(j,10)box(480+d*(62+20*j),296,d*20,1,GOLD,215-20*j);
  uiGem(480+d*62,296,7,3,WHITE,245);uiGem(480+d*80,296,3,3,GOLD,245);
  uiGem(480+d*360,452,5,3,GOLD,215);
  box(480+d*17,452,d*343,1,GOLD,118);
 }
 uiGem(480,452,10,4,GOLD,238);uiGem(480,452,6,2,DARK,255);
 uiSeal(480,296,39);
 char status[116],visit[64];
 int beginning=!memcmp(&run,&fresh,sizeof run);
 if(beginning)strcpy(status,"Find Layla before the ninth bell.");
 else if(run.chapter>=7)strcpy(status,run.chapter==8?"All seven chapters complete":"Tower of Alhamra     /     Free Layla");
 else {
  const char *place=run.phase==KNOT?"The silk gate":run.phase==OUTLET||run.phase==STAIRS?"The sluice":run.phase==TUTOR?"Mirror lesson":places[run.chapter];
  snprintf(status,sizeof status,"Saved     /     %s     /     %d of 7 cleared",place,run.chapter);
 }
 snprintf(visit,sizeof visit,"Visit %s",places[selection]);
 UiKey keys[]={{"A",run.chapter==8?"Ending":beginning?"Begin":"Continue"},{"Y",visit},{"X","Gallery"},{"SELECT","Exit"}};
 uiKeys(508,18,keys,4);
 mid(417,0,WHITE,status);
 mid(454,0,JADE,"Left / Right   Choose visit      L   Night Watch      R   Seven Vows");
 int x=(960-uiWidth(2,"THEOF")-uiWidth(3,"ROSEALHAMRA")-12*3-3*25)/2;
 x=uiInscription(x,354,2,3,"THE")+25;
 x=uiInscription(x,338,3,3,"ROSE")+25;
 x=uiInscription(x,354,2,3,"OF")+25;
 uiInscription(x,338,3,3,"ALHAMRA");
}
