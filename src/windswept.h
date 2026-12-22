// Zayd wears a rolled silk fillet. Hair flows from the left of the
// part, arches across the skull and releases in front of the ears.
static V courtCurl(Cranial q,float a,float h,float puff,float swing){
 float w=sqrtf(max(.00001f,1-h*h));
 float s=sinf(a),c=cosf(a);
 return crownAt(q,.106f*s*w+puff*s-.030f*h*h+.012f*h*c,
                .044f+.082f*h+puff*h+.003f*s*w-.005f*h*(1.f-c*w),
                -.008f+.117f*c*w+puff*c-.013f*h*h+swing);
}
static void breezeLocks(Cranial q,int quality){
 int portrait=quality==2||(state==TRUCE&&age>=240)||(state==FREE&&age<404&&len(sub(eye,q.p))<1.90f);
 int n=quality==2?68:quality?38:21,rows=portrait?14:quality?9:6;
 Vertex prev[15],row[15];
 for(int i=0;i<=n;i++){
  float a=i*TAU/n;
  for(int j=0;j<=rows;j++){
   float u=(float)j/rows,h=sinf(1.59f*u-.02f),turn=a+.83f*h;
   V at=courtCurl(q,turn,h,.002f*(1-h)*cosf(13*a),0);
   V norm=unit(along(add(mul(q.right,sinf(turn)),mul(q.front,cosf(turn))),q.vertical,h/max(.02f,1.f-h)));
   row[j]=(Vertex){at,norm,{149,139,131,235},(.192f+.016f*sinf(11*a)),(.012f+.065f*u)};
   if(i&&j){
    data[num++]=prev[j-1];data[num++]=row[j-1];data[num++]=row[j];
    data[num++]=row[j];data[num++]=prev[j];data[num++]=prev[j-1];
   }
  }
  memcpy(prev,row,(rows+1)*sizeof(Vertex));
 }
 // Raised locks overlap at their roots. The last six form the loose fringe.
 int layers=quality==2?74:portrait?55:quality?33:19,cols=quality==2?4:portrait?3:2;
 for(int i=0;i<layers+6;i++){
  int fine=i>=layers;float seed=sin(4.37f*i),base=i*TAU/layers;
  float span=.92f+.061f*seed,turn=.61f+.17f*cosf(2.2f*i);
  float phase=i*3.92f;
  for(int j=0;j<=rows;j++){
   float t=(float)j/rows,y=1-t,loose=ease(t,.51f,1.f);
   float a=base+1.29f*turn*y+.073f*sinf(t*7+phase);
   float h=sinf(1.57f-span*1.48f*t);
   float puff=.001f+.010f*sinf(t*PI)+.005f*seed*loose;
   float width=(quality==2?.0125f:quality?.023f:.030f)*(.13f+.99f*sinf(t*PI));
   if(quality&&!fine){
    // Carry each lock over the crown into the fillet. Fan the tips
    // backwards instead of stacking every root over the centre.
    a=base+.91f*y+.29f*sinf(2*base+.32f)*y+.048f*sinf(t*6.4f+phase);
    float crest=.0042f*sinf(base*7.f+3.8f*t)*sinf(t*PI);
    h=clamp(h+.052f*seed*t,.005f,.999f);
    puff=.002f+.005f*sinf(PI*t)+.0018f*seed+crest;
    width*=quality==2?.82f:portrait?.57f:.76f;
   }
   if(fine){
    const float root[]={-.52f,-.31f,.06f,.27f,-.74f,.72f};
    const float tip[]={-.97f,-.85f,-.44f,.89f,-1.21f,1.05f};
    const float drop[]={.95f,.61f,.29f,.83f,1.23f,1.06f};
    int k=i-layers;
    a=root[k]+(tip[k]-root[k])*t+.155f*sinf(t*6.18f+.72f*k)+.047f*loose*sinf(frame*.051f+k);
    h=.76f*(1-t);puff=.015f+.005f*cosf(t*7.8f+k);
    width=(.0054f+.0024f*seed)*(1-.994f*ease(t,.24f,1));
    h-=drop[k]*loose;
    if(quality){
     float release=ease(t,.36f,1.f);
     h+=drop[k]*loose*(k==3?.14f:k==2?.06f:.234f);
     a+=.026f*sinf(t*5.78f+1.9f*k)+.058f*release;
     // Hold the roots in a swept wave before releasing the temple wisps.
     width*=1.12f;
     a+=.11f*(1-release)*sinf(t*4.1f);
     h+=.195f*release;
    }
   }
   V norm=unit(along(add(mul(q.right,sinf(a)),mul(q.front,cosf(a))),q.vertical,max(h,0)*1.62f));
   V dir=unit(add(mul(q.right,cosf(a)),mul(q.front,-sinf(a))));
   V p=courtCurl(q,a,max(.0f,h),puff,.003f*loose*sinf(9*t+phase));
   if(h<0)p=along(p,q.vertical,h*.096f);
   if(quality&&fine){
    int lane=i-layers;
    if(lane==2)p=along(p,q.vertical,.020f*loose);
    if(lane==1||lane==3)p=along(p,q.vertical,.008f*loose);
    // Set the lowest fine ends back against the hem. A sparse wisp can
    // otherwise break into isolated pixels during the shot transition.
    p=along(p,norm,-.0062f*ease(t,.77f,.97f));
   }
   if(quality&&!fine){
    p=along(p,q.vertical,-.0046f*h*h*max(0,sinf(a)));
    p=along(p,q.right,.004f*h*h);
   }
   if(!fine&&h<.53f)p=along(p,norm,-.014f*(1-ease(h,.1f,.53f)));
   if(quality&&fine&&h<.19f)p=along(p,norm,.0048f*ease(.19f-h,.01f,.19f));
   for(int k=0;k<=cols;k++){
    float x=2.f*k/cols-1;
    V at=along(along(p,dir,x*width),norm,width*.32f*(1-x*x));
    int c=clamp(183+38*seed-44*x*x+17*cosf(t*11+phase),95,240);
    row[k]=(Vertex){at,unit(along(norm,dir,x*.48f)),{c,c*.95f,c*.91f,235},(.216f+.046f*seed+.012f*x),.014f+t*.068f};
    if(j&&k){
     data[num++]=prev[k-1];data[num++]=row[k-1];data[num++]=row[k];
     data[num++]=row[k];data[num++]=prev[k];data[num++]=prev[k-1];
    }
   }
   memcpy(prev,row,(cols+1)*sizeof(Vertex));
  }
 }
}
static void zaydWrap(Cranial q,int quality){
 int n=quality==2?108:quality?72:25;
 V last[10];V ln[10];
 for(int i=0;i<=n;i++){
  float a=i*TAU/n,s=sinf(a),c=cosf(a);
  V ray=add(mul(q.right,s),mul(q.front,c));
  float pleat=.0036f*sinf(2*a+.27f)+.0028f*sinf(3*a+.54f);
  const float curve[]={-.002f,.002f,.004f,.000f,.005f,.006f,.000f,.005f,.004f,-.001f};
  V row[10],ns[10];
  loop(k,10){
   float u=k/9.f;
   float ridge=curve[k]+.0014f*sinf(7.4f*u+6*a)+.0012f*cosf(4*a-6*u);
   float y=.0125f+.023f*c+.0085f*s+.043f*u+.005f*sinf(3*a+u*2);
   // Two different bias cuts cross above the temple.
   y+=pleat*(2*u-1)+.0046f*sinf(2*a+.84f)*sinf(PI*u);
   // Tuck the lining against the brow and compress it at the temples.
   float front=ease(c,.30f,.88f);
   float r=.1129f+ridge-.0002f*front-.002f*max(0,c)*(u*u);
   if(!k)r-=.018f+.008f*front;
   row[k]=crownAt(q,r*s,y,-.008f+(r+.010f)*c);
   ns[k]=unit(along(ray,q.vertical,(curve[max(0,k-1)]-curve[min(k+1,9)])*149+.12f));
   if(i&&k){
    int col=k==2||k==3?0x782130:k==4?0xb3373b:k==5?0xa73038:k==6?0x691c29:k==8?0x283854:k>6?0x1a2235:0x321920;

    V p[]={last[k-1],last[k],row[k],row[k-1]},norm[]={ln[k-1],ln[k],ns[k],ns[k-1]};
    int index[]={0,1,2,0,2,3};
    loop(j,6){int h=index[j];put(p[h],norm[h],col,246,(i-(h<2))*5.f/n,u+(h==0||h==3?-.13f:0));}
   }
   if(i&&quality&&(k==1||k==7)){
    V p=along(last[k],ln[k],.0007f),b=along(row[k],ns[k],.0007f);
    V low=along(along(p,q.vertical,-.001f),ln[k],.0001f);
    V high=along(along(b,q.vertical,-.001f),ns[k],.0001f);
    plane(low,high,b,p,ns[k],k==1?0xc6884d:0xe8c17d,255);
    if(k==7){
     // A rhythm of interlaced gold lozenges sewn into the indigo fold.
     V a=along(last[k+1],ln[k+1],.00075f),d=along(row[k+1],ns[k+1],.00075f);
     V mid=between(p,b,.5f),tip=between(a,d,.5f),l=between(p,a,.50f),r=between(b,d,.5f);
     V waist=between(l,r,.5f);
     plane(mid,l,tip,waist,ns[k],0x97663d,255);
     plane(mid,r,tip,waist,ns[k],0xdbc398,255);
    }
   }

   if(i==n*3/4&&k==5){
    V jewel=along(row[k],ray,.001f);
    V side=unit(cross(ray,q.vertical));
    roseSetting(jewel,ray,side,q.vertical,.0125f,0,quality==2);
    if(quality)for(int l=-1;l<=1;l+=2){
     V c=along(along(jewel,side,l*.018f),ray,-.0018f);
     roseSetting(c,ray,side,q.vertical,.0048f,0,0);
    }
   }
  }
  memcpy(last,row,sizeof row);memcpy(ln,ns,sizeof ns);
 }
}
