// Local dimensions in millimetres. Axis runs toward the point and +Z
// follows the spine. All surfaces rotate with the blade, including wirework.
typedef struct {
 Pose p;
 int brass,light,black,jewel,hide,detail;
} Mount;
static V mountPt(const Mount*m,float x,float y,float z){
 return gripPoint(m->p,x*.001f,y*.001f,z*.001f);
}
static void mountQuad(V a,V b,V c,V d,V n,int color,int mat){
 put(a,n,color,mat,0,0);put(b,n,color,mat,0,0);put(c,n,color,mat,0,0);
 put(a,n,color,mat,0,0);put(c,n,color,mat,0,0);put(d,n,color,mat,0,0);
}
// A pair of tapered rails enclosing an enamel field. A bevel changes
// its highlight direction along every turn of the forged silhouette.
typedef struct {float x,z,u,w;} ForgeLine;
static void chased(Mount*m,const ForgeLine *q,int rows,int mirror,float depth){
 Pose p=m->p;
 V a[2],b[2];
 for(int i=0;i<rows;i++){
  V c=mountPt(m,q[i].x,0,q[i].z*mirror);
  V d=mountPt(m,q[i].u,0,q[i].w*mirror);
  V mid0=between(c,d,.5f);
  float r=m->detail==0?.255f:.177f;
  V line[2]={c,d},face[2]={between(c,d,r),between(d,c,r)};
  if(i){
   V crosswise=unit(sub(d,c));
   V mid1=between(a[0],a[1],.5f);
   for(int sign=-1;sign<=1;sign+=2){
    V faceN=mul(p.side,sign);
    V offset=mul(faceN,depth*.001f);
    V l=add(b[0],offset),h=add(b[1],offset);
    V j=add(face[0],offset),k=add(face[1],offset);
    mountQuad(l,h,k,j,faceN,m->black,255);
    for(int t=0;t<2;t++){
     V u=t?h:l,v0=t?k:j;
     V rim=unit(cross(sub(line[t],a[t]),p.side));
     if(dot(rim,crosswise)*(t?1:-1)<0)rim=mul(rim,-1);
     V n=unit(along(mul(rim,.88f),faceN,.81f));
     int col=i==rows-1?m->light:m->brass;
     if(m->detail==0)mountQuad(a[t],line[t],v0,u,n,col,255);
     else{
      V lip=along(between(a[t],b[t],.35f),offset,.86f);
      V end=along(between(line[t],face[t],.35f),offset,.86f);
      mountQuad(a[t],line[t],end,lip,n,col,255);
      mountQuad(lip,end,v0,u,unit(along(faceN,rim,.28f)),m->light,255);
     }
    }
    if(i==rows-1){
     V endN=unit(along(unit(sub(mid0,mid1)),faceN,.37f));
     mountQuad(c,d,k,j,endN,m->brass,255);
    }
    if(i==1&&q[0].z!=q[0].w){
     V startN=unit(along(unit(sub(mid1,mid0)),faceN,.37f));
     mountQuad(a[0],a[1],h,l,startN,m->brass,255);
    }
   }
  }
  loop(j,2){a[j]=line[j];b[j]=face[j];}
 }
}
// A tapered gold stem. Its cubic handles describe a calligraphic
// stroke in the broad plane of the guard. Both faces are hand-mirrored.
static void damascene(Mount*m,float y,int mirror,float width,ForgeLine a,ForgeLine b){
 V n=mul(m->p.side,y>0?1.f:-1.f);
 V left0=zero,right0=zero;
 int steps=9;
 for(int i=0;i<=steps;i++){
  float t=(float)i/steps,r=1-t;
  float x=r*r*r*a.x+3*r*r*t*a.u+3*r*t*t*b.x+t*t*t*b.u;
  float z=r*r*r*a.z+3*r*r*t*a.w+3*r*t*t*b.z+t*t*t*b.w;
  float tx=r*r*(a.u-a.x)+2*r*t*(b.x-a.u)+t*t*(b.u-b.x);
  float tz=r*r*(a.w-a.z)+2*r*t*(b.z-a.w)+t*t*(b.w-b.z);
  float w=width*(.23f+.77f*sinf(PI*t))/sqrtf(.0001f+tx*tx+tz*tz);
  V left=mountPt(m,x-w*tz,y,(z+w*tx)*mirror);
  V right1=mountPt(m,x+w*tz,y,(z-w*tx)*mirror);
  if(i)mountQuad(left0,right0,right1,left,n,m->light,255);
  left0=left;right0=right1;
 }
}
// The bezel is a raised star with a step-cut stone. Vary facet normals
// and keep a dark girdle, so the gem reads against the bright setting.
static void bezel(Mount*m,float x,float y,float z,float r,int points,int stone){
 V centre=mountPt(m,x,y,z),n=mul(m->p.side,y>0?1.f:-1.f);
 V last=zero,v0=zero;
 int total=points*2;
 float radius=.001f*r;
 for(int i=0;i<=total;i++){
  float a=i*TAU/total;
  V dirA=add(mul(m->p.axis,cosf(a)),mul(m->p.normal,sinf(a)));
  V outer=along(centre,dirA,radius*((i&1)?.574f:1.f));
  V top0=along(centre,n,radius*.10f);
  V inner=along(top0,dirA,radius*.40f);
  if(i){
   V axis=unit(sub(between(last,outer,.5f),centre));
   V normal=unit(along(n,axis,.44f));
   mountQuad(last,outer,inner,v0,normal,(i&1)?m->brass:m->light,255);
   V face=unit(along(n,axis,.67f));
   V crown=along(centre,n,radius*.34f);
   int mat=stone==m->light?255:254;
   put(v0,face,stone,mat,0,0);put(inner,face,stone,mat,0,0);
   put(crown,face,stone,mat,0,0);
  }
  last=outer;v0=inner;
 }
}
// The grip remains inside the 16.32 mm glove envelope between the
// ferrules. Bias-wound leather has a recessed seam at each turn.
static void winding(Mount*m){
 Pose p=m->p;
 int n=m->detail>1?24:m->detail?12:7;
 V ray[25];
 for(int i=0;i<=n;i++){
  float t=i*TAU/n;
  ray[i]=add(mul(p.side,cosf(t)),mul(p.normal,sinf(t)));
 }
 // x0, x1, radius at each end.
 static const float fittings[][4]={
  {-240,94,21.47f,21.47f},{-247,-235,24,22},{86,101,22,26},
  {-237,-235,23,23},{86,88,22.6f,23.5f},{-80,-68,21.8f,21.8f},
  {-80,-78,21.9f,21.9f},{-71,-69,21.9f,21.9f}};
 float shaft=.745f;
 int count0=m->detail>1?8:m->detail?6:3;
 loop(k,count0){
  const float *f=fittings[k];
  V c=along(p.hand,p.axis,.001f*f[0]),d=along(p.hand,p.axis,.001f*f[1]);
  float r=f[2]*.001f,s=f[3]*.001f;
  if(!k||k>4)r*=shaft,s*=shaft;else if(k==1)s*=shaft;else if(k==2)r*=shaft;
  int col=!k?m->hide:k==5?m->black:k>2?m->light:m->brass;
  loop(i,n){
   V l=ray[i],h=ray[i+1];
   V nn=unit(along(add(l,h),p.axis,(f[2]-f[3])*2/(f[1]-f[0])));
   mountQuad(along(c,l,r),along(c,h,r),along(d,h,s),along(d,l,s),nn,col,k?255:254);
  }
 }
 if(m->detail<2)return;
 // Round wire sunk into the seam where the two panels join.
 for(int turn=0;turn<17;turn++)loop(i,n){
  V l=ray[i],h=ray[i+1],nn=unit(add(l,h));
  float x=-.235f+(turn+(float)i/n)*.0178f;
  if(x>-.084f&&x<-.068f)continue;
  V a=along(along(p.hand,p.axis,x),l,shaft*.02183f);
  V b=along(along(p.hand,p.axis,x+.0178f/n),h,shaft*.02183f);
  V d=along(a,p.axis,.0019f),c=along(b,p.axis,.0019f);
  mountQuad(a,b,c,d,nn,0x170e10,254);
  mountQuad(d,c,along(c,p.axis,.00083f),along(d,p.axis,.00083f),nn,0x895f43,254);
 }
}
static void saifHilt(Pose p,int id,int hi){
 // Brass, polished edge, ground, stone, wrap. Each captain carries
 // a mount commissioned in the palette of their own district.
 static const int alloy[][5]={
  {0xc18539,0xffda85,0x142834,0x23cec5,0x3c2423},
  {0xb56933,0xefbd74,0x451e21,0xf07032,0x532b24},
  {0xb3967d,0xf6ddbf,0x432740,0xd288ec,0x3a2028},
  {0x97a5b0,0xe6f4ef,0x143c43,0x19c591,0x243237},
  {0x93aeb9,0xe4f4fc,0x152951,0x77dbfc,0x202438},
  {0xa7672e,0xeec575,0x32261f,0xd37c2b,0x503321},
  {0x817e9c,0xddd9ef,0x231d33,0x9683f3,0x241b2a},
  {0xc68247,0xfac574,0x39181c,0xf33434,0x301713},
  {0x977553,0xd1af82,0x2c2221,0x794024,0x381f1a}};
 int index=p.kind;
 const int *a=alloy[index];
 Mount m={p,a[0],a[1],a[2],a[3],a[4],hi};
 winding(&m);
 // Hook directed toward the cutting edge. The crown turns back
 // underneath the tang. Its wide face carries the temper marker.
 static const ForgeLine hook[]={
  {-243,-23,-243,23},{-259,-26,-261,27},{-276,-29,-280,24},
  {-287,-35,-298,14},{-292,-37,-306,0},{-296,-36,-310,-12},
  {-298,-30,-307,-26}};
 static const ForgeLine stud[]={
  {-242,-21,-242,21},{-265,-24,-269,24},{-282,-21,-285,13},{-286,-17,-288,-5}};
 static const ForgeLine pom[]={{-241,-22,-241,22},{-278,-18,-277,18}};
 if(!id)chased(&m,hook,7,1,20);
 else if(hi)chased(&m,stud,4,1,17);
 else chased(&m,pom,2,1,16);
 // Asymmetrical guards. The shorter horn of the Ash Gate sword
 // bends toward the edge. The Bell Keeper carries straight bars.
 static const ForgeLine goldWing[]={
  {92,0,161,0},{96,23,153,23},{103,45,143,45},{109,68,138,68},
  {111,93,134,93},{109,111,131,115},{102,126,127,136},
  {96,131,116,151},{88,133,102,158},{81,131,91,157},
  {79,128,79,147},{84,123,76,137},{90,121,81,125}};
 static const ForgeLine silverWing[]={
  {97,0,154,0},{105,35,146,35},{110,88,134,88},
  {104,121,128,132},{91,136,107,154},{80,132,86,152},{82,126,77,138}};
 static const ForgeLine plainWing[]={
  {95,0,157,0},{109,87,136,87},{103,121,128,135},
  {89,135,105,156},{81,129,82,149}};
 for(int side=-1;side<=1;side+=2){
  if(!id){
   if(hi>1)chased(&m,goldWing,13,side,13.5f);
   else if(hi)chased(&m,silverWing,7,side,13.5f);
   else chased(&m,plainWing,5,side,13.5f);
  }else{
   const float swept[]={0,-6,12,-11,5,0,-12,9,-3};
   float s=swept[index];
   if(index==2&&side==1)s=-s;
   ForgeLine rival[]={
    {96,0,156,0},{104,27,144,27},{110+s*.3f,48,133+s*.3f,48},
    {111+s,64,132+s,64},{106+s,69,135+s,69},{114+s,77,128+s,77}};
   ForgeLine simple[]={{96,0,155,0},{111,49,134,49},{109+s,73,131+s,73}};
   if(hi)chased(&m,rival,6,side,12);
   else chased(&m,simple,3,side,12);
  }
 }
 // Broad diamond langet straddles both blade shoulders.
 static const ForgeLine plate[]={{86,-7,86,7},{99,-21,99,21},{122,-37,122,37},
  {141,-27,141,27},{156,-19,156,19},{176,-11,176,11},{189,-1,189,1}};
 static const ForgeLine small[]={{89,-6,89,6},{122,-33,122,33},
  {154,-20,154,20},{174,-2,174,2}};
 if(!id&&hi)chased(&m,plate,7,1,25);
 else if(!id||hi)chased(&m,small,4,1,id?19:25);
 if(id&&!hi)return;
 for(int side=-1;side<=1;side+=2){
  float face=side*(id?19.55f:25.55f);
  bezel(&m,122,face,0,id?17:21,hi?8:4,m.jewel);
  if(hi){
   int stone=id?m.jewel:run.blade==2?0x35f6c2:run.blade?0xf7ad34:0x2ba9ce;
   bezel(&m,id?-263:-275,side*(id?17.5f:20.5f),id?-1:-3,id?10:14,6,stone);
  }
  if(hi<2)continue;
  if(!id){
   for(int j=-1;j<=1;j+=2){
    float planeY=side*14.15f;
    damascene(&m,planeY,j,2.25f,(ForgeLine){120,28,114,60},(ForgeLine){134,91,102,139});
    damascene(&m,planeY,j,1.65f,(ForgeLine){103,138,92,151},(ForgeLine){78,134,86,129});
    damascene(&m,planeY,j,1.2f,(ForgeLine){121,105,113,75},(ForgeLine){131,91,119,94});
    damascene(&m,planeY,j,1.9f,(ForgeLine){122,65,118,26},(ForgeLine){142,53,124,46});
    damascene(&m,planeY,j,1.55f,(ForgeLine){119,60,114,34},(ForgeLine){101,44,113,46});
    damascene(&m,planeY,j,1.46f,(ForgeLine){118,111,116,123},(ForgeLine){107,120,114,115});
    damascene(&m,planeY,j,1.03f,(ForgeLine){110,128,96,132},(ForgeLine){89,145,96,140});
    damascene(&m,planeY,j,1.3f,(ForgeLine){122,80,117,70},(ForgeLine){130,61,125,75});
    damascene(&m,face,j,1.4f,(ForgeLine){139,5,149,16},(ForgeLine){157,3,176,0});
    damascene(&m,face,j,1.05f,(ForgeLine){151,9,142,3},(ForgeLine){153,1,149,6});
    damascene(&m,face,j,1.17f,(ForgeLine){103,8,94,1},(ForgeLine){96,13,106,12});
    damascene(&m,side*20.6f,j,1.4f,(ForgeLine){-265,10,-255,7},(ForgeLine){-250,13,-246,8});
   }
   damascene(&m,side*20.6f,1,1.72f,(ForgeLine){-289,-6,-305,-11},(ForgeLine){-294,-30,-301,-28});
  }else{
   for(int j=-1;j<=1;j+=2){
    float s=((float[]){0,-6,12,-11,5,0,-12,9,-3})[index];
    if(index==2&&j==1)s=-s;
    damascene(&m,side*12.7f,j,1.45f,(ForgeLine){123,31,126+s*.22f,48},(ForgeLine){118+s*.7f,56,122+s,62});
    bezel(&m,121+s,side*12.6f,j*68,5,4,m.jewel);
   }
  }
 }
}
