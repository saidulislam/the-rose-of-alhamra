#include "silkLimb.h"
// Staggered, planted feet beneath the robe. Footwear and covered shins are
// modelled together so that the turned-up vamp carries on under the hem.
static void courtStep(V pos,V f,V r){
 static const short last[][4]={
  {1,46,122,55},{9,47,123,54},{13,48,124,55},{17,45,121,54},
  {29,44,117,49},{45,43,106,40},{54,41,92,32},{62,40,73,20},
  {74,36,61,6},{93,33,50,0},{114,33,43,-3},{126,36,43,-4},
  {131,36,44,-5},{137,37,44,-5},{214,43,49,-4},{309,55,57,-8},
  {418,50,54,-4},{487,52,58,2},{634,64,72,1},{810,79,87,0},{897,81,86,0}};
 for(int h=0;h<2;h++){
  float side=h?1:-1;
  V d=unit(along(f,r,side*.183f)),right=unit(along(r,f,-side*.183f));
  V origin=along(along(pos,r,side*.091f),f,h?.157f:-.068f);
  V ring[2][17];
  loop(j,21){
   float y=last[j][0]*.001f;
   V pivot=between(origin,along(pos,r,side*.088f),ease(y,.124f,.881f));
   loop(k,17){
    float a=TAU*(k%16)/16,s=sinf(a),c=cosf(a),toe=max(0.f,c);
    float width=last[j][1]*.001f*(1-.55f*toe*toe*toe*(1-ease(y,.04f,.115f)));
    float curl=.024f*toe*toe*toe*(1-ease(y,.027f,.066f));
    V p=rise(along(along(pivot,d,(last[j][2]*c+last[j][3])*.001f),right,width*s),y+curl);
    const short *edit=silkLeg[j][h?k%16:(16-k)%16];
    p=along(along(rise(p,.0001f*edit[1]),right,.0001f*side*edit[0]),d,.0001f*edit[2]);
    ring[j&1][k]=p;
    if(k&&j){
     V *b=ring[j&1],*a=ring[1-(j&1)];
     V n=unit(cross(sub(p,a[k]),sub(p,b[k-1])));
     int trim=j==2||j==12;
     plane(a[k-1],b[k-1],p,a[k],n,trim?0xd4a25e:j<2?0x291823:j>=14?0x25213c:0x5d2341,255);
    }
   }
  }
 }
}
