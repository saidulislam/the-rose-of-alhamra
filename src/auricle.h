// A strip running from the tragus over the top of the helix to the
// lobe. Each row specifies three contours in millimetres, (front, up)
// on the helix, antihelix and inner wall, then the flare of the rim.
// The concha, tragus and lobe have different centres and axes.
static void auricles(Cranial q,int cell,float mx,float my,float size,int detail){
 static const float section[20][7]={
  { 16, -3, 11, -3,  9, -4, -4},
  { 15,  4, 10,  1,  7, -2, -3},
  { 14, 12,  9,  6,  7,  2, -2},
  { 11, 19,  6,  8,  4,  4,  0},
  {  6, 25,  3, 13,  2,  6,  1},
  { -1, 29, -1, 18, -1,  8,  2},
  { -8, 30, -6, 20, -3,  8,  3},
  {-14, 28,-10, 18, -5,  7,  3},
  {-18, 23,-11, 14, -6,  6,  3},
  {-19, 16,-10,  9, -6,  4,  2},
  {-18,  8, -9,  4, -5,  1,  2},
  {-16,  0, -9, -2, -5, -3,  1},
  {-13, -8, -8, -8, -4, -7,  1},
  { -9,-15, -5,-13, -2,-10,  0},
  { -5,-22, -1,-16,  1,-12, -1},
  {  0,-28,  3,-17,  3,-13, -2},
  {  6,-30,  7,-19,  5,-13, -3},
  { 11,-27, 10,-17,  7,-12, -4},
  { 13,-20, 11,-13,  8,-10, -5},
  { 15,-12, 12, -8,  9, -7, -5}
 };
 // Different lobe length, breadth, protrusion and tilt in the cast.
 static const float fit[9][4]={
  {1.02f,.96f,0,0},{1,1,0,0},{.93f,1,1,-.07f},{1,1,0,0},
  {1.1f,1.03f,2,-.11f},{.91f,1.04f,0,-.04f},{1,1.13f,2,.02f},
  {.94f,.97f,-1,-.1f},{1,1,0,0}
 };
 const float *shape=fit[cell];
 int n=detail?20:10;
 for(int side=-1;side<=1;side+=2){
  Vertex shell[20][9];
  loop(j,n){
   int h=j*20/n;
   const float *s=section[h];
   float lobe=padAt(h-16,3.8f);
   float tragus=padAt(min(h,20-h),2.2f);
   float notch=padAt(h-4,2);
   loop(k,9){
    // The two rolled edges narrow and merge into the pad of the lobe.
    float z,y;
    if(k<3){
     float t=((float[]){0,.67f,1})[k];
     z=3+t*(s[4]-3);y=-4+t*(s[5]+4);
    }else{
     float t=((float[]){0,0,0,0,.42f,.77f,.95f,1,.77f})[k];
     z=s[2]+t*(s[0]-s[2]);y=s[3]+t*(s[1]-s[3]);
    }
    float x=((float[]){87,88,89,92,88,90,92,88,71})[k];
    float light=((float[]){103,130,185,237,159,199,255,220,175})[k];
    if(k>1&&k<7){
     x+=(89-x)*lobe+(90-x)*tragus+(88-x)*notch;
     light+=(217-light)*lobe+(208-light)*tragus;
    }
    if(k==2)x+=4*tragus;
    // The rear edge rolls inward and intersects the temporal bone.
    float flare=k<3?(k==0?0:.35f):1;
    // Keep the floor of the concha continuous. At k=0 all angular
    // samples must meet at one position, including on the wider side.
    x+=flare*s[6]+shape[2]-.39f*z-1.3f;
    if(side>0&&k<5)x+=(cell==0||cell==4?2.7f:1.f)*(1-k*.21f);
    V pos=crownAt(q,.001f*x*side,.001f*(shape[1]*y-18),
                  .001f*(11+shape[0]*z+shape[3]*y));
    float u=(mx-side*(61-.21f*z))/size;
    float v=(my+25-.38f*y)/size;
    shell[j][k]=(Vertex){pos,zero,{light,light-13,light-17,255},u,v};
   }
  }
  loop(j,n)loop(k,9){
   Vertex *a=&shell[j][k];
   V radial=sub(shell[j][min(8,k+1)].p,shell[j][max(0,k-1)].p);
   V around=sub(shell[(j+1)%n][max(k,1)].p,shell[(j+n-1)%n][max(k,1)].p);
   V normal=unit(mul(cross(radial,around),10000*side));
   a->n=k?unit(along(normal,q.right,k<7?.33f*side:0)):mul(q.right,side);
  }
  loop(j,n)for(int k=1;k<9;k++){
   Vertex *a=shell[j],*b=shell[(j+1)%n];
   data[num++]=a[k-1];data[num++]=a[k];data[num++]=b[k];
   if(k>1){data[num++]=a[k-1];data[num++]=b[k];data[num++]=b[k-1];}
  }
 }
}
