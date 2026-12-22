// Coordinates in the moving head frame. +Y follows skull pitch, so a nod
// turns the fringe, veil edge and earrings about the same anchor.
typedef struct {V p,right,vertical,front;} Cranial;
static V crownAt(Cranial q,float x,float y,float z){
 return along(along(along(q.p,q.right,x),q.vertical,y),q.front,z);
}
#include "temple.h"
#include "regalia.h"
#include "motionhair.h"
// The reunion uses two fixed curl grids per actor. Keep the cap and
// temple triangles in their original order at the front of each batch.
typedef struct {int rows,cols;} CurlGrid;
typedef struct {GLuint buffer;int first,elements,failed;} CurlOrder;
static CurlOrder *prepareCurls(int group,int quality,int lanes,const CurlGrid grid[2]){
 static CurlOrder orders[5][3];
 CurlOrder *order=&orders[group][quality];
 if(order->failed)return NULL;
 if(order->buffer)return order->first==num?order:NULL;
 int layers=quality==2?2:1;
 int count=num,points=num;
 loop(k,layers){
  count+=lanes*grid[k].rows*grid[k].cols*6;
  points+=lanes*(grid[k].rows+1)*(grid[k].cols+1);
 }
 if(points>65535)return NULL;
 GLushort *indices=malloc(count*sizeof(*indices));
 if(!indices)return NULL;
 loop(i,num)indices[i]=i;
 int at=num,start=num;
 loop(k,layers){
  int rows=grid[k].rows,cols=grid[k].cols,stride=cols+1;
  loop(i,lanes){
   loop(j,rows)loop(l,cols){
    int a=start+j*stride+l,b=a+stride;
    indices[at++]=a;indices[at++]=a+1;indices[at++]=b;
    indices[at++]=b;indices[at++]=b+1;indices[at++]=a+1;
   }
   start+=(rows+1)*stride;
  }
 }
 glGenBuffers(1,&order->buffer);
 GLint bytes=0;
 if(order->buffer){
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,order->buffer);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER,count*sizeof(*indices),indices,GL_STATIC_DRAW);
  glGetBufferParameteriv(GL_ELEMENT_ARRAY_BUFFER,GL_BUFFER_SIZE,&bytes);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,0);
 }
 free(indices);
 if(bytes!=count*sizeof(*indices)){
  if(order->buffer)glDeleteBuffers(1,&order->buffer);
  order->buffer=0;order->failed=1;
  return NULL;
 }
 order->first=num;order->elements=count;
 return order;
}
static void flushCurls(const CurlOrder *order){
 // This indexed batch bypasses flush(). Use the same rigid transform
 // as the skull after the curl simulation in the upright head frame.
 if(floorDraw>=0)floorMesh(floorDraw,0);
 if(num>peak)peak=num;
 bindMode(-1);glBindTexture(GL_TEXTURE_2D,sky[5]);
 glBufferData(GL_ARRAY_BUFFER,num*sizeof(Vertex),data,GL_STREAM_DRAW);
 glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,order->buffer);
 glDrawElements(GL_TRIANGLES,order->elements,GL_UNSIGNED_SHORT,0);
 glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,0);
 num=0;
}
static void silkLocks(Cranial q,int girl,int quality,int rival,int key){
 if(girl&&!rival)parting(q);
 int shot=!girl&&!rival&&state==TRUCE&&age>=240;
 // Match the damp nape silhouette across the gameplay / finale cut.
 // Keep the cheaper grid for the chase, never promote all the escorts.
 int damp=!girl&&!rival&&ch==2&&(state==PLAY||state==FINALE);
 int styled=!rival&&!girl&&(quality||shot||damp);

 V lag[2];settleLocks(q,key,girl,lag);
 if(!rival&&quality)templeLocks(q,girl,quality);
 // Coils are oriented along the local curl, with a rolled cross section
 // and a second layer of finer flyaways following the same guide curves.
 int count=girl?(rival?(quality==2?17:quality?8:5):quality==2?18:quality?13:5):(quality==2?46:shot?30:quality?27:damp?18:12);
 // A continuous underlayer carries the colour under the swept curls.
 // The raised hem clears both ears on a three-quarter view.
 if(!girl){
  int arcs=quality==2?50:quality?24:14;
  Vertex prev[9];
  for(int i=0;i<=arcs;i++){
   float start=styled?1.2f:1.04f;
   float a=start+(TAU-2*start)*i/arcs,x=sinf(a),z=cosf(a);
   float drop=.11f+.107f*ease(1-z,.49f,1.85f)+.011f*sinf(a*7);
   float nape=ease(-z,-.2f,.81f);
   if(styled)drop=.133f+.057f*nape+.0045f*sinf(a*7);
   Vertex row[9];
   loop(j,9){
    float t=j*.125f;
    float width=.103f+.006f*sinf(13*a-3*t)-.014f*(1-ease(t,0,.33f))-(styled?.034f:.018f)*ease(t,styled?.6f:.7f,1);
    V p=crownAt(q,x*width,.062f-t*drop,z*(width+.012f)-.016f-.026f*t*t);
    V n=unit(add(mul(q.front,z),mul(q.right,x)));
    if(styled){
     width-=.009f*(1-ease(t,.17f,.48f));
     // Draw the inner coat towards the neck. Rolling the normal back
     // along the sides keeps the far wall of the shell in shadow.
     float lower=ease(t,.46f,1.f);
     p=crownAt(q,x*(width+.005f*lower),.062f-t*drop,z*(width+.009f)-.014f+.003f*lower);
     n=unit(between(n,mul(q.vertical,-1.f),.94f*lower));
    }
    int c=140+33*cosf(13*a-3*t);
    row[j]=(Vertex){p,n,{c,c,c,255},(148+32*sinf(3*a)+7*t)/650.f,(3+23*t)/325.f};
    if(j&&i){
     data[num++]=prev[j-1];data[num++]=row[j-1];data[num++]=row[j];
     data[num++]=row[j];data[num++]=prev[j];data[num++]=prev[j-1];
    }
   }
   memcpy(prev,row,sizeof row);
  }
 }
 int lanes=girl?2*count:count;
 CurlGrid grid[2];
 loop(fine,2){
  int rows=quality==2?(rival?37:girl?26:22):shot?14:quality?(rival?9:14):damp?8:5,cols=quality==2&&!fine?4:(shot||styled)&&!fine?3:2;
  if(!rival&&fine){rows=quality==2?(girl?18:14):10;cols=1;}
  // Preserve the guides, spacing and taper at the gameplay camera.
  // The player's curls project only a few pixels in a paired shot.
  if(!rival&&!girl&&quality==1&&state==FINALE){rows=9;cols=2;}
  grid[fine]=(CurlGrid){rows,cols};
 }
 // The captains share their own curl grid. In PLAY and FINALE
 // their hair ends the batch, so no extra draw is required.
 int packed=(state==FREE&&!rival&&quality>0)||
            ((rival||!girl)&&(state==PLAY||state==FINALE));
 CurlOrder *order=packed&&!recording?prepareCurls(rival?2:!girl&&(state==PLAY||state==FINALE)?(damp?4:3):girl,quality,lanes,grid):NULL;
 float gust=.003f+.009f*min(1,hero.speed);
 if(state==FREE)gust=.0021f;
 if(state==FINALE)gust+=.027f*pulse(age,cuts[cut].hit-10,cuts[cut].hit+3,cuts[cut].hit+33);
 for(int i=0;i<lanes*((quality==2||shot)?2:1);i++){
  int fine=i>=lanes,k=i%lanes;
  int rows=grid[fine].rows,cols=grid[fine].cols;
  float seed=sinf(13.73f*k),ph=5.46f*k+1.91f*seed;
  float side=k>=count?-1:1;
  float edgeAngle=(quality==2||shot)&&!rival?1.012f:.90f;
  float t=girl?side*(1.084f+.064f*(k%count)):edgeAngle+(TAU-2*edgeAngle)*k/(count-1);
  float front=max(0,cosf(t)),length=girl?.361f+.044f*seed+.016f*sinf(1.8f*k):.258f-.129f*front+.024f*seed;
  float group=0;
  if(styled){
   group=1.73f*t+.78f*sinf(7.f*t)+.39f*seed+.29f*fine;
   // A soft graduation below the ears, with the lowest locks
   // reaching the high collar. Avoid alternating long and short spikes.
   float nape=ease(-cosf(t),-.14f,.9f);
   length=.213f+.029f*nape-.064f*front+.014f*seed+.011f*sinf(5*t);
   if(fine)length+=.0047f*cosf(t*9.f);
  }
  if(rival){
   // Bundle adjacent strands on the same guide. Varying independent
   // phases split the two banks into open angular loops at the jaw.
   float part=(k%count)/(float)(count-1);
   ph=1.64f*side+1.8f*part+.31f*seed+.12f*fine;
   length=(rival==1?.299f:.318f)+side*(rival==1?-.027f:.033f)
        +.012f*seed+.017f*sinf(5*part+side);
  }

  if(girl&&!rival){
   // Under the veil the hair falls in grouped locks, each with a
   // slightly different fibre length and direction of twist.
   // Four separated waves per temple. The ribbon innermost at the
   // cheek winds behind the earring. Its neighbour follows the collar.
   float family=(k%count)*4.f/count;
   ph=side*1.36f+family*.67f+.31f*seed;
   
   length=.364f+.032f*seed+.024f*cosf(t*6.9f)+.017f*side;
  }
  float half=(girl?.012f:quality==2?.012f:styled?(damp&&!quality?.021f:.016f):quality?.026f:.035f)*(fine?.084f:1.f);
  if(rival)half=(quality==2?.0112f:.0138f)*(fine?.075f:1.f);
  Vertex prev[5];
  for(int j=0;j<=rows;j++){
   float u=j/(float)rows,tail=ease(u,.32f,1);
   float curl=(rival==1?13.5f:rival==3?8.f:girl?15:10)*u+ph+1.76f*u*u;
   float loose=sinf(frame*.074f-3.4f*u+seed*.5f);
   if(styled){
    float flow=u-.085f*ease(u,.72f,1.f);
    curl=6.4f*flow+group+.26f*seed+1.37f*flow*flow;
   }
   if(girl&&!rival)curl=10.3f*u+ph+1.32f*u*u;
   float wave=sinf(curl),lift=cosf(curl);
   float a=t+(girl?.097f:.079f)*wave+.17f*(1-u)*sinf(t+1.63f)
            +.087f*tail*loose+(fine?.095f*cosf(curl*.61f):0);
   if(styled)a+=.054f*wave*ease(u,.18f,.79f)+.071f*u*sinf(t*2);
   float s=sinf(a),z=cosf(a);
   float y=.090f-length*u+.011f*tail*lift;
   float radius=(girl?.094f:.102f)+(.009f+.010f*tail)*lift-.032f*(1-ease(u,0,.26f));
   radius+=fine?.005f:0;
   if(girl)radius+=.012f*tail+.008f*sinf(9*u+ph)+(rival?.009f:.004f);
   else radius+=.011f*sinf(u*5+ph*.35f)*tail;
   if(!girl){
    // Keep the roots under the bottom selvedge even during a gust.
    radius=min(radius,.084f+.039f*ease(.024f-y,0,.064f));
    radius-=.003f*ease(.030f-y,0,.046f)*(1-ease(.030f-y,.06f,.115f))*front;
   }
   if(styled){
    radius=.100f+(.006f+.006f*tail)*lift+.003f*sinf(ph)+.004f*fine-.022f*(1-ease(u,.02f,.39f));
    y-=.006f*tail*lift;
   }
   float depth=-.009f+z*(radius+.006f);
   if(!girl)depth-=.019f*front*ease(.041f-y,0,.070f);
   // Draw roots in under the coif. Guide the curls forward of
   // the open veil before the gust can lift their tips outwards.
   if(girl){
    float edge=ease(fabsf(a),1.13f,1.81f);
    float hold=1-ease(u,.32f,.62f);
    radius-=(.016f+.014f*edge)*hold;
    depth+=edge*(.009f+.043f*ease(u,.21f,.52f));
    if(rival)depth+=.012f*tail;
   }
   if(girl)depth+=(.055f+.012f*wave)*ease(u,.43f,.81f)-.012f*ease(u,.15f,.36f);
   else depth-=(.026f+gust*1.31f+.013f*seed)*tail;
   if(styled){
    // Gravity takes over from the curl below the ear.
    float hang=ease(u,.56f,1.f);
    depth+=.033f*hang*(.6f+.4f*max(0,-z));
    radius-=.012f*hang;
    // Only the trailing locks cross the occipital curve. Comb their
    // ends back against it instead of letting them trail tangentially.
    float nape=ease(-z,.04f,.70f);
    float limit=-.119f+.018f*hang+.004f*seed;
    float tip=ease(u,.66f,.96f)*nape;
    depth+=tip*(limit-depth);
    radius+=tip*(.085f-radius);
    y+=.007f*tip;
    // Sweep the lower side locks back from the jaw to the collar.
    depth-=.014f*hang*hang*(1.f-nape);
    radius-=.012f*hang*hang*hang*(1.f-nape);
   }
   if(rival){
    float part=(k%count)/(float)(count-1);
    float gather=ease(u,.16f,.54f),tip=ease(u,.69f,1.f);
    // Ease locks down and forward to the top of the embroidered
    // shoulder. The length parameter is monotonic under a rolled curl.
    float edge=.097f+.014f*part+.0087f*lift+.003f*seed;
    float sweep=.038f-.041f*part+.013f*wave+.051f*tip+.004f*fine;
    radius+=(edge-radius)*gather;
    depth+=(sweep-depth)*gather;
    y=.09f-length*u+.0022f*tail*lift;
   }
   if(girl&&!rival){
    // Reduce the open wire silhouette at the far cheek. Gather the
    // hair over the clavicle in front of the embroidered collar.
    float gather=ease(u,.30f,.63f);
    float track=(k%count)/(float)count;
    float coil=11.4f*u+ph+.35f*tail*sinf(frame*.047f+1.5f*side);
    float offset=track-.44f;
    radius+=gather*(.101f+.019f*sinf(coil)+.009f*seed-radius)*.72f;
    radius+=.006f*pulse(u,.38f,.66f,.94f);
    depth+=gather*(.029f+.064f*ease(u,.50f,.89f)+.017f*cosf(coil)+.009f*seed-depth)*.63f;
    depth-=.018f*pulse(u,.18f,.47f,.73f);
    // Break up the flat wall on the far side of her jaw. Vary depth
    // within a coherent wave rather than rotating all ends together.
    float lower=ease(u,.28f,.76f);
    float sweep=ease(u,.22f,.56f);
    depth+=sweep*(.006f*wave-.011f*offset-.007f+.006f*seed);
    radius+=lower*(.013f*offset+.007f*cosf(1.6f*coil)+.006f*seed);
    y+=lower*.012f*sinf(2.f*t+ph);
    float curlBack=.032f*ease(track,.36f,.88f)*ease(u,.18f,.42f);
    depth-=curlBack;
    depth+=lower*(.004f+.006f*wave);
    // Distal locks rest behind the cheek; keep the profile clear of
    // the lips as the head rises. Pin the far bank to the mantle.
    float held=ease(u,.24f,.57f);
    float arc=.033f+.023f*ease(u,.44f,.81f)+.009f*wave-.022f*offset;
    depth+=(arc-depth)*held*.73f;
    if(side<0){
     // The right part is swept behind the ear and passes under the
     // trailing veil. Its tips then fall over the far shoulder.
     depth-=.046f*ease(u,.17f,.46f)*(1.f-.33f*ease(u,.68f,.95f));
     radius-=.008f*held;
    }
   }
   if(styled){
    // Ease each root under the band and spread the free ends on the
    // nape, starting the sideburns behind the exposed cheekbone.
    float under=1-ease(.027f-y,0,.049f);
    radius-=.011f*under;
    depth*=1-.088f*under;
    depth-=.013f*front*ease(u,.21f,.62f);
   }
   if(damp){
    float hang=ease(u,.36f,.96f);
    // Wet locks hang closer to the neck. Stagger the tips rather
    // than leaving a single straight edge just over the scarf.
    radius-=.007f*hang;
    y-=.010f*hang*(.6f+seed);
    depth+=.006f*hang;
   }
   // Keep the roots locked to the coif. A staggered wave reaches
   // the ends after the shock, then the curl settles back under gravity.
   float tipMotion=tail*tail;
   if(state==PLAY&&lockedSteel.ready&&(key==0||key==lockedSteel.id)){
    float tick=frame-lockedSteel.begin-3.f*u;
    float drag=pulse(tick,0,5,13)-.38f*pulse(tick,8,15,24);
    depth-=(rival?.009f:.014f)*drag*tipMotion;
    y+=.009f*drag*tipMotion*(.85f+.15f*seed);
   }
   if(state==FREE&&girl){
    float rest=ease(age,191,222)*(1-ease(age,260,291));
    y-=.0036f*rest*tipMotion;depth+=.003f*rest*tipMotion;
   }
   V p=crownAt(q,radius*s+gust*loose*tail,y,depth);
   V delay=between(lag[0],lag[1],.5f+.5f*s);
   HairTip *strand=lockState[key].side+(s>0);
   V phase=sub(strand->under,strand->trail);
   V comb=along(phase,q.front,-dot(phase,q.front));
   float spread=clamp(dot(comb,q.right)*s,-.005f,.014f);
   float fall=clamp(dot(comb,q.vertical),-.009f,.012f);
   float mixTip=tipMotion*(.73f-.58f*seed);
   // The short inner layer follows the head while the outer ends trail.
   float layer=clamp(dot(phase,q.front),-.009f,.005f);
   p=along(p,q.front,layer*mixTip);
   p=along(along(p,q.right,s*spread*mixTip),q.vertical,fall*mixTip);
   float follow=tail*tail*((damp?.66f:.89f)+.11f*seed);
   if(!rival&&quality){
    // Offset the phase of neighbouring tips. Only the lower third
    // moves independently and the roots remain embedded in the coif.
    HairTip *guide=lockState[key].side+(s>0);
    V bend=sub(guide->trail,guide->pos);
    V crosswind=along(bend,q.front,-dot(bend,q.front));
    p=along(p,crosswind,tipMotion*(.12f+.23f*seed)*ease(u,.52f,1));
    follow*=.81f+.31f*seed;
   }
   p=along(p,delay,follow);
   if(!rival&&!girl&&styled){
    // Keep fine ends resting against the mass at the nape.
    float hem=ease(u,.55f,.98f);
    p=along(p,q.front,.011f*hem*(1.f-.6f*front));
    p=along(p,q.right,-.007f*hem*s);
   }
   float twist=a+(rival?.26f:styled?.26f:.39f)*wave+(rival?.21f:.15f)*loose*tail;
   if(girl&&!rival)twist-=side*(.19f+.27f*wave)*ease(u,.26f,.69f);
   V n=add(mul(q.right,sinf(twist)),mul(q.front,cosf(twist)));
   V across=cross(n,q.vertical);
   float width=half*(1-.988f*ease(u,styled?.54f:.51f,1))*(.48f+.52f*ease(u,0,.23f));
   if(!rival&&quality==2){
    if(girl)width*=fine?.72f:1.30f-.32f*ease(u,.56f,.89f);
    else width*=fine?.62f:1.16f;
   }
   V radial=unit(along(n,q.vertical,.33f*(1-ease(u,0,.35f))+.38f*wave));
   Vertex patch[5];
   for(int l=0;l<=cols;l++){
    float d=2.f*l/cols-1;
    V at=along(along(p,across,d*width),n,width*(rival?.36f:styled?.33f:.44f)*(1-d*d));
    V norm=unit(along(radial,across,d*(rival?.93f:styled?.60f:.72f)));
    if(styled){
     // The last centimetres tuck under, catching much less of the
     // blue rim light which would otherwise glare through the locks.
     float shadow=ease(-z,.15f,.62f)*ease(u,.64f,.86f);
     norm=unit(along(norm,q.vertical,-2.25f*shadow));
    }
    float shine=max(0.f,1.f-4.f*fabsf(lift-.58f));
    int tint=clamp(177+31*seed-48*d*d+8*lift+shine*32+(fine?47:0),95,255);
    if(!rival)tint=clamp(185+24*seed-28*d*d+12*wave+shine*19+(fine?47:0),104,255);
    float ux=girl?465+22*sinf(ph)+4*wave+d*6:139+35*sinf(ph)+4*wave+d*7;
    float vy=girl?8+23*u:5+27*u;
    patch[l]=(Vertex){at,norm,{tint,rival==1?tint*.77f:tint,rival==1?tint*.65f:tint,235},ux/650.f,vy/325.f};
   }
   if(order){
    memcpy(data+num,patch,(cols+1)*sizeof(Vertex));
    num+=cols+1;
    continue;
   }
   if(j)loop(l,cols){
    data[num++]=prev[l];data[num++]=prev[l+1];data[num++]=patch[l];
    data[num++]=patch[l];data[num++]=patch[l+1];data[num++]=prev[l+1];
   }
   memcpy(prev,patch,(cols+1)*sizeof(Vertex));
  }
 }
 if(order)flushCurls(order);
}
static void pendantDrop(Cranial q,V anchor,float side,int detail){
 float phase=frame*.065f+side;
 V f=unit(along(q.front,q.right,.61f*side)),rt=cross(f,up);
 V hang=unit(along(mul(up,-1.f),rt,.086f*sinf(phase)));
 V mid=along(anchor,hang,.022f),tip=along(mid,hang,.024f);
 tube(anchor,along(anchor,f,.004f),.0065f,.0045f,0xf3ba62,8);
 V last=anchor;
 int steps=detail?16:8;
 for(int i=1;i<=steps;i++){
  float a=TAU*i/steps;
  V next=along(along(mid,hang,-.022f*cosf(a)),rt,.012f*sinf(a)*(1-.18f*cosf(a)));
  rod(last,next,.00145f,0xe8b974);last=next;
 }
 // A cut spinel hung by a small bail. Alternate the crown facets.
 rod(along(anchor,hang,.001f),along(mid,hang,-.012f),.0013f,0xca9245);
 V apex=along(mid,f,.005f),heel=along(mid,f,-.003f);
 V prior=along(mid,hang,-.012f);
 int facets=detail?12:6;
 for(int i=1;i<=facets;i++){
  float a=TAU*i/facets;
  V edge=along(along(mid,hang,-.012f*cosf(a)),rt,.0072f*sinf(a)*(1-.35f*cosf(a)));
  V normal=unit(cross(sub(prior,apex),sub(edge,apex)));
  if(dot(normal,f)<0)normal=mul(normal,-1);
  int hue=i==2?0xaac6ef:i%3==1?0x474b98:i%3==2?0x292259:0x685db6;
  plane(prior,apex,edge,heel,normal,hue,255);prior=edge;
 }
 rod(tip,along(tip,hang,.008f),.0026f,0xe2aa53);
}
// The veil's eight-pointed couching hugs each cell of the selvedge.
// Rays share the cloth normal but the inset turquoise boss is faceted.
static void brooch(V p,V n,V across,V down,float scale,int gem){
 V outer[16];
 for(int i=0;i<=16;i++){
  float a=TAU*i/16,rad=scale*(i%2?.59f:1);
  V pt=along(along(p,across,rad*cosf(a)),down,rad*sinf(a));
  if(i) {
   V last=outer[i-1];
   int gold=i%2?0xeac67d:0xa66433;
   put(last,n,gold,255,0,0);put(pt,n,gold,255,0,0);
   put(along(p,n,.0005f),n,0xf9d49f,255,0,0);
  }
  if(i<16)outer[i]=pt;
 }
 if(!gem)return;
 for(int i=0;i<8;i++){
  V edge=along(between(p,outer[i*2],.49f),n,.0009f);
  V next=along(between(p,outer[(i*2+2)%16],.49f),n,.0009f);
  V norm=unit(along(n,unit(sub(edge,p)),.56f));
  int tone=i==5?0xe2cafa:i<4?0x4d1f56:0x904198;
  put(edge,norm,tone,255,0,0);put(next,norm,tone,255,0,0);
  put(along(p,n,.006f),norm,tone,255,0,0);
 }
}
static float drapeCurve(const float *a,float t){
 int k=min(9,(int)t);float f=t-k;
 float b=a[k],c=a[k+1],p=(c-a[max(k-1,0)])*.5f,s=(a[min(10,k+2)]-b)*.5f;
 return b+f*(p+f*(3*(c-b)-2*p-s+f*(2*(b-c)+p+s)));
}
#include "drape.h"
static V veilNeck,veilFront,veilRight;
static void laylaVeil(Cranial q,int poseOnly){
 // The brow follows the skull. From the nape down the fabric slides
 // over the shoulder line, lagging behind both turns and head gestures.
 static DrapeBand veil;
 V seam[DRAPE_SPANS+1],pattern[DRAPE_SPANS+1];
 loop(i,DRAPE_SPANS+1){
  float t=1.29f+(TAU-2.58f)*i/DRAPE_SPANS;
  seam[i]=crownAt(q,.132f*sinf(t),-.024f,.133f*cosf(t)-.029f);
  pattern[i]=along(along(rise(q.p,-.408f),veilRight,.249f*sinf(t)),veilFront,.239f*cosf(t)-.088f);
  pattern[i]=between(pattern[i],crownAt(q,.24f*sinf(t),-.408f,.24f*cosf(t)-.088f),.38f);
 }
 V air=along(mul(veilRight,.0013f*sinf(frame*.045f)+.0008f*sinf(frame*.03f)),veilFront,-.00064f);
 drapeBand(&veil,seam,pattern,air,.035f,.084f,0);
 if(poseOnly)return;
 // Gold selvedge and a second line of couching follow the actual fold.
 static const float heights[]={.154,.148,.131,.100,.058,.004,-.060,-.133,-.221,-.335,-.503};
 static const float widths[]={.0000,.057,.100,.123,.132,.130,.134,.145,.170,.20,.223};
 int fine=state==STUDY||state==FREE;
 int steps=state==STUDY?100:state==FREE?54:32,div=state==STUDY?6:state==FREE?4:2;
 V prev[61],pn[61];
 for(int i=0;i<=steps;i++){
  V cur[61],cn[61];
  float u=(float)i/steps;
  V sway=drapeSample(&veil,u);
  float turn=dot(sway,veilRight);
  float border=1-ease(min(i,steps-i),3,10);
  loop(k,10*div+1){
   float v=k/(float)div;
   float tail=ease(v,4,10);
   float open=1.395f-.31f*ease(v,0,4)+.27f*tail;
   // Ease the embroidery around the forehead and let one edge fall further forward.
   float edge=sin(PI*u);
   open-=.16f*ease(v,2,6)*(1-.64f*tail);
   // Sweep the trailing panels behind the armholes. The sleeve
   // crowns can advance past the edge of the shoulder while reaching.
   open+=.71f*ease(v,5.3f,8.9f)+.42f*pulse(v,5.1f,7.25f,9.6f);
   float t=open+(TAU-2*open)*u;
   // Let the actual hem displacement drive the loose folds instead
   // of oscillating the whole veil with the same phase.
   float twist=.044f*sinf(1.63f*v+.41f)+tail*(1.72f*turn+.018f*sinf(frame*.018f-v*.54f));
   t+=twist*ease(v,1,5);
   float a=13*t+.38f*v+.19f*sinf(frame*.031f-v*.25f)+turn*tail*8;
   float gather=1.2f*v+2.2f*sinf(t*3)+.23f*cosf(5*t+v);
   a+=.57f*sinf(5*t+.71f*v);
   float flute=.67f*sinf(a)+.31f*sinf(2*a+gather);
   // The embroidered band damps transverse ripples through the shoulder turn.
   flute*=1-.78f*border*ease(v,4.7f,6.3f);
   float w=drapeCurve(widths,v)+(.006f+.018f*tail)*flute*ease(v,0,4);
   w+=.0036f*sin(3*v+2*t)*ease(v,0,2);
   // Let the two free corners turn over the shoulder, with the
   // centre hanging lower down the back. Fold the narrow facing in.
   float facing=ease(v,6.1f,10.f);
   float overhang=facing*(.065f*edge+.018f*sin(5*t+turn*8));
   float depth=cosf(t)*(w+.007f)-.012f-.041f*tail+.098f*(1-ease(v,0,3.4f));
   depth-=.086f*ease(sinf(u*PI),0,1)*(1-ease(v,0,2.9f));
   depth+=tail*.014f*sinf(6*t-.86f*v+.039f*frame);
   float lift=.0025f*cosf(3*v+.48f)*sinf(t)*ease(v,0,2.5f)+.005f*flute*edge*ease(v,0,3);
   depth+=.006f*sinf(1.6f*v+2*t)*ease(v,0,3)+.009f*ease(v,0,1);
   // A turned edge around the brow holds the crown proud, but lets the
   // bias-cut silk hang closer to the temples and cheeks.
   float lip=1-ease(min(i,steps-i),0,4);
   depth+=lip*(-.0035f+.003f*sinf(v*1.67f+.35f))*pulse(v,0,2,5);
   lift-=lip*.002f*pulse(v,0,1,4);

   lift-=overhang;
   depth+=facing*(.018f+.048f*(1-edge));
   cur[k]=crownAt(q,sinf(t)*w,drapeCurve(heights,v)+lift,depth);
   if(v>5){
    float free=ease(v,5,10);
    V hung=along(along(rise(q.p,drapeCurve(heights,v)+lift),veilRight,sinf(t)*w),veilFront,depth);
    V pt=along(between(cur[k],hung,.75f*free),sway,free);
    pt=along(pt,veilFront,-.013f*free*edge*ease(v,6,9));
    V off=sub(pt,veilNeck);
    float x=dot(off,veilRight),z0=dot(off,veilFront);
    // Elliptical cross section of the shoulder mantle, widening from
    // the collar to the sleeve cap. Preserve the open front of the veil.
    float shoulder=ease(-off.y,-.088f,.105f);
    float release=ease(-off.y,.131f,.425f);
    float rx=.150f+.192f*shoulder-.113f*release,rz=.126f+.118f*shoulder-.064f*release;
    float allowance=.005f*border*ease(v,5,6.5f);
    rx+=allowance;rz+=allowance;
    // The bias-cut edge passes behind the shoulder and curves inward.
    float fall=ease(-off.y,.044f,.28f);
    pt=along(pt,veilFront,-.069f*fall);
    z0-=.069f*fall;
    float radius=sqrtf(x*x/(rx*rx)+z0*z0/(rz*rz));
    if(radius<1.f){
     float move=(1.f/max(.49f,radius)-1.f)*ease(v,5,6.35f);
     pt=along(along(pt,veilRight,x*move),veilFront,z0*move);
    }
    cur[k]=pt;
   }
   float z=t-(.25f+.74f*tail)*(.71f*cosf(a)+.59f*cosf(2*a+gather));
   cn[k]=unit(along(add(mul(q.front,cosf(z)),mul(q.right,sinf(z))),q.vertical,1.39f*(1-ease(v,0,4))+.2f*tail));
   // Both sides of the open arch share a tangent at its apex.
   V apex=unit(along(q.vertical,q.front,.25f));
   cn[k]=unit(between(apex,cn[k],ease(v,0,2.3f)));
  }
  // Fair the fitted border before attaching the embroidery. Sample from
  // one immutable column to avoid biasing the curve toward either end.
  if(border>0){
   V raw[61];
   memcpy(raw,cur,(10*div+1)*sizeof(V));
   int span=div==6?4:div==4?3:2;
   for(int k=5*div+1;k<10*div;k++){
    float v=k/(float)div;
    int d=min(span,10*div-k);
    V sum=mul(raw[k],d+1.f);
    for(int j=1;j<=d;j++)sum=along(sum,add(raw[k-j],raw[k+j]),d+1.f-j);
    cur[k]=between(raw[k],mul(sum,1.f/((d+1)*(d+1))),border*ease(v,5,6.2f));
   }
  }
  loop(k,10*div+1){
   float v=k/(float)div;
   if(i&&k){
    if(v>5){
     V norm=unit(cross(sub(cur[k],prev[k]),sub(cur[k],cur[k-1])));
     if(dot(norm,cn[k])<0)norm=mul(norm,-1);
     cn[k]=unit(between(cn[k],norm,.75f*ease(v,5,8)));
    }
    if(fine&&(i==2||i==steps-1)&&v>=1.6f&&k%2==0){
      float alongEdge=.5f;
      V a=between(prev[k-1],prev[k],alongEdge),b=between(cur[k-1],cur[k],alongEdge);
      V c=between(a,b,.5f),n=unit(cross(sub(b,a),sub(cur[k],cur[k-1])));
      if(dot(n,cn[k])<0)n=mul(n,-1);
      V edge=unit(sub(b,a));
      brooch(along(c,n,.0019f),n,edge,cross(n,edge),min(.008f,len(sub(a,b))*.43f),k%6==0);
    }
    float l=6.f*(i-1)/steps,r=6*u,b=v*.19f;
    int col=i<=3||i>=steps-2?0x57203c:0xae8369;
    int mat=(i<=3||i>=steps-2)?236:242;
    // Occlude the lining around the head. Let light through at the open edge.
    if(mat==242){
     float cavity=ease(v,.68f,3.4f)*(1-ease(v,6.4f,10.f))*ease(min(u,1-u),.02f,.28f);
     float fold=cosf(68.f*u+.38f*v+2.f*sinf(17.f*u));
     float dye=.98f-.45f*cavity+.044f*fold;
     col=((int)(181*dye)<<16)|((int)(133*dye)<<8)|(int)(103*dye);
    }
    put(prev[k-1],pn[k-1],col,mat,l,b-.19f/div);put(cur[k-1],cn[k-1],col,mat,r,b-.19f/div);put(prev[k],pn[k],col,mat,l,b);
    put(prev[k],pn[k],col,mat,l,b);put(cur[k],cn[k],col,mat,r,b);put(cur[k-1],cn[k-1],col,mat,r,b-.19f/div);
   }
   if(k&&(i==0||i==steps))rod(cur[k-1],cur[k],.00165f,0xf5d687);
   if(k&&(i==3||i==steps-3)&&fine)rod(cur[k-1],cur[k],.0013f,0xe1aa60);
   if(k&&fine&&(i==0||i==steps)&&v>1&&v<8){
    V bead=along(cur[k],q.front,.0017f);
    tube(bead,along(bead,q.front,.002f),.0018f,.0009f,k%3?0xe5ba72:0xffdfac,6);
   }
  }
  memcpy(prev,cur,sizeof prev);memcpy(pn,cn,sizeof pn);
 }
 // Central bezel sits on the hair, suspended over the brow chain.
 V jewel=crownAt(q,0,.082f,.094f);
 V jf=unit(along(q.front,q.vertical,.28f));
 roseSetting(along(jewel,jf,.001f),jf,q.right,unit(cross(q.right,jf)),.0195f,1,fine);
 V drop=crownAt(q,0,.052f,.099f);
 rod(jewel,drop,.0009f,0xc58539);
 roseSetting(drop,q.front,q.right,q.vertical,.0067f,1,0);
 for(int side=-1;side<=1;side+=2){
  V prev=jewel;
  for(int j=1;j<=12;j++){
   float a=j*.101f;
   float h=.082f+.010f*a-.018f*sinf(3*a);
   V pt=crownAt(q,side*.106f*sinf(a),h,.102f*cosf(a)-.008f);
   rod(prev,pt,.00127f,0xce9857);
   if(fine){
    float b=a-.101f;
    V c=crownAt(q,side*.106f*sinf(b),.082f+.012f*b-.007f*sinf(3*b),.102f*cosf(b)-.008f);
    V e=crownAt(q,side*.106f*sinf(a),.082f+.012f*a-.007f*sinf(3*a),.102f*cosf(a)-.008f);
    rod(c,e,.00087f,0xe7b867);
    if(j>1&&j<10){
     V charm=along(between(prev,pt,.47f),q.front,.0014f);
     V low=along(charm,q.vertical,-(j%3==0?.0064f:.0024f));
     tube(charm,low,.0017f,.0009f,j%3?0xf4bd64:0xf1d7b2,6);
    }
   }
   if(fine&&(j==4||j==8))brooch(pt,unit(along(mul(q.front,cosf(a)),q.right,side*sinf(a))),unit(along(mul(q.right,cosf(a)),q.front,-side*sinf(a))),q.vertical,.0065f,1);
   prev=pt;
  }
 }
 for(int side=-1;side<=1;side+=2){
  V stud=crownAt(q,.091f*side,-.027f,.049f);
  V link=crownAt(q,.086f*side,-.009f,.044f);
  tube(link,stud,.0016f,.0013f,0xdead57,6);
  tube(crownAt(q,.071f*side,-.004f,.026f),link,.003f,.002f,0xc18543,6);
  pendantDrop(q,stud,side,fine);
 }
}
#include "windswept.h"
