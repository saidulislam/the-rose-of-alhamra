// Gilt fittings in the moving local plane of a cased stone. Each point
// sweeps from the bright rim to a recessed dark bed and a cabochon.
// Orient the design with the surrounding seam as the torso turns.
static void opalSeal(V p,V n,V across,float r,int color,int points){
 across=unit(along(across,n,-dot(across,n)));
 V vertical=unit(cross(across,n));if(vertical.y<0)vertical=mul(vertical,-1);
 V ring[6],prev[6],apex=along(p,n,.345f*r);
 int count=points*2;
 for(int i=0;i<=count;i++){
  float angle=TAU*i/count;
  V direction=add(mul(across,sinf(angle)),mul(vertical,cosf(angle)));
  float l=i&1?.695f:1;
  loop(k,6){
   float size=((float[]){l,l,.88f*l,.52f,.442f,.349f})[k];
   float height=((float[]){-.112f,.055f,.137f,.081f,.15f,.176f})[k];
   ring[k]=along(along(p,direction,r*size),n,r*height);
   if(i&&k){
    V norm=unit(along(n,direction,((float[]){0,1.3f,.61f,-.57f,.38f,-.47f})[k]));
    int metal=k==1?0x6a3e21:k==2?(i&1?0xf6d081:0xb77a3a):k==3?0x593322:k==4?0xf9cb7d:0x85512e;
    plane(prev[k-1],prev[k],ring[k],ring[k-1],norm,metal,255);
   }
  }
  if(i){
   V norm=unit(along(n,direction,.78f));
   put(prev[5],norm,color,255,0,0);put(ring[5],norm,color,255,0,0);
   put(apex,n,0x93e4da,255,0,0);
  }
  memcpy(prev,ring,sizeof ring);
 }
}
// Zayd's breast fastening. Fold the eight petals back to the coat
// and set a low, polished turquoise cabochon in the inner bezel.
// Dimensions in mm, relative to the fitted sternum under the silk.
static void breastRose(V base,V n,V crossbar){
 V side=unit(along(crossbar,n,-dot(crossbar,n)));
 V riseDir=unit(cross(side,n));
 if(riseDir.y<0)riseDir=mul(riseDir,-1);
 V ctr=along(base,n,.037f);
 V light=unit(along(along(mul(view,-.65f),right,-.55f),top,.60f));
 V halfLight=unit(add(light,unit(sub(eye,ctr))));
 RobePoint prior[9],row[9];
 int prevTone=0;
 for(int i=0;i<=32;i++){
  float angle=i*TAU/32;
  V ray=along(mul(side,sinf(angle)),riseDir,cosf(angle));
  float lobe=((float[]){1.f,.891f,.819f,.891f})[i%4];
  float radius[]={43*lobe,43*lobe,39*lobe,34*lobe,24,21,18,16,11};
  static const float depth[]={14,25,29,27,27,31,30,32,35};
  static const float tilt[]={1.7f,1.36f,.23f,-.42f,-.61f,.22f,-.52f,1.26f,.37f};
  V lastNormal=n;
  for(int j=0;j<9;j++){
   V pos=along(along(base,n,.001f*depth[j]),ray,.001f*radius[j]);
   V normal=unit(along(n,ray,tilt[j]));
   row[j]=(RobePoint){pos,normal,.27f+.003f*radius[j]*sinf(angle),.42f+.003f*radius[j]*cosf(angle)};
   if(i&&j&&j<=6){
    // Each petal has a burnished shoulder, a shaded enamel bed
    // and a fine bright lip around the recessed stone.
    int tint=((int[]){0,0x462319,0xb77230,0xe3af64,0x213039,0xbb8042,0x48271f})[j];
    if(j==4&&i%4<2)tint=0x493323;
    robePatch(prior[j-1],row[j-1],row[j],prior[j],tint,j==4?255:241);
   }
   lastNormal=normal;
  }
  // Pale light at the lower edge and a moving reflection on the
  // crown. Interpolate the highlight on the actual curved surface.
  float spec=ease(dot(lastNormal,halfLight),.943f,1.f);
  spec*=spec;
  int tone=((int)(17+191*spec)<<16)|((int)(108-31*cosf(angle)+108*spec)<<8)|
           (int)(120-22*cosf(angle)+109*spec);
  if(i){
   robePatch(prior[6],row[6],row[7],prior[7],0x092334,255);
   put(prior[7].p,prior[7].n,0x103542,255,0,0);
   put(row[7].p,row[7].n,0x103542,255,0,0);
   put(row[8].p,row[8].n,tone,255,0,0);
   put(prior[7].p,prior[7].n,0x103542,255,0,0);
   put(row[8].p,row[8].n,tone,255,0,0);
   put(prior[8].p,prior[8].n,prevTone,255,0,0);
   put(prior[8].p,prior[8].n,prevTone,255,0,0);
   put(row[8].p,row[8].n,tone,255,0,0);
   put(ctr,n,0x1e989b,255,0,0);
  }
  memcpy(prior,row,sizeof row);
  prevTone=tone;
 }
}
// Three interlocking cuirass courses dip at the sternum. A narrower
// pointed back section leaves the centre clear beneath the silk.
static void inlaidCoat(RobePoint grid[][49],int sectors,int gold,int fine){
 for(int side=0;side<2;side++){
  int center=side?sectors/2:0;
  int width=(sectors*2+5)/10;
  RobePoint old[24],now[24];
  for(int i=-width;i<=width;i++){
   float x=i/(float)width,wing=fabsf(x);
   int k=(center+i+sectors)%sectors;
   // Arch curvature and rolled bevel widths are specified in courses.
   float arch=wing*(1.77f-.77f*wing);
   float rise=side?1.18f:2.13f;
   for(int j=0;j<24;j++){
    int layer=j/8,slot=j%8;
    float start=((float[]){13.05f,15.84f,18.56f})[layer];
    float span=((float[]){2.79f,2.72f,2.92f})[layer];
    // Sample the raised middle of the course as it passes over
    // the ribs. A single edge from the lower lip to the upper
    // seam cuts across the convex coat when the torso twists.
    float t=((float[]){0,.048f,.094f,.153f,.24f,.47f,.73f,1})[slot];
    float y=start+span*t+arch*rise*(1-.20f*(layer+t));
    int a=(int)y;
    V n=unit(between(grid[a][k].n,grid[a+1][k].n,y-a));
    V p=between(grid[a][k].p,grid[a+1][k].p,y-a);
    V upAxis=unit(sub(grid[a+1][k].p,grid[a][k].p));
    float depth=((float[]){.007f,.013f,.0185f,.018f,.0155f,.014f,.012f,.007f})[slot];
    p=along(p,n,depth+.004f*(1-wing));
    V norm=unit(along(n,upAxis,((float[]){-.27f,-.71f,-.44f,.22f,.27f,.16f,.08f,.03f})[slot]));
    now[j]=(RobePoint){p,norm,.77f*x,.22f*t+.14f*layer};
    if(i>-width&&j&&slot){
     int flank=(i==-width+1||i==width);
     int col=slot==1?0x1b1820:slot==2?0x996033:slot==3?0xa57745:
      slot==4?0x4d3027:flank?0x344361:layer==2?0x636989:layer==1?0x213d55:0x152843;
     int mat=slot<=4?255:flank?241:layer==2?241:layer==1?240:241;
     if(!side&&slot<=4){
      // A dark return under a narrower roll of textured bronze.
      col=((int[]){0,0x331d1c,0x75411e,0xc9914c,0x694024})[slot];
      mat=241;
     }
     if(layer==2&&slot>=5)col=side?0x312225:0x263b5c;
     robePatch(old[j-1],now[j-1],now[j],old[j],col,mat);
    }
   }
   if(fine&&abs(i)==width-1){
    for(int j=4;j<=20;j+=8){
     V n=now[j].n,p=along(now[j].p,n,.001f);
     tube(p,along(p,n,.004f),.0047f,.0033f,gold,6);
    }
   }
   if(i>-width&&fine){
    for(int j=4;j<=20;j+=8){
     V start=old[j].p,end=now[j].p;
     V axis=unit(sub(end,start));
     int count=1+(int)(len(sub(end,start))/.015f);
     loop(h,count){
      V norm=unit(between(old[j].n,now[j].n,(h+.5f)/count));
      V down=unit(cross(axis,norm));
      if(down.y>0)down=mul(down,-1);
      V p=along(along(between(start,end,(h+.5f)/count),norm,.0025f),down,-.003f);
      V a=mul(axis,.0023f),b=mul(down,.0024f);
      plane(add(p,a),add(p,b),sub(p,a),sub(p,b),norm,0xe7b567,255);
     }
    }
   }
   if(!side&&!i){
    V n=grid[19][k].n;
    V across=unit(sub(grid[19][1].p,grid[19][sectors-1].p));
    V ctr=between(grid[18][k].p,grid[19][k].p,.69f);
    if(state==FREE||state==STUDY)breastRose(ctr,n,across);
    else opalSeal(along(ctr,n,.022f),n,across,.053f,0x115f74,8);
   }
   memcpy(old,now,sizeof now);
  }
 }
}

// The named rivals wear a mantle gathered over the fitted collar.
// Suspend the open hem from the yoke, with lateral tension between
// adjacent warp threads. The skirt is a contact surface, not an anchor.
static void ridingMantle(RobePoint g[][49],int n,int id,V fw,V rt,int fine,float travel){
 // Zayd wears the two moving ends in silkTail instead.
 if(id!=1||state==LESSON||(ch!=1&&ch!=3&&ch!=5&&ch!=6))return;
 static const struct MantleCut {
  float root,width,bias,hem,left,centre,right;int base,lining;
 } cut[]={
  {.034f,.260f,.043f,.092f,.073f,.407f,.284f,0xbb3957,0x59173b},
  {0,.325f,-.018f,-.032f,.322f,.465f,.225f,0x238a83,0x113f48},
  {-.008f,.154f,.107f,.163f,.018f,.408f,.283f,0x713853,0x361831},
  {0,.366f,0,0,.370f,.486f,.370f,0xb71b2b,0x44162a}
 };
 int k=ch==1?0:ch==3?1:ch==5?2:3;
 const struct MantleCut *c=cut+k;
 int sides=fine?24:cheap?12:14,rows=fine?18:12;
 V back=mul(fw,-1);
 V shoulder=g[18][n/2].p,belt=g[6][n/2].p;
 // The cloth never pulls in against the hollow of the spine. Work from
 // the rear support of the coat, including the pelvis rotation, so the
 // skirts can lift and turn without kinking the silk above the belt.
 V support[23];
 for(int j=0;j<=22;j++){
  V p=g[j][n/2].p;
  float reach=0;
  for(int i=n/2-n/6;i<=n/2+n/6;i++){
   float d=dot(sub(g[j][i].p,p),back);
   reach=max(reach,d);
  }
  support[j]=along(p,back,reach);
 }
 // A guide per warp. Reuse the open-band solver, with softer tension
 // for the two silk cloaks and a heavier response for the velvet.
 static DrapeBand motion[4];
 V seam[DRAPE_SPANS+1],pattern[DRAPE_SPANS+1];
 float phase=frame*.045f+ch;
 loop(i,DRAPE_SPANS+1){
  float x=2.f*i/DRAPE_SPANS-1.f;
  float drop=c->centre+x*x*((x<0?c->left:c->right)-c->centre);
  seam[i]=along(shoulder,rt,c->bias+x*c->width*.67f);
  pattern[i]=along(along(rise(belt,-drop),back,.154f),rt,c->hem+x*c->width);
 }
 V air=along(mul(back,.00046f+.0014f*travel),rt,.00084f*sinf(phase));
 drapeBand(motion+k,seam,pattern,air,k<2?.041f:.062f,k<2?.18f:.128f,0);
 RobePoint cloth[25][19];
 static const float height[]={-.508f,-.445f,-.361f,-.237f,-.128f,-.051f,.004f,.035f,
   .046f,.077f,.088f,.104f,.132f,.153f,.189f,.233f,.301f,.362f,.417f,.476f,.519f,.550f,.578f};
 for(int i=0;i<=sides;i++){
  // Reserve the outside course for narrow braid at every distance.
  float x=i==0?-1.f:i==sides?1.f:.948f*(2.f*(i-1)/(sides-2)-1.f);
  float edge=x*x,drop=c->centre+edge*((x<0?c->left:c->right)-c->centre);
  V lag=drapeSample(motion+k,.5f+.5f*x);
  float drift=dot(lag,rt),draft=dot(lag,back);
  float pitch=(k==2?6.2f:k==3?11.5f:8.4f)*x;
  float weight=k<2?1.f:.73f;
  for(int j=0;j<=rows;j++){
   float t=j==rows?1.f:.974f*j/(rows-1);
   // The border curves around both corners. Warp lengths diverge
   // below the shoulder seam, preserving a continuous upper yoke.
   float free=ease(t,.29f,1.f),open=ease(t,.02f,.27f);
   float h=.578f-(.578f+c->centre)*t+(c->centre-drop)*t*t;
   int a=0;
   while(a<21&&height[a+1]<h)a++;
   V contact=between(support[a],support[a+1],clamp((h-height[a])/(height[a+1]-height[a]),0.f,1.f));
   float spine=clamp((.417f-h)/.413f,0.f,1.f);
   V line=between(shoulder,belt,spine);
   line.y+=min(0.f,h-.004f);
   line=along(line,back,.09f*ease(.41f-h,.09f,.62f)+.064f*ease(-h,0,.42f));
   V mid=between(contact,line,ease(.578f-h,.05f,.25f));
   float swing=sinf(phase-5.2f*t+.92f*x);
   float bow=free*(.026f*weight*swing+.77f*drift);
   float breadth=.085f*(1-open)+open*c->width*(.71f+.33f*free-.065f*edge*free);
   float offset=c->root+(c->bias-c->root)*open+(c->hem-c->bias)*free;
   float gather=reliefArm(t-.19f,.27f);
   float ridge=pitch+.79f*sinf(4.8f*t-1.2f*x)+free*(.53f*swing+4.f*drift);
   float flute=sinf(ridge);
   float fold=(.010f+.013f*open)*flute+.008f*sinf(4*x-6*t);
   float trail=free*(.047f*travel+.69f*draft+.022f*sinf(5*x+phase-4*t));
   // Turn the selvages toward the shoulders. Increase clearance while
   // the cloth is crossing the hip plates, with a rounded contact stop.
   float curl=edge*(.038f*gather+.022f*free);
   float easeOut=.021f+.039f*open+.012f*gather+fold+trail-curl;
   float safe=.016f+.019f*open+(k==3?.051f:.018f)*free;
   float slack=dot(sub(mid,contact),back)+easeOut-safe;
   float lift=.5f*(sqrtf(slack*slack+.00032f)-slack);
   V p=along(along(mid,rt,breadth*x+offset+bow),back,easeOut+lift);
   float riseEdge=free*(.021f*flute+.016f*swing+.46f*lag.y+.028f*travel);
   p.y=max(.035f,p.y+riseEdge-.027f*edge*gather);
   cloth[i][j]=(RobePoint){p,back,1.3f*x,2.78f*t};
  }
 }
 // Derive both tangents from the final cloth, including the moving
 // corners. A crease changes sheen as it opens on a turn.
 for(int i=0;i<=sides;i++)for(int j=0;j<=rows;j++){
  RobePoint *p=&cloth[i][j];
  V warp=sub(cloth[i][min(j+1,rows)].p,cloth[i][max(j-1,0)].p);
  V weft=sub(cloth[min(i+1,sides)][j].p,cloth[max(i-1,0)][j].p);
  V normal=unit(cross(warp,weft));
  if(dot(normal,back)<0)normal=mul(normal,-1);
  normal=unit(between(normal,back,.19f));
  if(dot(normal,sub(eye,p->p))<0)normal=mul(normal,-1);
  p->n=normal;
  if(!i||!j)continue;
  int braid=i==1||i==sides||j==rows;
  int guard=i==2||i==sides-1||j==rows-1;
  int damask=guard&&(k==0||k==3);
  int tone=braid?0xc79553:guard?c->lining:c->base;
  if(!braid&&damask)tone=k==0?0x9e485a:0xab3c30;
  float soft=.81f+.19f*ease(j,0,rows*.4f);
  RobePoint a=cloth[i-1][j-1],b=cloth[i][j-1],d=cloth[i-1][j];
  robePatch(a,b,*p,d,dye(tone,soft),braid?246:damask?239:guard?242:246);
  if(fine&&j==rows-2&&i>2&&i<sides-1){
   V start=along(d.p,d.n,.002f),end=along(p->p,normal,.002f);
   V trim=mul(unit(cross(normal,sub(end,start))),.0024f);
   plane(sub(start,trim),add(start,trim),add(end,trim),sub(end,trim),normal,0xd8a45a,255);
  }
  if(fine&&i==sides/2&&j==rows/3){
   opalSeal(along(p->p,back,.022f),back,rt,k==3?.056f:.037f,k==3?0x961a21:0x103844,8);
  }
 }
}

// Articulated hip defences. Each plate is sewn independently at the
// waistband. Its four lower corners are sampled on the cloth *after*
// both thigh and calf clearance, so the plates part with the legs.
static void hipLames(RobePoint g[][49],int n,int id,int fine){
 if(id>1||id&&(ch==1||ch==3||ch==5||state==LESSON))return;
 int panels=!id?3:ch==4?5:ch==0?4:ch==2?2:3;
 int subdiv=fine?6:3;
 int field=!id?0x284269:ch==0?0x41313a:ch==2?0x37566c:ch==4?0x755333:0x972d36;
 int piping=!id?0xd8ab6c:ch==4?0xbc854b:0xbc874e;
 for(int side=-1;side<=1;side+=2){
  for(int m=0;m<panels;m++){
   RobePoint prev[6],now[6];
   for(int i=0;i<=subdiv;i++){
    float x=i/(float)subdiv;
    float a=(m+x*.95f)/panels;
    float angle=(.117f+.278f*a)*side;
    float h=n*(1+angle);
    int k=(int)h%n;
    float w=h-floorf(h);
    float tip=fabsf(2*x-1);
    float length=(!id?.59f:id&&ch==4?.90f:ch==0?.83f:.73f)*(.86f+.14f*sinf(PI*a));
    float bottom=6.2f-5.6f*length+.52f*tip*tip;
    for(int j=0;j<6;j++){
     float depth=((float[]){0,.28f,.60f,.83f,.94f,1.f})[j];
     float y=6.78f+(bottom-6.78f)*depth;
     int r=(int)y;
     RobePoint l=g[r][k],q=g[r][k+1],u=g[r+1][k],v0=g[r+1][k+1];
     V normal=unit(between(between(l.n,q.n,w),between(u.n,v0.n,w),y-r));
     V p=between(between(l.p,q.p,w),between(u.p,v0.p,w),y-r);
     float outset=.007f+depth*(.012f+.011f*(1-tip*tip));
     p=along(p,normal,outset);
     V tilt=unit(along(normal,unit(sub(q.p,l.p)),.42f*side*(x-.5f)));
     now[j]=(RobePoint){p,tilt,.31f*x,.43f*depth};
     if(i&&j){
      int color=j==5?piping:j==4?0x312023:i==1?dye(field,.64f):field;
      robePatch(prev[j-1],now[j-1],now[j],prev[j],color,j>=4?255:id&&ch==4?240:id&&ch==6?239:241);
     }
    }
    if(fine&&i==subdiv/2){
     V n=now[2].n;
     tube(now[2].p,along(now[2].p,n,.004f),.006f,.004f,piping,6);
    }
    memcpy(prev,now,sizeof now);
   }
  }
 }
}
// The wrap is caught between the pin and the upper chest plate.
// Two unequal folds open under their own weight, then converge
// beneath the shield shoulder. Both ends follow the posed coat.
static void tirazWrap(RobePoint g[][49],int n,int fine){
 int close=state==FREE||state==STUDY;
 int steps=fine?16:9,rails=close?12:8;
 static const float warp[]={0,.043f,.09f,.16f,.26f,.35f,.48f,.64f,.76f,.90f,.965f,1};
 static const float pleat[]={0,.003f,.002f,.006f,.010f,.004f,0,.006f,.008f,.002f,.003f,0};
 static const int sparse[]={0,1,3,4,6,8,10,11};
 static const int velvet[]={0,0xc18a44,0x591528,0x7f1423,0xa0222d,0x961521,
                            0x69112a,0x87162a,0xac222d,0x911724,0x631426,0xb77c3d};
 RobePoint prev[12],now[12];
 for(int i=0;i<=steps;i++){
  float t=i/(float)steps;
  float slack=sinf(PI*t);
  float open=ease(t,.135f,.40f)*(1-ease(t,.67f,.97f));
  float tuck=ease(t,.84f,1.f);
  float width=.48f+1.29f*slack+.63f*t;
  for(int j=0;j<rails;j++){
   int h=close?j:sparse[j];
   float u=warp[h];
   float arc=.007f+t*(.146f+.020f*u);
   float a=n*(1-arc);
   int k=(int)a;
   float w=a-k;
   float hang=slack*(.42f-.23f*u);
   float row=18.69f+1.42f*t+.89f*t*t-hang+width*(u-.5f);
   int r=(int)row;
   RobePoint l=g[r][k],q=g[r][k+1],u0=g[r+1][k],v0=g[r+1][k+1];
   V norm=unit(between(between(l.n,q.n,w),between(u0.n,v0.n,w),row-r));
   V p=between(between(l.p,q.p,w),between(u0.p,v0.p,w),row-r);
   float stand=.022f+.005f*ease(t,.10f,.29f)+open*pleat[h]-.03f*tuck;
   p=along(p,norm,stand);
   now[j]=(RobePoint){p,norm,1.49f*t+.08f*u,.44f*u+.062f*slack};
  }
  // Project the changing cross-section tangent out of the surface
  // normal. Folds therefore catch a different light as he turns.
  for(int j=0;j<rails;j++){
   V axis=unit(sub(now[min(j+1,rails-1)].p,now[max(0,j-1)].p));
   V normal=now[j].n;
   now[j].n=unit(along(normal,axis,-.92f*dot(normal,axis)));
   if(i&&j){
    int h=close?j:sparse[j];
    int edge=h==1||h==11;
    robePatch(prev[j-1],now[j-1],now[j],prev[j],velvet[h],edge?241:close?246:242);
   }
  }
  memcpy(prev,now,rails*sizeof(*now));
 }
}
