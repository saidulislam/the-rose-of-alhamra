// Preserve the pose-dependent stretch and fabric folds on the source body.
// A common pattern parameter is used for all levels of detail and both seam ends.
#include "courses.h"
static inline V dressBody(V p,int cast,float h,float u,float x,float z,float width,float depth){
 if(h<=.16f || h>=.974f)return p;
 float row=h*40, col=u*48;
 int i=(int)row,k=(int)col;
 float t=row-i,a=col-k;
 k=k%48;
 const short (*grid)[48][2]=garment[cast];
 int l=(k+1)%48;
 float value[2];
 loop(n,2){
  float v0=grid[i][k][n]*(1-a)+grid[i][l][n]*a;
  float v1=grid[i+1][k][n]*(1-a)+grid[i+1][l][n]*a;
  value[n]=.0005f*(v0+(v1-v0)*t);
 }
 float load=ease(h,.16f,.345f)*(1-ease(h,.81f,.974f));
 // Measure the outer layers on the same ray as the Blender surface.
 // Push the seam through the difference and keep the trim on top of it.
 float delta=value[0]-width*x*x-depth*z*z;
 float offset=clamp(delta,-.042f,.042f)*load*.78f;
 p.x+=x*offset;
 p.z+=z*offset;
 p.y-=value[1]*load;
 return p;
}
