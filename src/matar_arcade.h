// Open the view between the dark stone piers. Bronze collars, carved imposts,
// warm pierced pendants and a deep parapet catch the reflected pool light.
static V riverLamp(int bay){return rise(mul(dir((bay+.5f)*TAU/12.f),8.66f),3.13f);}
static void riverBay(V a,V b,int i){
 V in=mul(unit(add(a,b)),-1),u=unit(sub(b,a));
 int night=0x39323b,bronze=0x9a6c3e;
 tube(a,rise(a,.47),.39,.302,night,10);
 tube(rise(a,.44),rise(a,2.27),.201,.163,0x4a4f55,12);
 tube(rise(a,2.18),rise(a,2.51),.176,.342,0x675448,12);
 tube(rise(a,2.50),rise(a,6.43),.336,.332,night,10);
 loop(j,6){
  float ht=((float[]){.32,.45,.56,2.16,2.27,2.48})[j];
  float r=((float[]){.35,.33,.217,.204,.244,.352})[j];
  tube(rise(a,ht),rise(a,ht+.042),r,r,bronze,12);
 }
 // Cache the immutable masonry separately. The camera-dependent rods
 // and pillars still use the normal view culling path.
 static Vertex masonry[12][1248];static int saved[12];
 if(saved[i]){
  memcpy(data+num,masonry[i],saved[i]*sizeof(Vertex));num+=saved[i];
 }else{
 int start=num;
 // Solid spandrels continue into the roof instead of clipped column tops.
 V mid=between(a,b,.5f),prev=zero,t0=zero,e0=zero,d0=zero;
 loop(j,33){
  float t=PI*(j*1.18f/32.f-.09f);
  V spoke=add(mul(u,cosf(t)),mul(up,sinf(t)));
  V p=along(rise(mid,2.94),spoke,2.166);
  V e=along(p,spoke,.085),wall=along(p,spoke,.29),d=along(p,in,-.43);
  if(j){
   plane(prev,p,d,d0,mul(spoke,-1),0x4c362c,255);
   plane(prev,p,e,e0,in,0xc99550,255);
   plane(e0,e,wall,t0,in,j%2?0x563936:0x867257,255);
   if(j>3&&j<=29){
    V x=t0,y=wall;x.y=y.y=6.4;
    plane(t0,wall,y,x,in,night,255);
   }
  }
  if(j>0){
   // Carved amber bead along the limestone face.
   V trim=along(between(p,wall,.22f),in,.019f);
   V before=along(between(prev,t0,.22f),in,.019f);
   plane(before,trim,along(trim,spoke,.028f),along(before,spoke,.028f),zero,0xbb8442,255);
   V cen=along(between(between(e0,e,.5f),between(wall,t0,.5f),.5f),in,.018f);
   V across=mul(unit(sub(p,prev)),.063f),h=mul(spoke,.059f);
   plane(sub(cen,h),add(cen,across),add(cen,h),sub(cen,across),zero,0x92643c,255);
  }
  prev=p;t0=wall;e0=e;d0=d;
 }
 plane(rise(a,5.65),rise(b,5.65),rise(b,6.5),rise(a,6.5),in,night,255);
 plane(a,b,rise(b,.46),rise(a,.46),in,0x242b38,255);
 int n=num-start;
 if(n<=1248){memcpy(masonry[i],data+start,n*sizeof(Vertex));saved[i]=n;}
 }
 rod(rise(a,.49),rise(b,.49),.031,bronze);
 V s=along(a,in,.017f),t=along(b,in,.017f);
 plane(rise(s,.38f),rise(t,.38f),rise(t,.40f),rise(s,.40f),zero,0x91684a,255);
 loop(k,15){
  V p=rise(between(s,t,(k+.5f)/15.f),.231f);
  V vtx=mul(u,.142f),h=mul(up,.109f);
  plane(sub(p,h),add(p,vtx),add(p,h),sub(p,vtx),zero,0x3e635f,255);
 }
 V h=riverLamp(i);
 rod(rise(h,.39),rise(h,2.09),.014,night);
 tube(rise(h,-.241),rise(h,.241),.147,.147,0xffcf70,8);
 loop(k,2){
  float m=k?1:-1;
  tube(rise(h,.24*m),rise(h,.38*m),.186,.042,bronze,8);
  tube(rise(h,.382*m),rise(h,.451*m),.052,.012,0xbc8341,8);
  tube(rise(h,.189*m),rise(h,.204*m),.153,.153,night,8);
 }
 loop(k,8){V vtx=along(h,dir(k*PI/4),.149);rod(rise(vtx,-.245),rise(vtx,.245),.011,night);}
}
static void riverRadial(V p,float radius,int col,int alpha){
 V q=along(p,right,radius);
 loop(k,18){
  float z=TAU*(k+1)/18;
  V next=along(along(p,right,cosf(z)*radius),top,sinf(z)*radius);
  put(p,zero,col,alpha,0,0);put(q,zero,col,0,0,0);put(next,zero,col,0,0,0);q=next;
 }
}
static void riverLights(void){
 loop(j,12){
  V p=riverLamp(j);
  if(dot(sub(p,eye),view)<2)continue;
  p=along(p,view,-.205f);
  riverRadial(p,1.14,0xff8c38,54);
  riverRadial(p,.51,0xffb146,109);
  riverRadial(p,.23,0xffe5a4,183);
 }
}
