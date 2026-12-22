#include <cmath>
#include <vector>
#include <algorithm>
#include <cstdint>
using namespace std;
using UC=unsigned char;
constexpr float pi=3.14159265f;
float sq(float a){return a*a;}
float sat(float u){return max(0.f,min(1.f,u));}
float rnd(int x,int y){unsigned m=(unsigned)x*82737u+(unsigned)y*372449u;m=(m^(m>>11))*179425579u;return float(m>>8)/16777216.f;}
struct V{
 float x,y,z;
 V operator+(V b)const{return {x+b.x,y+b.y,z+b.z};}
 V operator-(V b)const{return {x-b.x,y-b.y,z-b.z};}
 V operator*(float a)const{return {x*a,y*a,z*a};}
 float dot(V b)const{return x*b.x+y*b.y+z*b.z;}
 V unit()const{return *this*(1.f/sqrtf(max(1.e-12f,dot(*this))));}
 V cross(V b)const{return {y*b.z-z*b.y,z*b.x-x*b.z,x*b.y-y*b.x};}
};
struct P{float x,y,z,u,v,l,s;};
extern "C" void silk(UC* dst,int W,int H,float time,float scale,float drop,float drift){
 constexpr int nu=840,nv=58;
 vector<float> depth(W*H,0.f);
 vector<P> grid((nu+1)*(nv+1));
 const float sz=H*scale;
 auto spine=[&](float u){
  float x=u*.78f+drift;
  return V{x+.15f*sinf(3.95f*u-1.15f*time), .16f*sinf(3.8f*u-1.15f*time)+.095f*cosf(6.52f*u-.92f*time)+.11f*x+drop,
  .26f*sinf(3.56f*u-.76f*time)+.13f*cosf(2.35f*u-.13f*time)};
 };
 auto world=[&](float u,float v){
  V p=spine(u),t=(spine(u+.002f)-spine(u-.002f)).unit(), across=V{0,0,1}.cross(t).unit(),up=t.cross(across);
  float theta=1.4f*sinf(3.4f*u-1.18f*time)+.44f*cosf(6*u-.74f*time)+.33f;
  V width=across*cosf(theta)+up*sinf(theta);
  V normal=t.cross(width);
  float rip=.006f*sinf(10*v+3*sinf(9*u-1.32f*time))+.003f*cosf(19*v+7*u-time)+.018f*v*v*sinf(7*u-1.41f*time);
  return p+width*(.111f*v)+normal*rip;
 };
 for(int i=0;i<=nu;i++)for(int j=0;j<=nv;j++){
  float u=(i-nu*.5f)*5.9f/nu,v=(j-nv*.5f)*2.f/nv;
  V w=world(u,v),t=(world(u+.001f,v)-world(u-.001f,v)).unit(),b=(world(u,v+.001f)-world(u,v-.001f)).unit(),n=t.cross(b).unit();
  if(n.z<0)n=n*(-1);
  V L=V{-.46f,-.64f,.61f}.unit(),E=V{0,0,1};
  float l=.13f+.72f*sat(n.dot(L))+.23f*sat(n.dot({.72f,.65f,-.21f}));
  float s=powf(sat(n.dot((L+E).unit())),13.f)*.76f+.33f*powf(sat(1-n.z),4)+.21f*powf(sat(1-sq(t.dot((E+L).unit()))),18.f);
  float z=3.2f/(3.2f-w.z);
  grid[i*(nv+1)+j]={W*.5f+sz*w.x*z,H*.5f+sz*w.y*z,z,u,v,l,s};
 }
 auto tri=[&](P a,P b,P c){
  float d=(b.x-a.x)*(c.y-a.y)-(c.x-a.x)*(b.y-a.y);
  if(fabsf(d)<1.e-6f)return;
  float r=1/d;
  int x0=max(0,(int)min({a.x,b.x,c.x})),x1=min(W-1,(int)max({a.x,b.x,c.x}));
  int y0=max(0,(int)min({a.y,b.y,c.y})),y1=min(H-1,(int)max({a.y,b.y,c.y}));
  for(int y=y0;y<=y1;y++)for(int x=x0;x<=x1;x++){
   float k=((x-a.x)*(c.y-a.y)-(y-a.y)*(c.x-a.x))*r,h=((y-a.y)*(b.x-a.x)-(x-a.x)*(b.y-a.y))*r,g=1-k-h;
   if(k<-.0001f||g<-.0001f||h<-.0001f)continue;
   int pos=y*W+x;
#define F(f) (a.f*g+b.f*k+c.f*h)
   float z=F(z);if(z<depth[pos])continue;depth[pos]=z;
   float u=F(u),v=F(v),l=F(l),s=F(s),edge=abs(v);
   float a1=abs(remainderf(u*29,1.f));
   float inlay=max(sat(1-abs(edge-.964f)*66),sat(1-abs(edge-.792f)*113));
   float damask=abs(a1-.43f+fabsf(edge-.88f)*6.4f);
   if(damask<.056f||fabsf(edge-.88f)*8+a1<.092f)inlay=1;
   if(abs(a1-.43f+abs(v)*.85f)<.025f)l+=.041f;
   float thread=.9f+.055f*sinf(260*v+u*20)+.12f*rnd(x,y);
   V body=V{15,99,204}*(l*l*.98f)+V{65,157,202}*s+V{1,6,19};
   V gold=V{215,135,48}*(l+.09f)+V{185,184,126}*s;
   V C=(body*(1-inlay)+gold*inlay)*thread;
   UC* p=dst+4*pos;
   p[0]=min(255.f,C.z);p[1]=min(255.f,C.y);p[2]=min(255.f,C.x);p[3]=255;
  }
 };
 for(int i=0;i<nu;i++)for(int j=0;j<nv;j++){
  P *q=&grid[i*(nv+1)+j],*t=q+nv+1;
  tri(q[0],q[1],t[0]);tri(q[1],t[1],t[0]);
 }
}
