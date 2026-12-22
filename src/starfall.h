// Each cell sits directly on the deformed silk. The collar is a pair of
// gold cords sewn to a scalloped velvet placket. A small garnet closes it.
static void laylaCollar(V points[][49],V normals[][49],int n,V across){
 RobePoint past[9],line[9];
 int segments=state==STUDY?48:32;
 static const float course[]={0,.11f,.18f,.31f,.48f,.73f,.82f,.94f,1};
 static const int tone[]={0,0x271029,0xefc780,0x64301f,0x773354,0x3a1f41,0xc8964f,0xf0c381,0x4b2036};
 for(int i=0;i<=segments;i++){
  float x=i*2.f/segments-1,y=x*x;
  float rim=25.7f+3.f*y;
  float scallop=.34f*(1+cosf(x*PI*8));
  float bottom=rim-2.24f-scallop-.65f*(1-y);
  for(int row=0;row<=8;row++){
   float t=course[row];
   RobePoint p=laylaPoint(points,normals,n,.149f*x,bottom+(rim-bottom)*t,.009f+.006f*sinf(PI*t));
   p.u=4*x;p.vv=t;
   line[row]=p;
   if(i&&row)robePatch(past[row-1],line[row-1],p,past[row],tone[row],row==2||row==6||row==7?241:242);
  }
  if(i==segments/2){
   RobePoint p=line[1];
   courtGem(along(p.p,p.n,.006f),p.n,across,.018f);
  }
  memcpy(past,line,sizeof past);
 }
}
