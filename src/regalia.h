// A faceted setting built in the frame of the cloth under it. Inner stone,
// raised lip and chased border share a contour. The lobes form a small rose.
static void roseSetting(V p,V normal,V x,V y,float size,int purple,int fine){
 int n=fine?48:16;
 V last[7],loopPt[7];
 const float wid[]={0,.31f,.42f,.49f,.58f,.92f,1};
 const float h[]={.39f,.33f,.18f,.235f,.115f,.148f,.042f};
 for(int i=0;i<=n;i++){
  float a=TAU*i/n,c=cosf(a),s=sinf(a),flute=cosf(8*a);
  V d=add(mul(x,c),mul(y,s*1.16f));
  loop(j,7){
   float w=wid[j]*(j<5?1.f:.90f+.10f*flute);
   loopPt[j]=along(along(p,d,w*size),normal,h[j]*size);
   if(i&&j){
    int opal[6]={0x147d76,0x119a93,0x69d4bf,0x0e6456,0x073936,0x0d554c};
    int garnet[6]={0x72325c,0xb36592,0xe1aacf,0x852e63,0x461a3f,0x692651};
    int metal[]={0,0,0,0xf3c46d,0x83451d,0xcb8f41,0xf4cd7c};
    int col=j<3?(purple?garnet:opal)[(i*6-1)/n]:metal[j];
    V norm=unit(along(normal,d,j==1?.18f:j==2?.89f:j==3?-.66f:j==4?.94f:j==5?-.12f:.71f));
    if(j==5&&flute<-.24f)col=0x895225;
    put(last[j-1],norm,col,255,0,0);put(last[j],norm,col,255,0,0);put(loopPt[j],norm,col,255,0,0);
    if(j>1){put(last[j-1],norm,col,255,0,0);put(loopPt[j],norm,col,255,0,0);put(loopPt[j-1],norm,col,255,0,0);}
   }
  }
  memcpy(last,loopPt,sizeof last);
 }
 if(fine){
  V flash=along(along(along(p,x,.116f*size),y,.21f*size),normal,.367f*size);
  tube(flash,along(flash,normal,.00041f),size*.069f,size*.045f,0xfffae8,7);
  loop(j,8){
   float a=j*PI*.25f;
   V d=add(mul(x,cosf(a)),mul(y,1.16f*sinf(a)));
   V dotAt=along(along(p,d,.771f*size),normal,size*.153f);
   tube(dotAt,along(dotAt,normal,.051f*size),size*.076f,size*.032f,0xffdb8d,6);
  }
 }
}
