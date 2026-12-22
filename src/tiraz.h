// Layla's field mantle. Constructed on the already posed garment, the braid
// follows the material instead of a rigid ellipse. X runs round the neck.
// Y follows the measured dress rows from the sash to the collar.
static RobePoint laylaPoint(V mesh[][49],V normals[][49],int n,float x,float y,float relief0){
 float u=(x-floorf(x))*n;
 int i=min(n-1,(int)u),j=(int)y;
 float tx=u-i,ty=y-j;
 #define LAYLA_GRID(A) between(between(A[j][i],A[j][i+1],tx),between(A[j+1][i],A[j+1][i+1],tx),ty)
 V pos=LAYLA_GRID(mesh),norm=unit(LAYLA_GRID(normals));
 #undef LAYLA_GRID
 return (RobePoint){along(pos,norm,relief0),norm,7*x,.08f*y};
}
static void laylaMantle(V mesh[][49],V normals[][49],int n,V f,V r,int fine){
 int steps=state==STUDY?64:fine?32:16;
 // Gold-edged collar, fitted to the shoulder blades, with a dipped throat.
 RobePoint prev[10];
 for(int i=0;i<=steps;i++){
  float x=(float)i/steps,a=x*TAU,s=sinf(a),c=cosf(a);
  float center=powf(fabsf(c),5.f),front=max(0,c);
  float drape=1.34f*center+.62f*front+.38f*cosf(8*a);
  float rim=20.6f+.86f*fabsf(s)-drape;
  float cap=powf(fabsf(s),3);
  float rows[]={rim-.28f,rim,rim+.14f,rim+.48f,26.4f,28.1f,30.f,30.55f,31.f,31.5f};
  RobePoint row[10];
  loop(j,10){
   float y=rows[j],crossing=1-ease(j,0,8);
   float crest=.004f*cosf(12*a-.34f*y)+.003f*sinf(5*a+.68f*y);
   float reach=(.010f+.002f*cap+crest*.26f)*crossing;
   row[j]=laylaPoint(mesh,normals,n,x,y,.011f+reach);
   row[j].p=along(rise(row[j].p,-.066f*crossing*cap),r,crossing*s*.004f);
   row[j].n=unit(along(row[j].n,r,.16f*crossing*sinf(12*a-.34f*y)));
   row[j].vv=.08f*j;
   if(i&&j){
    int gold=j==1||j==3||j==7||j==9;
    int tint=gold?(j==9?0xd0a253:0xe3b675):j==2?0x301635:j==8?0x164844:0x291736;
    robePatch(prev[j-1],prev[j],row[j],row[j-1],tint,gold?255:j==4||j==6?239:242);
   }
  }
  if(i<steps&&fine&&i%(steps/16)==0){
   V n0=row[4].n,e=unit(cross(n0,up));
   V p=along(between(row[3].p,row[4].p,.24f),n0,.003f);
   if(fabsf(s)>.06f&&fabsf(s)<.97f){
    V w=mul(e,.007f),h=mul(unit(sub(row[5].p,row[3].p)),.009f);
    plane(add(p,h),add(p,w),sub(p,h),sub(p,w),n0,0xf3cc84,255);
    courtGem(along(p,n0,.0016f),n0,e,.0043f);
   }
  }
  memcpy(prev,row,sizeof row);
 }
 // Two angled sashes cross over the hip. The enamel centre is pinned
 // to a real contact on the braided edge, offset towards the sword side.
 for(int i=0;i<=steps;i++){
  float x=(float)i/steps,a=x*TAU;
  float skew=.36f*sinf(a-.41f)-.14f*cosf(2*a);
  RobePoint row[8];
  loop(j,8){
   const float ys[]={11.2f,11.36f,12.4f,13.1f,13.48f,14.f,14.82f,15.03f};
   float y=ys[j]+skew;
   float loft=.028f+.009f*(1-cosf(a))+.004f*sinf(3*a+.32f*j)+.002f*cosf(7*a)+.005f*sinf(PI*j/7.f);
   row[j]=laylaPoint(mesh,normals,n,x,y,loft);
   row[j].vv=.038f*j;
   if(i&&j){
    int braid=j==1||j==4||j==7;
    robePatch(prev[j-1],prev[j],row[j],row[j-1],braid?0xdab063:j>4?0x123e43:0x173542,braid?255:242);
   }
  }
  if(i==steps/16||i==steps-steps/16){
   V n0=row[3].n,p=along(row[3].p,n0,.006f);
   opalSeal(p,n0,unit(cross(n0,up)),.023f,0x166553,8);
  }
  if(i==0){
   V p=along(row[3].p,f,.009f);
   opalSeal(p,f,r,.038f,0x5e1946,10);
  }
  memcpy(prev,row,sizeof row);
 }
}
