// The high-resolution surface of Hosmer's mantle is re-bound to a stole
// gathered at the left shoulder. The upper and lower edges have different
// slide limits so that lifting Layla's hand doesn't pull the sash off her hip.
#include "hosmer.h"
static void shoulderStole(V mesh[][49],V normals[][49],int seg,V f,V r,V glide[2]){
 int scale=state==STUDY?1:2;
 RobePoint prev[49],row[49];
 
 for(int j=0;j<=42;j+=scale){
  float t=j/42.f,arc=4.f*t*(1.f-t);
  for(int i=0;i<=48;i+=scale){
   float u=i/48.f;
   float y=14.8f+5.54f*t+1.7f*ease(t,.89f,1.f)-.53f*arc*sinf(PI*u)+.58f*t*u;
   float az=(-.107f+.251f*t-.069f*arc)+(.097f-.042f*t)*u;
   float gather=zenobiaStole[j][i]*.0001f;
   float drift=dot(glide[1],f)*arc;
   az+=.073f*drift*(u-.5f);
   float loft=.012f+.017f*arc+.044f*ease(t,.75f,1.f);
   loft+=gather*(1.08f+arc*.88f)+.005f*arc*cosf(TAU*(u*2.7f-.75f*t));
   // Turn the end back under the purple yoke. Without the tuck the
   // last six courses float several centimetres above the shoulder.
   float tuck=ease(t,.68f,.94f);
   loft+=(.0035f-loft)*tuck;
   row[i]=laylaPoint(mesh,normals,seg,az,y,loft);
   row[i].u=u*1.3f;row[i].vv=t*3.6f;
  }
  if(j){
   for(int i=0;i<=48;i+=scale){
    V du=sub(row[min(48,i+scale)].p,row[max(0,i-scale)].p),dv=sub(row[i].p,prev[i].p);
    V n=unit(cross(du,dv)); if(dot(n,row[i].n)<0)n=mul(n,-1);
    row[i].n=unit(between(row[i].n,n,.84f));
   }
   for(int i=scale;i<=48;i+=scale){
    int border=min(i,48-i+scale);
    int gold=border<=2||border>4&&border<=6;
    int dye=gold?0xdfb96e:border<=4?0x51233a:0x1b6059;
    robePatch(prev[i-scale],prev[i],row[i],row[i-scale],dye,gold?255:border<10?239:242);
   }
  }
  if(j==24&&scale==1){
   V n=row[24].n;
   opalSeal(along(row[24].p,n,.004f),n,unit(sub(row[32].p,row[16].p)),.027f,0x731940,8);
  }
  memcpy(prev,row,sizeof prev);
 }
}
