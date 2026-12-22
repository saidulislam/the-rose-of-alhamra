// Slip a second fabric over the posed coat. Coordinates are turns about
// the body and fractional course number. Sample the same two triangles
// as robePatch so a fold cannot cut through the inlay at a bent knee.
static RobePoint brocadeAt(RobePoint grid[][49],int n,float turn,float row,float height){
 float u=(turn-floorf(turn))*n;
 int a=min(n-1,(int)u),b=(int)row;
 float x=u-a,y=row-b;
 RobePoint l=grid[b][a],h=grid[b+1][a+1],m=x>y?grid[b][a+1]:grid[b+1][a];
 #define PANEL_POINT(key) add(add(mul(l.key,1-max(x,y)),mul(h.key,min(x,y))),mul(m.key,fabsf(x-y)))
 V p=PANEL_POINT(p),normal=unit(PANEL_POINT(n));
 #undef PANEL_POINT
 return (RobePoint){along(p,normal,height),normal,turn*4,row*.2f};
}

// Paired vertical facings on riding coats. A lozenge of contrasting
// silk opens out over each leg. The miniature arch is sewn into the
// facing, including the line of gilt braid around its pointed arch.
static void coatLeaves(RobePoint g[][49],int n,int m,int fine){
 static const struct {
  float axis,opening,width,top,hem,lean,point; int piping,ground,inside,weave;
 } cut[]={
  {.093,.087,.043,6.6,1.55, .017,.53,0xd4a054,0x162f53,0x19706f,237},
  {.105,.108,.074,6.5, .72, .016,.28,0xae7941,0x301922,0x954029,241},
  {.075,.121,.058,6.3, .32,-.029,.63,0xf3bf74,0x5a1338,0xdc7857,239},
  {.111,.125,.057,6.2, .84,-.029,.42,0xa2bdca,0x182e46,0x517895,240},
  {.082,.095,.053,6.5,1.28,-.009,.34,0xdeb778,0x103844,0x51baab,237},
  {.074,.086,.053,6.7,1.02,-.014,.19,0xd4a259,0x4c2414,0x935729,240},
  {.091,.116,.060,6.8, .75,-.011,.66,0xb19777,0x22192e,0x675385,237},
  {.092,.083,.054,6.5, .65, .001,.49,0xf5c977,0x460f23,0xab2a22,239}
 };
 for(int side=-1;side<=1;side+=2){
  if((m==6&&side<0)||(m==2&&side>0))continue;
  int rows=state==FINALE?13:fine?17:9,cols=state==FINALE?10:fine?14:8;
  RobePoint last[18],cur[18];
  for(int i=0;i<=cols;i++){
   float x=2.f*i/cols-1,edge=fabsf(x),wing=1-edge;
   float low=cut[m].hem+cut[m].point*edge;
   // The tip is drawn toward the knee. The arches end at different
   // heights on silk panels, making a loose alternating scallop.
   float reach=cut[m].top-low;
   float arch=.14f+.56f*sqrtf(max(.006f,1-edge))+.14f*wing;
   for(int j=0;j<=rows;j++){
    float t=(float)j/rows;
    float y=low+t*reach;
    float flare=.81f+.19f*cosf(PI*t);
    float angle=cut[m].opening+t*(cut[m].axis-cut[m].opening)+x*cut[m].width*flare;
    angle+=cut[m].lean*sinf(PI*t);
    angle=max(angle,1.f/n+.002f);
    float thickness=.009f+.003f*wing+.009f*(1-t);
    cur[j]=brocadeAt(g,n,side*angle,y,thickness);
    cur[j].u=.5f*x;
    cur[j].vv=1-t;
    if(i&&j){
     float h=2.f*(i-.5f)/cols-1;
     int border=i==1||i==cols||j==1;
     int frame=fabsf(h)>.64f||t<.18f;
     int front=t<arch;
     int color=border?cut[m].piping:frame?cut[m].ground:front?cut[m].inside:cut[m].ground;
     int mat=border?255:frame?242:front?cut[m].weave:241;
     robePatch(last[j-1],cur[j-1],cur[j],last[j],color,mat);
    }
   }
   if(i&&fine){
    float t=.19f+.65f*sqrtf(max(0.f,1-fabsf(x)));
    float prior=.19f+.65f*sqrtf(max(0.f,1-fabsf(x-2.f/cols)));
    int l=(int)(prior*rows),r=(int)(t*rows);
    V a=between(last[l].p,last[l+1].p,prior*rows-l);
    V b=between(cur[r].p,cur[r+1].p,t*rows-r);
    V n=cur[r].n;
    V axis=mul(unit(cross(n,sub(b,a))),.0033f);
    a=along(a,n,.0025f);b=along(b,n,.0025f);
    plane(add(a,axis),add(b,axis),sub(b,axis),sub(a,axis),n,cut[m].piping,255);
   }
   if(fine&&i==cols/2){
    int j=rows*2/5;
    V normal=cur[j].n;
    V across=unit(cross(normal,sub(cur[j+1].p,cur[j-1].p)));
    V seat=along(cur[j].p,normal,.006f);
    if(m==0||m==4||m==7)opalSeal(seat,normal,across,m==7?.037f:.029f,m==7?0xa32528:0x188d96,8);
    else inlay(seat,normal,across,.026f,cut[m].piping);
   }
   memcpy(last,cur,(rows+1)*sizeof(*cur));
  }
 }
}

// Radial hammered breast plate. The eight ribs flow from the brass boss
// into a dished steel field and a rolled bronze rim. Only Bashir wears
// the full roundel. Harith has a smaller, flattened copper reinforcement.
static void mirrorPlate(RobePoint g[][49],int n,int m,int fine){
 int wide=m==5,steps=fine?48:24;
 V at=g[17][0].p,axis=unit(sub(g[17][1].p,g[17][n-1].p));
 V high=unit(sub(g[19][0].p,g[13][0].p)),front=unit(cross(high,axis));
 if(dot(front,g[16][0].n)<0)front=mul(front,-1);
 axis=unit(cross(front,high));
 float radius=wide?.158f:.109f;
 V core=along(at,front,wide?.018f:.022f);
 RobePoint last[10],row[10];
 for(int i=0;i<=steps;i++){
  float a=i*TAU/steps,x=sinf(a),z=cosf(a);
  V ray=add(mul(axis,x),mul(high,z));
  loop(j,10){
   float r=((float[]){0,.26,.34,.41,.48,.76,.83,.89,.96,1})[j];
   float lift=((float[]){.36,.28,.175,.19,.107,.054,.025,.091,.079,-.18})[j];
   lift+=.038f*(j==4||j==5)*cosf(8*a);
   V p=along(along(core,ray,r*radius),front,lift*radius);
   V norm=unit(along(front,ray,j==9?1.8f:j==7?-.54f:.41f));
   row[j]=(RobePoint){p,norm,r*x*.5f,r*z*.5f};
   if(i&&j){
    int col=j==2||j==4||j==8?0xd49851:j==6||j==9?0x4c2a1f:
       j==7?0x98612c:j==5?wide?0x576175:0x953d24:0x704722;
    robePatch(last[j-1],row[j-1],row[j],last[j],col,j==5?241:255);
   }
  }
  if(fine&&i%4==0&&i<steps){
   V stud=row[5].p;
   tube(stud,along(stud,front,.005f),.005f,.004f,0xffd391,6);
  }
  memcpy(last,row,sizeof row);
 }
 opalSeal(along(core,front,.36f*radius),front,axis,.33f*radius,wide?0xa23217:0x486b65,8);
}
