#include "laylaMesh.h"
#include "laylaStep.h"
// A closed ceremonial qamis with a fitted, high collar, brocade overskirt,
// embroidered tiraz sleeve bands and a gilt eight-point court clasp.
static void naraStar(V center,V f,V r,float scale){
 V p=rise(center,scale);
 for(int i=1;i<=16;i++){
  float a=i*(PI/8),rad=scale*(i%2?.58f:1.f);
  V q=along(rise(center,rad*cosf(a)),r,rad*sinf(a));
  V m=along(center,f,.24*scale);
  put(p,f,0xf6bc52,255,0,0);put(q,f,0xdfbd79,255,0,0);put(m,f,0x955022,255,0,0);
  p=q;
 }
 tube(along(center,f,.19*scale),along(center,f,.32*scale),scale*.34,scale*.27,0x753054,8);
}
// Cabochon set into a rolled bronze bezel. The narrow inner facets use
// independent normals, so their highlights move when the portrait turns.
static void courtGem(V p,V n,V r,float size){
 V y=unit(cross(r,n));
 V prev[5];
 if(state!=STUDY&&size<.01f){
  V x=mul(r,size),v0=mul(y,size);
  plane(add(p,x),add(p,v0),sub(p,x),sub(p,v0),n,0xd39e55,255);return;
 }
 int count=state==STUDY?(size>.01f?24:10):8;
 loop(i,count+1){
  float a=TAU*i/count;
  V radial=along(mul(r,.83f*cosf(a)),y,sinf(a));
  V at[5];
  loop(k,5){
   float h=((float[]){-.25f,.16f,.24f,.19f,.49f})[k];
   float w=((float[]){1,.99f,.86f,.73f,.47f})[k];
   at[k]=along(along(p,n,h*size),radial,w*size);
   if(i&&k){
    V norm=unit(along(n,radial,((float[]){0,3,.65f,-.67f,.81f})[k]));
    int shade=k==4?(i%3==1?0x653656:0x442239):k==3?0x744327:k==2?0xefbd77:0xa9733b;
    plane(prev[k-1],prev[k],at[k],at[k-1],norm,shade,255);
   }
  }
  if(i){
   V apex=along(p,n,.57f*size);
   put(prev[4],n,0x7a416b,255,0,0);put(at[4],n,0x51244b,255,0,0);
   put(apex,n,0x391331,255,0,0);
  }
  memcpy(prev,at,sizeof at);
 }
}
#include "tiraz.h"
#include "veil.h"
#include "starfall.h"
// Cross sections in local meters. The wider back forms a short train.
static void naraSilk(V pos,V f,V r,float wind,float breath,float incline,V glide[2],int fine){
 float profile[37][4];
 loop(i,37){
  profile[i][0]=laylaMesh[i][12][1]*.0001f;
  profile[i][1]=(laylaMesh[i][12][0]-laylaMesh[i][36][0])*.00005f;
  profile[i][2]=(laylaMesh[i][0][2]-laylaMesh[i][24][2])*.00005f;
  profile[i][3]=(laylaMesh[i][0][2]+laylaMesh[i][24][2])*.00005f;
 }
 courtStep(pos,f,r);
 enum {ROWS=sizeof profile/sizeof profile[0]};
 int seg=fine?(state==STUDY?48:24):16;
 // The closed underdress is bound from the top of the hips to the neck.
 // Floor and train stay planted as the torso bends forward.
 V hip=armorAt(pos,f,r,0,.905f,0);
 V neck=armorAt(pos,f,r,0,1.385f+breath,incline);
 ClothSpine rig=clothRig(hip,neck,unit(along(r,f,.073f*sinf(frame*.033f))),r,.48f);
 SectionFit form[ROWS];
 loop(j,ROWS)form[j]=sectionFit(1,(profile[j][0]-.905f)/.48f);
 ClothBone sections[ROWS];
 loop(j,ROWS)sections[j]=clothCourse(&rig,profile[j][0]-.905f);
 static DrapeBand skirt,train;
 V root[DRAPE_SPANS],hem[DRAPE_SPANS],outer[DRAPE_SPANS];
 loop(i,DRAPE_SPANS){
  float a=TAU*i/DRAPE_SPANS,x=sinf(a),z=cosf(a);
  root[i]=armorAt(hip,f,r,.19f*x,0,.15f*z);
  hem[i]=armorAt(pos,f,r,.434f*x,.021f,.411f*z-.091f);
  outer[i]=armorAt(pos,f,r,.484f*x,.123f,.461f*z-.112f);
 }
 drapeBand(&skirt,root,hem,mul(r,.026f*wind),.042f,.135f,1);
 drapeBand(&train,root,outer,along(mul(r,.038f*wind),f,-.00047f),.031f,.178f,1);
 if(unseenRoyal(1))return;
 V points[ROWS][49],norms[ROWS][49];
 for(int k=0;k<=seg;k++){
  float a=k==seg?0:TAU*k/seg,s=sinf(a),c=cosf(a);
  V sway=drapeSample(&skirt,k/(float)seg);
  float sweep=dot(sway,along(mul(r,c),f,-s));
  for(int j=0;j<ROWS;j++){
   float y=profile[j][0],fall=1-ease(y,.03,1);
   // Soft vertical gathers driven by the train. Lower-frequency pleats
   // hold their silhouette at the distant gameplay level of detail.
   float pleats=fine?10:4;
   float gather=pulse(y,.02f,.56f,.988f);
   float tail=fall*max(0.f,-c);
   float wave=pleats*a+.77f*sinf(3*a)+1.1f*y+(wind*5+sweep*6)*fall;
   float ridge=sinf(wave);
   float fold=1+(.009f+.059f*fall+.069f*gather)*ridge
            +.021f*gather*cosf(2*wave)+.035f*fall*sinf(a*5+wind*5)
            +.037f*pulse(y,1.018f,1.088f,1.31f)*sinf(7*a+9*y);
   // Four asymmetric gathers under the sash, releasing over the knee.
   float grain=a+.064f*sinf(4*a+.15f)+.044f*wind;
   float knee=pulse(y,.07f,.40f,.86f);
   fold+=tail*.16f+.037f*gather+.029f*knee*cosf(12*grain-.27f*y);
   fold+=.057f*knee*c*max(c,0.f)*sinf(a*3+.49f);
   fold-=.021f*pulse(y,.42f,.74f,.99f)*cosf(6*a+2.35f*y);
   float reliefFit=.0001f*zenobiaFit[j][(k*48/seg)%48];
   fold=1.f+.46f*(fold-1.f)+reliefFit;
   float scallop=.006f*fall*(1+ridge)+.011f*gather*sinf(4*a+3*y);
   scallop+=(.009f*s+.008f*sinf(3*a))*pulse(y,.8f,1.006f,1.21f);
   float shoulder=ease(y,1.12f,1.34f)*(1-ease(y,1.355f,1.38f));
   fold+=shoulder*(.011f*sinf(11*a+21*y)+.009f*sinf(7*a-23*y));
   scallop-=.013f*c*ease(y,1.31f,1.38f);
   const short *bind=laylaMesh[j][(48*k/seg)%48];
   V rest=v(bind[0]*.0001f*fold+wind*fall*fall,
            bind[1]*.0001f-.905f+scallop,bind[2]*.0001f*fold);
   // A line from the gathered waist to the extended arm carries the
   // diagonal stress. Anchor the collar and the centre of the placket.
   V pull=glide[s>0];
   float tension=dot(pull,f)*ease(fabsf(s),.1f,.92f);
   float dart=pulse(y,1.02f,1.16f,1.31f);
   rest.z+=dart*c*(.009f*sinf(31*y+2*s)+.19f*tension*sinf(43*y+6*s));
   // High closed collar and raglan seam. Keep the waist seam level,
   // allowing the back and shoulder cap to follow the leading arm.
   float curve=relief(y-1.27f,.147f);
   float roll=clamp(dot(pull,up)*39.f,-1.f,1.f);
   float back=max(0.f,-c);
   float blade=relief(fabsf(s)-.55f,.33f);
   rest.x+=s*(.009f*curve-.007f*relief(y-1.077f,.099f));
   rest.z-=back*curve*(.009f*blade+.003f*roll);
   rest.y+=shoulder*s*s*(-.027f+.012f*roll)-.008f*curve*s*tension;
   rest.z+=.005f*curve*c*(blade-.6f);
   // The left supporting leg carries the waist, with the right knee softly
   // bent under the leading panel. Restore the centre line at the neck.
   rest.x-=.024f*pulse(y,.035f,.87f,1.365f);
   rest.z+=.028f*knee*relief(s-.29f,.38f)*max(c,0.f);
   rest.z-=.015f*relief(y-.95f,.27f);
   rest.y+=.013f*pulse(y,.45f,.92f,1.29f)*s;
   rest=sculptCoat(rest,form[j],s,c,tension*16,wind*4);
   rest=dressBody(rest,1,(y-.905f)/.48f,k/(float)seg,s,c,profile[j][1],profile[j][2]);
   // Carved silk channels, leading knee and train. The open mantle
   // and its edging are derived from this same surface below.
   rest=add(rest,bodyStroke(trainClay[j],k,seg));
   // A long train flares behind the ankles. At the shoulder the regalia
   // drapes from the clavicle instead of projecting square at the deltoid.
   float crown=pulse(y,1.10f,1.31f,1.401f);
   float release=ease(y,.03f,.26f)*(1-ease(y,.23f,.97f));
   float train=(1-ease(y,.13f,1.f))*max(0,-c);
   float bias=sinf(5*a+2.8f*y+wind*7);
   rest.x+=s*(.049f*release-.012f*crown+.018f*train*bias);
   rest.z+=c*(.028f*release+.094f*train+.012f*crown*s*s);
   rest.y-=.028f*crown*s*s;
   if(j<11){
    // Uneven knife pleats fan out from the back of the sash. The
    // front opens over the forward knee as the weight shifts.
    float fan=1.f-ease(y,.05f,.89f);
    float angle=grain+.12f*fan*s+.33f*tension*(1-fan);
    float flute=cosf(8*angle+1.22f*y);
    float hem=(.016f*flute-.004f*flute*flute+.009f*sinf(5*angle-.5f))
              *fan*(1-.74f*knee*max(c,0.f));
    rest.x+=hem*s;
    rest.z+=hem*c;
   }
   V fit=clothSkin(sections[j],rest);
   if(j<11){
    float loose=1-ease(y,.02f,.903f);
    fit=along(fit,sway,loose*loose);
    // Let the train pool along the floor. Gathers lift under tension.
    fit.y+=loose*(.89f*sweep*sweep+.007f*(1-ridge));
    fit.y=max(fit.y,pos.y+.008f+.45f*y);
   }
   points[j][k]=along(fit,pull,shoulder*ease(fabsf(s),.21f,.94f));
  }
 }
 for(int j=0;j<ROWS;j++)for(int k=0;k<=seg;k++){
  V side=sub(points[j][(k+1)%seg],points[j][(k+seg-1)%seg]);
  V lengthwise=sub(points[min(j+1,ROWS-1)][k],points[max(j-1,0)][k]);
  norms[j][k]=unit(cross(lengthwise,side));
 }
 for(int j=1;j<ROWS;j++)for(int k=0;k<seg;k++){
  int dist=k<seg/2?k:seg-k-1;
  int gilt=j==2||j==35;
  int panel=dist<seg/12;
  int col=gilt?0xecbd72:j==14?0x683150:j>31?0x411b42:j>15?0xeee1ca:
    panel?0xf2e4c9:dist==seg/12?0xab7863:0xb6a28e;
  int alpha=gilt?255:(j==3||j==14||panel&&(j==5||j==6))?239:242;
  if(j==13||j==15){col=0xb89053;alpha=255;}
  if(j==4){col=0xce9b4f;alpha=255;}
  if(j==7){col=0xe8d9bb;alpha=242;}
  if(j==14||j==3){col=0x6c354d;alpha=239;}
  if(j>30&&j<34){col=j==31?0x9c673c:0x381738;alpha=j==31?255:242;}
  if(dist<seg/8&&j>=6&&j<=12){
   // One continuous embroidered panel. The weave opens out towards the feet.
   #define COUCH(a,b) put(points[a][b],norms[a][b],0xffefd6,233,.5f+4.f*((b)-(k>seg/2?seg:0))/seg,(.972f-profile[a][0])/.814f)
   COUCH(j-1,k);COUCH(j,k);COUCH(j,k+1);COUCH(j-1,k);COUCH(j,k+1);COUCH(j-1,k+1);
   #undef COUCH
   continue;
  }
  // Planar grain on the chest panel avoids pinching at the neck.
  #define SILK(y,x) put(points[y][x],norms[y][x],col,alpha, \
    j>15?dot(sub(points[y][x],neck),r)*6.8f:4.f*(x)/seg, \
    j>15?(profile[y][0]-.09f*profile[y][2])*6.8f:profile[y][0]*1.91f)
  SILK(j-1,k);SILK(j,k);SILK(j,k+1);SILK(j-1,k);SILK(j,k+1);SILK(j-1,k+1);
  #undef SILK
  if(fine&&dist<seg/8&&j==7){
   // Embroidered leaf panels above the hem, broad at the foot
   // and tapered into pointed arches up the central placket.
   V a=along(points[6][k],norms[6][k],.0034f);
   V b=along(points[6][k+1],norms[6][k+1],.0034f);
   V c=along(points[7][k+1],norms[7][k+1],.0034f);
   V d=along(points[7][k],norms[7][k],.0034f);
   V n=unit(add(norms[6][k],norms[6][k+1]));
   V m=along(between(a,b,.5f),n,.001f);
   V p=between(between(c,d,.5f),m,.32f+.18f*(dist&1));
   V x=between(a,d,.19f),y=between(b,c,.19f);
   plane(a,x,p,m,n,0x306276,242);plane(b,y,p,m,n,0x18505f,242);
   V split=mul(unit(sub(b,a)),.0031f);
   plane(sub(x,split),add(x,split),add(p,split),sub(p,split),n,0xd19248,255);
   plane(sub(y,split),add(y,split),add(p,split),sub(p,split),n,0xd19248,255);
   naraStar(along(between(m,p,.31f),n,.002f),n,unit(sub(b,a)),.011f);
  }
  if(fine&&dist<seg/12&&(j==4||j==6||j==15)){
   V a=along(points[j][k],norms[j][k],.003);
   V b=along(points[j][k+1],norms[j][k+1],.003);
   V n=unit(add(norms[j][k],norms[j][k+1]));
   V center=rise(along(between(a,b,.5),n,.004f),j==6?.027f:-.023f);
   V thickness=mul(up,.003f);
   plane(a,center,add(center,thickness),add(a,thickness),n,0xe1a356,255);
   plane(b,center,add(center,thickness),add(b,thickness),n,0xe1a356,255);
   if(!(k%2))naraStar(center,n,unit(cross(n,up)),.008f);
  }
  if(fine&&dist==seg/12&&j<=12){
   int border=k<seg/2?k:k+1;
   V a=along(points[j-1][border],norms[j-1][border],.002);
   V b=along(points[j][border],norms[j][border],.002);
   V side=mul(unit(cross(norms[j][border],up)),.0017);
   plane(sub(a,side),add(a,side),add(b,side),sub(b,side),norms[j][border],0xb48552,255);
  }
 }
 // Fasten the clasp to the moving waist seam.
 V buckle=along(between(points[13][0],points[14][0],.45f),f,.006f);
 opalSeal(buckle,f,r,.046f,0x257078,8);
 
 if(fine&&(state==STUDY||state==FREE)){
  // Thread the fine linked necklace along the curved yoke. Every bead
  // follows the animated cloth, including the lean into the spell.
  for(int side=-1;side<=1;side+=2){
   V prev=zero;
   int links=state==STUDY?30:15;
   for(int i=0;i<=links;i++){
    float t=i/(float)links;
    float row=18.2f+12.73f*t*t;
    int j=(int)row;
    float radius=profile[j][1]+(row-j)*(profile[j+1][1]-profile[j][1]);
    float theta=asinf(.054f*(2*t-t*t)/radius)*seg/TAU;
    int k=(int)theta;
    int a=(k*side+seg)%seg,b=(a+side+seg)%seg;
    V p=between(between(points[j][a],points[j][b],theta-k),
                between(points[j+1][a],points[j+1][b],theta-k),row-j);
    V n=unit(between(norms[j][a],norms[j+1][a],row-j));
    p=along(p,n,.037f-.027f*t*t);
    if(i){
     rod(prev,p,.00105f,i%2?0xc99553:0x9a6839);
     V edge=unit(cross(n,up));
     if(i%5==0) courtGem(p,n,edge,.0056f);
     else{
      V q=between(prev,p,.5f);
      tube(along(q,n,-.001f),along(q,n,.0016f),.0018f,.0011f,0xe7b970,5);
     }
    }else if(side==1){
     V center=along(p,n,.005f);
     V edge=unit(cross(n,up));
     opalSeal(center,n,edge,.024f,0x14716f,8);
     // A teardrop secured to the lowest ray, articulated with the
     // moving placket rather than translated in the camera plane.
     V drop=along(rise(center,-.041f),n,.004f);
     rod(rise(center,-.021f),drop,.0017f,0xe7b86c);
     courtGem(drop,n,edge,.011f);
    }
    prev=p;
   }
  }
 }
 laylaMantle(points,norms,seg,f,r,fine);
 if(fine){shoulderStole(points,norms,seg,f,r,glide);laylaCollar(points,norms,seg,r);}
 // A second, open, floor-length robe. Its free lapels follow curved
 // paths from collar to ankle. The underlying gown remains fully closed.
 if(fine){
  static const float edgeRows[]={7,7,7,7,6.8,6.4,5.8,5.1,4.2,3.2,2.8,2.4,2.4,2.4,2.4,2.4,2.7,3.3,4.1,4.64,4.72,4.74,4.73,4.70,4.66,4.63,4.68,4.78,4.90,5.06,5.22,5.36};
  RobePoint prev[49]={0};
  for(int j=3;j<=31;j++){
   float strength=1-ease(profile[j][0],.09f,1.02f);
   float inset=(edgeRows[j]+.25f*strength+.69f*pulse(j,6,9,12))*(seg/48.f);
   RobePoint row[49];
   for(int k=0;k<=seg;k++){
    float offset=pulse(j,4,10,19)*1.36f*seg/48.f;
    float x=inset+offset+(seg-2*inset)*k/seg;
    int a=(int)x;
    V n=unit(between(norms[j][a],norms[j][a+1],x-a));
    V q=between(points[j][a],points[j][a+1],x-a);
    float a0=TAU*k/seg;
    float width=.021f-.011f*ease(j,19,31)+strength*(.048f+.014f*sinf(7*a0+4*wind)+.011f*cosf(9*a0-4*strength));
    // Extend the rear panels into a scalloped train. Let the
    // garment open out at the shoulder, maintaining the high collar.
    width+=.115f*strength*strength*max(0.f,-cosf(a0));
    float mantle=relief(a0-PI,1.25f);
    width+=mantle*strength*(.024f+.023f*cosf(13*a0+2*strength));
    width+=.029f*pulse(j,5,9,13)*sinf(a0)*sinf(a0);
    // Draw the yoke onto the shoulder instead of building a
    // second hard corner over the sleeve head. Cut the silk on the
    // bias. Ripples open more at the lower end of each gather.
    float darts=pulse(j,15,21,31)*fabsf(sinf(a0));
    float crease=6*a0+.16f*j+.63f*sinf(3*a0)+wind*2;
    width+=darts*(.002f+.007f*cosf(crease));
    width+=strength*.006f*cosf(5*a0+.23f*j);
    n=unit(along(n,cross(n,up),.32f*darts*sinf(crease)));
    float fluting=9*a0+wind*5+strength*2;
    width+=.014f*strength*sinf(fluting);
    n=unit(along(n,cross(n,up),.41f*cosf(fluting)*strength));
    // Offset in the plane of the skirt where the train meets the ground.
    // Following steep normals here folds the trim back through the lining.
    float phi=TAU*x/seg;
    V radial=unit(along(mul(r,sinf(phi)),f,cosf(phi)));
    float support=1.f-ease(j,6,13);
    V seam=unit(between(n,radial,.94f*support));
    V v0=along(q,seam,width);
    v0=along(v0,r,wind*strength*.47f);
    v0.y-=darts*(.017f+.006f*cosf(crease));
    float draw=1-ease(fabsf(a0-PI),1.72f,PI);
    v0=rise(v0,strength*(.012f+.028f*(1-draw)+.013f*cosf(a0*7+wind*3)));
    v0=along(v0,f,-.032f*draw*strength*strength);
    if(j<15)v0=along(v0,r,.018f*sinf(4*a0+wind*5)*strength);
    if(j<=11){
     V lag=sub(drapeSample(&train,x/seg),drapeSample(&skirt,x/seg));
     v0=along(v0,lag,strength*strength);
     // Keep the outer fold above the matching underdress facet.
     float gap=dot(sub(v0,q),seam);
     // Slightly oversize the outer seam at the hem. Keep clear
     // of the folded underdress even at the coarser in-game LOD.
     float room=.017f+.035f*strength;
     if(gap<room)v0=along(v0,seam,room-gap);
     v0.y=max(pos.y+.063f,v0.y);
     v0.y+=(q.y-.029f+.009f*cosf(7*phi)-v0.y)*.94f*support;
    }
    // Measure the lapel along its seam, independent of profile height.
    float run=j>3?prev[k].vv+len(sub(v0,prev[k].p))*3.2f:0;
    row[k]=(RobePoint){v0,n,k*6.f/seg,run};
    if(j>3&&k){
     int d=min(k,seg-k+1);
     int gold=j==4;
     // The embroidered front band runs uninterrupted from yoke to hem.
     int facing=(d==2||(d==3&&j<=16))||j==5;
     int train=d>3&&j>=6&&j<=14;
     int inset=d==4||(d>3&&j==6);
     int col=gold?0xd49e4d:facing?0x63304b:d==1?0x682041:d<=3?0x124449:0x292450;
     if(inset&&j<16)col=0x381833;
     if(train&&j>=7&&!inset)col=dye(0x231f45,.89f+.102f*cosf(8*a0));
     if(j>=15&&d>=4)col=dye(0x281e40,.86f+.12f*cosf(crease));
     if(j>=15&&d<=3)col=dye(col,.79f);
     if(j<=13&&!facing)col=dye(col,.89f+.095f*cosf(fluting));
     robePatch(prev[k-1],prev[k],row[k],row[k-1],col,gold?255:facing?239:242);
     if(d>4&&j>=7&&j<=9){
      // Alternating split palmettes. The gold stem runs along a
      // meridian of the posed robe and each leaf within one facet.
      int step=seg==48?4:2;
      int left=k%step==0,right=(k-1)%step==0;
      if(left||right){
       int a=left?k:k-1,b=left?k-1:k;
       V n0=row[a].n;
       V foot=along(prev[a].p,prev[a].n,.005f);
       V top=along(row[a].p,n0,.005f);
       V out=along(row[b].p,row[b].n,.005f);
       V low=along(prev[b].p,prev[b].n,.005f);
       float span=j==7?.86f:j==8?.69f:.42f;
       V tip=between(top,out,span);
       V mid=between(between(foot,low,span*.73f),tip,.32f);
       V stem=between(foot,top,.26f);
       V h=between(top,foot,.27f);
       plane(stem,mid,tip,h,n0,j==7?0x984042:0x256d67,242);
       V strip=mul(unit(cross(n0,sub(tip,stem))),.0026f);
       plane(sub(stem,strip),sub(tip,strip),add(tip,strip),add(stem,strip),n0,0xd49958,255);
       if(left){
        V edge=mul(unit(sub(top,out)),.0032f);
        plane(sub(foot,edge),add(foot,edge),add(top,edge),sub(top,edge),n0,0xe4b674,255);
        if(j==9)naraStar(along(top,n0,.006f),n0,unit(cross(n0,up)),.026f);
       }
      }
     }
     if(d==1||d==3||(d==4&&j<=16)){
      int edge=k<seg/2?k: k-1;
      V a=prev[edge].p,b=row[edge].p;
      V w=mul(unit(cross(row[edge].n,up)),d==1?.0028f:.0017f);
      a=along(a,prev[edge].n,.002f);b=along(b,row[edge].n,.002f);
      plane(sub(a,w),add(a,w),add(b,w),sub(b,w),row[edge].n,0xb78249,255);
     }
     if(d==1&&j>16&&j<=25){
      V prevMid=between(prev[k-1].p,prev[k].p,.5f);
      V nextMid=between(row[k-1].p,row[k].p,.5f);
      int stitches=1+(int)(len(sub(nextMid,prevMid))/.009f);
      loop(m,stitches){
       V pos=along(between(prevMid,nextMid,(m+.5f)/stitches),n,.0018f);
       V edge=unit(cross(n,up));
       V w=mul(edge,.0022f),h=mul(unit(sub(nextMid,prevMid)),.0035f);
       plane(add(pos,h),add(pos,w),sub(pos,h),sub(pos,w),n,0xd7ac6c,255);
      }
     }
     if(state==STUDY&&d==3&&j>6&&j<=11){
      // Gilt clover-shaped embroidery runs the length of the galloon.
      V a=prev[k].p,b=row[k].p;
      V n=row[k].n,tangent=unit(cross(n,up));
      loop(m,3){
       V pos=along(between(a,b,(m+.5f)/3.f),n,.0035f);
       naraStar(pos,n,tangent,.013f);
      }
     }
     if(j==5){
      V a=along(row[k].p,row[k].n,.003f),b=along(row[k-1].p,row[k-1].n,.003f);
      V width=mul(up,.004f);
      plane(a,b,add(b,width),add(a,width),n,0xc89858,255);
     }
    }
   }
   if(j==12||j==16){
    for(int d=0;d<2;d++){
     RobePoint c=row[d?seg-2:2];
     courtGem(along(c.p,c.n,.002f),c.n,unit(cross(c.n,up)),.007f);
    }
   }
   if(j>=15&&j<=26){
    // Two loops of gilt cord sewn to the lapel edge with three
    // linked turquoise mounts. Follow the animated neckline.
    for(int s=0;s<2;s++){
     int idx=s?seg:0;
     V q=along(row[idx].p,row[idx].n,.004f),p=along(prev[idx].p,prev[idx].n,.004f);
     V edge=unit(cross(row[idx].n,up));
     rod(p,q,.0021f,0xeabd76);
     if(j>=16&&j<=18){
      V n=unit(add(row[idx].n,prev[idx].n));
      V center=between(p,q,.5f);
      opalSeal(along(center,n,.001f),n,edge,.012f,0x005f77,6);
     }
    }
   }
   memcpy(prev,row,sizeof prev);
  }
 }
}
// Bias-cut sleeves. A flattened shoulder, wider elbow seam and close
// wrist follow both arms through the spell without stacked cylinders.
static void naraSleeve(V shoulder,V elbowPoint,V wrist,V out,int fine){
 const float alongArm[]={-.22,-.186,-.109,.039,.23,.31,.335,.456,.478,.63,.86,1,1.11,1.28,1.47,1.7,1.78,1.806,1.934,1.966,2.026};
 const float radius[]={0,.036,.053,.066,.072,.071,.072,.074,.073,.067,.061,.058,.068,.068,.061,.047,.045,.046,.038,.035,.029};
 int slices=fine?(state==STUDY?36:22):8;
 enum {NROWS=sizeof radius/sizeof radius[0]};
 V bicep=unit(sub(elbowPoint,shoulder)),forearm=unit(sub(wrist,elbowPoint));
 // Transport one grain direction from the shoulder to the cuff.
 // Re-projecting against the chest on every ring would spin the seam
 // when the forearm passes across the body.
 RobePoint mesh[37][NROWS];
 V seam=unit(cross(bicep,out)),tip=sleeveRay(bicep,forearm,seam);
 float flex=clamp((1-dot(bicep,forearm))*.5f,0.f,1.f);
 LimbRig rig={{seam,bicep,cross(seam,bicep)},{tip,forearm,cross(tip,forearm)},elbowPoint,flex};
 float upper=len(sub(elbowPoint,shoulder)),lower=len(sub(wrist,elbowPoint));
 V inside=unit(sub(forearm,bicep));
 loop(k,slices+1){
  RobePoint *b=mesh[k];
  float t=k/(float)slices,x=cosf(TAU*t),z=sinf(TAU*t);
  loop(j,NROWS){
   float f=alongArm[j],weight=ease(f,.68f,1.31f);
   float gather=pulse(f,.17f,1.17f,1.82f);
   float crown=pulse(f,-.22f,.06f,.54f);
   float wave=TAU*(fine?6:3)*t+f*3.2f;
   float fold=(.009f*sinf(wave)+.004f*cosf(TAU*4*t-1.7f*f))*gather;
   fold+=.006f*crown*sinf(TAU*7*t+f*4.1f);
   float radius0=radius[j]+.006f*gather+fold+.003f*flex*crown-.006f*relief(f-.52f,.33f);
   radius0+=.003f*flex*gather*sinf(f*26+3*x+2*z);
   // The crescent gusset opens outside the joint, gathering up
   // under the inner elbow. Warp and weft meet above the cuff.
   float gore=pulse(f,.46f,1.22f,1.65f)*max(0.f,-dot(inside,along(mul(seam,x),cross(seam,bicep),z)));
   float warp=.011f*gore*cosf(5*TAU*t-4*f);
   float tuck=.008f*gather*sinf(3*TAU*t+5*f);
   const short *edit=silkSleeve[j][((k*24+slices/2)/slices)%24];
   BindPoint bind={v(x*(radius0+warp)+.0001f*edit[0],
     (f-1)*(f<=1?upper:lower)+tuck-.0001f*edit[1],
     z*(radius0+.016f*gore)+.0001f*edit[2]),v(x,0,z),weight};
   V normal;
   V p=poseSkin(rig,bind,&normal);
   float hanging=gather*max(0.f,-normal.y);
   // A turned bell from the forearm to the elbow, pleated under
   // the wrist to keep the cuff and fingers free.
   float bell=pulse(f,.56f,1.29f,1.72f)*hanging;
   float gatherLine=.007f*cosf(TAU*5*t+f*2.15f)+.004f*cosf(8*TAU*t-1.7f*f);
   p=along(p,normal,pulse(f,.04f,.31f,.58f)*(.013f+gatherLine));
   p=along(p,out,.016f*bell+.007f*crown);
   p=rise(p,-(.045f+gatherLine*2.f)*bell);
   p=rise(along(p,normal,.018f*bell),-.062f*bell);
   p=along(p,normal,.009f*hanging*cosf(5*TAU*t+1.85f*f));
   float crook=max(0.f,dot(normal,inside))*flex*pulse(f,.64f,1.f,1.43f);
   // Collect excess fabric inside the elbow and let the lower seam
   // fall under gravity. The two wrist bands remain on the forearm.
   p=along(p,normal,-.025f*crook+.007f*crook*sinf(33*f));
   p=rise(p,-(.050f+.022f*flex)*hanging-.018f*pulse(f,1.3f,1.57f,1.82f)*max(0.f,-normal.y));
   float swing=state==FREE?pulse(age,394,432,493)-.7f*pulse(age,462,514,565)+.6f*pulse(age,71,100,134):0;
   p=along(p,out,(.013f+.006f*sinf(frame*.036f+f)+.031f*swing)*hanging);
   // Let the sleeve collect towards the elbow as the hand rises.
   float raised=ease(forearm.y,-.4f,.71f);
   p=along(p,forearm,-.029f*raised*bell);
   p=rise(p,-.027f*hanging-.019f*bell+.013f*swing*bell+.032f*raised*bell);
   p=along(p,normal,.009f*raised*gather*max(0.f,-normal.y)*cosf(4*TAU*t-5*f));
   p=along(p,out,-.039f*(1-ease(f,-.22f,.32f)));
   normal=along(normal,bicep,-1.3f*(1-ease(f,-.22f,.08f)));
   // Cut the two embroidered bands on the straight grain. Their
   // weave density is independent of the hanging part of the sleeve.
   float run=j?b[j-1].vv+len(sub(p,b[j-1].p))*5.f:0;
   if(j==6||j==17)run=.06f;
   if(j==7||j==18)run=.25f;
   float repeats=j>=17?1.9f:j>=6&&j<=7?2.35f:3.f;
   b[j]=(RobePoint){p,unit(normal),t*repeats,run};
  }
 }
 // Recalculate normals from both deformed tangents, including the
 // underside of the hanging sleeve and the fold at the elbow.
 loop(k,slices+1){
  RobePoint *b=mesh[k],*a=mesh[(k+slices-1)%slices],*c=mesh[(k+1)%slices];
  loop(j,NROWS){
   V horiz=sub(c[j].p,a[j].p);
   V vert=sub(b[min(j+1,NROWS-1)].p,b[max(j-1,0)].p);
   V normal=unit(cross(vert,horiz));
   float align=dot(normal,b[j].n);
   b[j].n=unit(between(b[j].n,normal,.87f*ease(align,.02f,.61f)));
   if(!k||!j)continue;
   V n=b[j].n;float f=alongArm[j];
   int gilt=j==6||j==8||j==17||j==19;
   int mat=gilt?255:j==7||j==18||j==14?239:242;
   int col=gilt?0xd1a059:j==7||j==18?0x9d5251:j<=5?0x34204b:
    j<=13?0x462658:j==14?0xad4150:j<=16?0x143b51:0x511835;
   robePatch(a[j-1],b[j-1],b[j],a[j],col,mat);
   if(fine&&j>=2&&j<=5){
    // Twin embroidery lines sewn along the outer shoulder seam.
    // The facing follows the surface through every arm position.
    if(k==slices*3/4||k==slices*3/4+1){
     float s0=k==slices*3/4?.59f:.18f;
     V edge[4];
     loop(e,4){
      int row=(e>=2)?j:j-1;
      float w=s0+((e==0||e==3)?0.f:.22f);
      edge[e]=along(between(a[row].p,b[row].p,w),between(a[row].n,b[row].n,w),.0011f);
     }
     plane(edge[0],edge[1],edge[2],edge[3],n,0xd7a867,255);
    }
   }
   if(j==NROWS-1){
    // Fold the facing back into the cuff. Hide the light leaking
    // from the embroidered sleeve inside the wrist opening.
    V seat=along(wrist,forearm,-.008f);
    V u=between(a[j].p,seat,.61f),v0=between(b[j].p,seat,.61f);
    plane(a[j].p,b[j].p,v0,u,unit(along(forearm,n,-.19f)),0x6a3340,255);
   }
   if(fine&&j==13){
    // A second narrow edge below the brocade at the sleeve opening.
    V p=along(a[j].p,a[j].n,.002f),q=along(b[j].p,b[j].n,.002f);
    V trim=mul(unit(sub(b[j].p,b[j-1].p)),.004f);
    plane(p,q,sub(q,trim),sub(p,trim),n,0xd8ad5e,255);
   }
   if(fine&&j==15){
    V p=along(a[j].p,a[j].n,.002f),q=along(b[j].p,b[j].n,.002f);
    V width=mul(forearm,.002f);
    plane(p,q,add(q,width),add(p,width),n,0xbf8d50,255);
    if(k%3==0)courtGem(p,a[j].n,unit(cross(a[j].n,up)),.0057f);
   }
  }
 }
}
// Phase 1 builds the robe and both arms on the costume worker.
// Phase 2 draws them in their original order around the portrait.
static int dressingRoyals;
static int dressPrefix,dressCount;
static void dressDraw(int first);
static void dressLayla(V pos,float angle,float freedom,int phase){
 int fine=len(sub(eye,pos))<5.2f||freedom>.3f;
 if(state==STUDY)angle+=.13f+.043f*sinf(frame*.018f);
 V f=dir(angle),r=dir(angle+PI*.5);
 float t=frame*.045f,loose=ease(freedom,.13,.86);
 float wind=.022*sinf(t)+.019*sinf(.67*t);
 float lift=.027*loose+.005*sinf(t*.76);
 float reach=state==FREE?ease(age,1,34)*(1-ease(age,51,108)):0;

 float pull=state==FREE?pulse(age,39,47,74):0;
 // Let the close hand answer Zayd, then lead the turn to the city
 // with the eyes, shoulder, elbow, wrist and fingertips in that order.
 float reply=state==FREE?ease(age,241,288)*(1-ease(age,320,373)):0;
 float show=state==FREE?ease(age,384,450)*(1-ease(age,478,556)):0;
 // Inhale before recognising the signal, hesitate, then turn
 // through the shoulder. The hand trails the head on the release.
 float inhale=state==FREE?pulse(age,200,238,275):0;
 float exhale=state==FREE?pulse(age,265,315,370):0;
 float turn=state==FREE?pulse(age,364,409,512):0;
 float lean=.039-.038*loose+.032f*reach-.041f*pull;
 lift+=.011f*inhale-.010f*exhale-.023f*pull;
 lean+=.008f*inhale-.012f*exhale-.009f*turn;
 lean+=.025f*reply+.017f*show;
 lift+=.009f*reply+.014f*show;
 #define NP(x,y,z) armorAt(pos,f,r,(x),(y),(z))
 V neck=NP(0,1.385+lift,lean);
 V head=along(rise(neck,.157),f,.019+.016*(1-loose));
 // Shoulder protraction during the reach is shared by the fitted robe
 // and the sleeve. The far shoulder counterbalances the pull.
 float gesture=reach+.66f*reply+.85f*show;
 V glide[2]={along(mul(f,-.012f*gesture),r,-.006f*show),
  rise(along(mul(f,.045f*gesture),r,.018f*show-.011f*reach),.017f*gesture-.009f*pull)};
 glide[0]=rise(along(glide[0],f,-.016f*turn+.011f*exhale),.008f*inhale-.009f*exhale);
 glide[1]=rise(along(glide[1],f,.022f*turn),.005f*inhale-.005f*turn);
 if(phase==2)dressDraw(1);
 else naraSilk(pos,f,r,wind,lift,lean,glide,fine);
 if(phase==1) dressPrefix=num;
 else{
 if(!unseenRoyal(1))throat(neck,f,r,1);
 float look=0;
 if(state==TRAIL&&silkCount){
  float answer=pulse(signalTime,2,16,36)*(1-ease(cutting,0,12));
  head=rise(along(head,f,.017f*answer),-.021f*answer);
  look+=.14f*answer;
 }
 if(state==STUDY)look=-.215f+.047f*sinf(frame*.020f+.77f);
 veilNeck=neck;veilFront=f;veilRight=r;
 royalHead(head,dir(angle+look),dir(angle+look+PI*.5f),1,f);
 if(phase==2){dressDraw(0);return;}
 }
 if(unseenRoyal(1))return;

 V cuff[2];
 for(int i=0;i<2;i++){
  float s=i?1:-1;
  V shoulder=add(along(rise(neck,-.088),r,s*.169),glide[i]);
  V bound=NP(s*.079,1.045+lift,.339);
  V open=i?NP(.178,1.279+lift,.521):NP(-.051,1.187+lift,.224);
  float rest=state==STUDY?1:state==FREE?ease(age,108,173):0;
  V relaxed=NP(s*.069f,1.004f+.066f*i+lift,.249f+.022f*i);
  relaxed=along(rise(relaxed,.008f*sinf(t*.73f+.31f*i)),f,.012f*sinf(t*.57f));
  if(state==STUDY){
   float flex=pulse((frame+20)%255,32,97,211);
   if(i)relaxed=between(relaxed,NP(-.025f,1.196f+lift,.216f),flex);
   else relaxed=rise(along(relaxed,r,-.051f-.027f*flex),-.079f+.036f*flex);
  }
  // Let the free hand draw in over the sash, then rise on
  // the answering breath while the other reaches for the lamps.
  float answer=!i&&state==FREE?ease(age,385,404)*(1-ease(age,466,526)):0;
  float echo=answer*pulse(age,402,431,499);
  if(i){
   float remember=pulse(age,293,311,331);
   relaxed=between(relaxed,NP(.092f-.018f*remember,1.236f+lift+.017f*remember,.284f-.013f*remember),reply);
   relaxed=between(relaxed,NP(.372f,1.382f+lift,.477f),show);
   // Let the wrist travel a low arc on the way out. Ease the
   // elbow back under it before folding the hand into the sleeve.
   float arc=state==FREE?pulse(age,373,407,445)-.49f*pulse(age,475,510,551):0;
   relaxed=along(rise(along(relaxed,f,.055f*arc),-.041f*arc),r,-.036f*arc);
   float lead=state==FREE?pulse(age,396,415,440):0;
   relaxed=along(rise(relaxed,-.016f*lead),r,.042f*lead);
  }else{
   relaxed=along(relaxed,r,-.054f*reply-.114f*show);
   relaxed=rise(along(relaxed,f,.032f*exhale),.017f*inhale-.020f*turn);
  }
  if(!i&&state==FREE){
   // Keep the returning hands on separate levels when they settle.
   float settle=ease(age,146,168)*(1-answer);
   relaxed=rise(along(relaxed,r,-.024f*settle),-.026f*settle);
  }
  if(answer>0){
    relaxed=rise(along(along(relaxed,r,-.051f*answer+.091f*echo),
      f,.026f*answer+.002f*echo),-.019f*answer+.184f*echo);
  }
  open=between(open,relaxed,rest);
  V hand=between(bound,open,loose);
  if(i)hand=between(hand,NP(.251f,1.396f+lift,.411f),reach);
  else{
   hand=rise(hand,reach*.043f);
   // Clear the brocade before the wrist settles toward the sash.
   if(state==FREE)hand=along(hand,f,.082f*(1-ease(age,132,167)));
  }
  // The gesture keys describe the heel of the palm. Solve both arms
  // against those keys, including the resting hand. Interpolating the
  // elbow independently stretched the forearm as the wrist crossed the sash.
  V hint=rise(mul(r,s),-1.51f-.09f*reach);
  V elbowPoint=elbow(shoulder,hand,hint,.283f);
  V fore=unit(sub(hand,elbowPoint));
  V wrist=along(hand,fore,-.041);
  naraSleeve(shoulder,elbowPoint,wrist,mul(r,s),fine);
  V fingers=between(fore,i?rise(f,.11):rise(r,.26),loose);
  fingers=between(fingers,unit(rise(along(mul(r,-s),f,.31f),-.16f)),rest);
  if(i&&state==FREE){
   fingers=between(fingers,unit(rise(along(mul(r,-1.f),f,-.15f),.43f)),reply);
   fingers=between(fingers,unit(rise(along(f,r,.19f),.27f)),show);
  }
  if(i&&state==STUDY){
   float flex=pulse((frame+20)%255,32,97,211);
   fingers=unit(between(fingers,unit(rise(along(mul(r,-1.f),f,-.32f),.61f)),flex));
  }
  V pointing=unit(between(fingers,unit(rise(f,2.35f)),i?reach:0));
  // Carry the wrist through the pose. Cup the reply against the chest,
  // then supinate as the fingertips unfurl toward the city.
  float present=i?show:0,heart=i?reply:0;
  pointing=unit(between(fore,pointing,.62f+.17f*reach));
  if(i&&state==FREE){
   // The hand trails the forearm on the way out. Only once the
   // elbow clears her waist does the index lift toward the lamps.
   float lag=pulse(age,389,409,423);
   float raise=pulse(age,415,437,481);
   float sweep=pulse(age,402,421,446);
   pointing=along(pointing,r,.39f*sweep);
   pointing=unit(rise(along(pointing,f,.14f*lag),-.204f*lag+.121f*raise));
   pointing=unit(between(pointing,fore,.19f*sweep));
  }
  if(answer>0){
    pointing=unit(rise(along(pointing,f,-.095f*answer-.104f*echo),.163f*answer+.24f*echo));
  }
  V thumb=unit(along(up,r,-s*(.24f+.82f*present+.18f*loose)));
  thumb=unit(along(thumb,f,-.26f*reach));
  if(state==STUDY)thumb=unit(along(thumb,f,i?.52f:-1.00f));
  // Pronation exposes the thumb web when catching the thread. The
  // radius crosses back over the ulna as she turns to the lamps.
  if(i&&state==FREE){
   float turnHand=.68f*ease(age,9,38)*(1-ease(age,71,107))
                 +.33f*pulse(age,62,83,105)+1.138f*ease(age,395,438)*(1-ease(age,476,548));
   V radial=unit(along(thumb,pointing,-dot(thumb,pointing)));
   thumb=along(mul(radial,cosf(turnHand)),cross(pointing,radial),sinf(turnHand));
  }
  if(answer>0) thumb=unit(along(thumb,f,-.21f*answer+.26f*echo));
  float spread=.11f+.29f*heart+.72f*present+.53f*reach;
  spread-=.21f*heart*pulse(age,290,312,336);
  gestureHand(wrist,fore,pointing,thumb,s,spread,0,0,fine,heart);
  if(i&&state==FREE)eastPalm=along(along(hand,pointing,.041f),f,.043f);
  if(freedom<.39f){
   V a=along(wrist,fore,-.014f);
   float slip=ease(freedom,.04f,.39f);
   a=rise(a,-.052f*slip);
   for(int k=0;k<3;k++){
    V start=along(a,fore,.014f*(k-1));
    tube(along(start,fore,-.008f),along(start,fore,.008f),.054f,.054f,k==1?0xb18142:0x25577b,14);
   }
   cuff[i]=a;
  }
 }
 if(freedom<.39f){
  float slip=ease(freedom,0,.39f);
  for(int i=0;i<2;i++){
   V a=cuff[i];
   for(int j=1;j<=7;j++){
    float k=j/7.f;
    V b=rise(between(cuff[i],cuff[1-i],.5f*k*(1-slip)),-k*(.015f+.087f*slip));
    b=along(b,f,.042f*sinf(PI*.5f*k)*(1-slip));
    tube(a,b,.012,.012,0x356587,7);a=b;
   }
  }
 }
 #undef NP
}

void princess(V pos,float angle,float freedom){dressLayla(pos,angle,freedom,dressingRoyals?2:0);}
