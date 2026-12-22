// Bind each collar to the posed coat. Chest points, rear points and
// lateral corners are measured in mesh rows from the belt. The bias
// sets a diagonal from one shoulder to the other. Keep all facing and
// ornaments sewn to this surface even when the clavicle moves forward.
static void foldedYoke(RobePoint grid[][49],int sectors,int who,int sash,int gold,int fine){
 static const struct {
  float front,side,back,bias,scallop,roll;
  int border,mat,lining,stone;
 } cut[]={
  {19.1f,20.4f,19.8f, .05f,.08f,.013f,0x643034,241,0x922627,0xaa252a},
  {16.5f,21.1f,18.1f, 1.49f,.33f,.016f,0x69153a,239,0xf79863,0x972243},
  {17.8f,21.1f,18.1f,-1.52f,.02f,.015f,0x384f63,240,0x28446d,0x359ec7},
  {15.7f,20.4f,16.3f,-.41f,.14f,.021f,0x134248,237,0x82dac3,0x2caf9b},
  {20.1f,20.8f,19.2f, .12f,.07f,.011f,0x985f35,241,0xb16c25,0x8a250e},
  {15.3f,20.4f,18.1f, 1.76f,.12f,.016f,0x352342,241,0x794253,0x985292},
  {14.4f,20.9f,16.4f,-.07f,.36f,.016f,0x79212e,239,0xab182d,0xb12325}
 };
 const int silk=who==1||who==3;
 const int hard=who==0||who==2||who==4||who==6;
 const int rows=12;
 RobePoint last[12],now[12];
 for(int k=0;k<=sectors;k++){
  float u=(float)k/sectors,a=k==sectors?0:TAU*u,x=sinf(a),z=cosf(a);
  float side=fabsf(x);
  float wing=silk?side*side:side*(1.42f-.42f*side);
  float point=z>0?cut[who].front:cut[who].back;
  float rim=point+wing*(cut[who].side-point)+cut[who].bias*x;
  rim-=cut[who].scallop*cosf((who==1?6:8)*a);
  rim=min(rim,22.32f);
  float throat=23.28f-.23f*z+.14f*x;
  float weight=.5f+.5f*sinf(a*3+.57f*who);
  // Let the top wrap gather toward the fastening. A shallow bias in
  // the courses offsets neighboring creases as the shoulders turn.
  float gather=sinf(2*a+.61f*who)+.42f*sinf(a*5+.31f);
  float weft=cosf(4*a+.65f*who);
  float crest=cut[who].roll*(.57f+.62f*weight);
  for(int j=0;j<rows;j++){
   const float frac[]={0,.046f,.086f,.25f,.32f,.35f,.46f,.59f,.68f,.8f,.95f,1};
   const float bias[]={0,0,0,.02f,.04f,.05f,.12f,.19f,.27f,.23f,.08f,0};
   const float riseBy[]={0,.49f,.59f,.32f,.57f,.52f,.1f,.77f,.20f,1,.24f,0};
   const float tilt[]={-.33f,-.41f,.09f,.23f,-.2f,.29f,-.23f,.23f,-.39f,.27f,.33f,.14f};
   float t=frac[j],h=rim+(throat-rim)*t+bias[j]*sinf(3*a-.93f);
   if(who!=0)h+=.17f*gather*pulse(t,.34f,.67f,1.f);
   int m=(int)h;
   V n=unit(between(grid[m][k].n,grid[m+1][k].n,h-m));
   V p=between(grid[m][k].p,grid[m+1][k].p,h-m);
   V warp=unit(sub(grid[m+1][k].p,grid[m][k].p));
   float extra=hard?.027f:.017f;
   float depth=extra+crest*riseBy[j]+.004f*weight;
   // Rise above metal at the breast and turn back into the neck seam.
   depth+=hard?.005f*z*z:0;
   depth*=1-.89f*ease(t,.68f,1.f);
   depth-=.009f*side*side;
   if(who!=0&&j>=6)depth+=.0035f*weft*riseBy[j];
   p=along(p,n,depth);
   V norm=unit(along(n,warp,tilt[j]));
   float grain=j>5?(.86f*t+.09f*gather+.052f*z):(h-rim)*.096f;
   now[j]=(RobePoint){p,norm,u*3,grain};
   if(k&&j){
    int edge=j==1||j==5;
    int col=edge?(j==5?gold:0xe4b575):j<=4?cut[who].border:
            j<8?cut[who].lining:dye(sash,j==8?.59f:j==10?.71f:.9f);
    if(j>=6){
     float val=.65f+.08f*weight+.21f*riseBy[j]-.11f*ease(t,.93f,1.f);
     col=dye(sash,val);
    }
    int mat=edge?255:j<=4?cut[who].mat:j==7?242:246;
    robePatch(last[j-1],now[j-1],now[j],last[j],col,mat);
   }
  }
  // Turn the lower edge back into the coat, closing the dark gap
  // visible from below the shoulders.
  if(k){
   V rimN=unit(sub(now[0].p,now[2].p));
   V a=along(now[0].p,now[0].n,-.041f);
   V b=along(last[0].p,last[0].n,-.041f);
   plane(last[0].p,now[0].p,a,b,rimN,dye(cut[who].border,.5f),255);
  }
  if(k==0){
   V n=unit(add(now[3].n,now[5].n));
   V crosswise=unit(sub(grid[20][1].p,grid[20][sectors-1].p));
   float r=((float[]){.030f,.024f,.035f,.022f,.041f,.028f,.042f})[who];
   V seat=along(between(now[3].p,now[5].p,.65f),n,.008f);
   opalSeal(seat,n,crosswise,r,cut[who].stone,(who==2||who==4)?6:8);
  }
  if(k&&fine&&k%2==0&&k>2&&k<sectors-2){
   V n=now[3].n,across=unit(sub(now[3].p,last[3].p));
   V alongSeam=unit(sub(now[4].p,now[2].p));
   V p=along(now[3].p,n,.0025f);
   V w=mul(across,silk?.0037f:.0052f);
   V h=mul(alongSeam,min(.008f,.29f*len(sub(now[4].p,now[2].p))));
   plane(add(p,w),add(p,h),sub(p,w),sub(p,h),n,0xf4cf84,255);
  }
  memcpy(last,now,sizeof last);
 }
}
