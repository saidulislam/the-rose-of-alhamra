// Model the layers under the coat in bind space. Each side of the
// ribcage moves with its own clavicle. Use a narrow centre seam and
// a broad plane over the shoulder blade instead of a circular chest.
static inline float relief(float distance,float span){
 float a=distance/span;float q=max(0.f,1.f-a*a);return q*q;
}
static V torsoVolume(V p,float y,float x,float z,float turn,V clavicle,V fw,int stout){
 float side=fabsf(x),front=max(z,0.f),back=max(-z,0.f);
 float reach=clamp(12*dot(clavicle,fw),-.65f,1.f);
 float roll=clamp(18*clavicle.y,-.8f,1.f);
 float ribs=relief(y-.645f,.303f),yoke=relief(y-.84f,.146f);
 float dorsal=relief(y-.743f,.236f)*back;
 float flank=relief(y-.492f,.215f);
 float ribArc=relief(side-.5f,.48f);
 float blade=relief(side-.56f-.12f*reach,.415f);
 float channel=relief(side,.243f);
 float sideLift=turn*x;
 p.x+=x*((.013f+.005f*stout)*ribs-.012f*flank+.009f*yoke-.008f*relief(y-.30f,.154f));
 p.z+=front*(.014f*ribs+.009f*ribArc*yoke-.006f*channel*ribs-.009f*flank);
 p.z-=dorsal*(.013f+blade*(.012f-.006f*reach)-.012f*channel);
 p.y+=yoke*side*(.017f*roll+.012f*reach)-.011f*flank*sideLift;
 p.z+=flank*(.009f*sideLift+.007f*front*side*reach);
 return p;
}
// Overlapping leather courses. A raised lower edge casts a dark return.
// The ribs of the cuirass are fixed to the cloth grid so the shoulder
// can lead the belt during a cut without stretching a planar accessory.
static void cuirass(RobePoint grid[][49],int sectors,int id,int ch,int gold,int fine){
 int iron=id&&ch!=5;
 int leather=id?0x412a28:0x382321,patina=id?0x4d3e35:0x352625;
 int rows=fine?4:3;
 int span=sectors/5;
 for(int pass=0;pass<2;pass++){
  int center=pass?sectors/2:0;
  for(int l=0;l<rows;l++){
   int j=14+l*(fine?2:3);
   RobePoint last[7];
   for(int i=-span;i<=span;i++){
    int k=(center+i+sectors)%sectors;
    float u=i/(float)span,wing=fabsf(u);
    float arc=wing*(.59f-.06f*l)+.081f*u*(pass?-1:1);
    int end=j+(fine?2:3);
    RobePoint row[7];
    V n=grid[j][k].n;
    float start=clamp(.32f+arc,0.f,1.f);
    // Keep the plate tangent to the actual rib and scapular curves.
    // The line between the two rims tunnels beneath the middle of a
    // convex course, particularly when an arm is raised to parry.
    float low=j+start;
    float high=min(22.68f,end+clamp(.46f+arc,0.f,1.f));
    float emboss=relief(wing,.22f)*.004f;
    int count=fine?7:6;
    for(int t=0;t<count;t++){
     float w=t<3?((float[]){0,.08f,.15f})[t]:.15f+.85f*(t-2)/(count-3);
     float y=low+(high-low)*w;
     int r=(int)y;
     V tap=unit(between(grid[r][k].n,grid[r+1][k].n,y-r));
     V pt=between(grid[r][k].p,grid[r+1][k].p,y-r);
     V axis=unit(sub(grid[r+1][k].p,grid[r][k].p));
     float rise=t==0?.006f:t<3?.018f:.017f-.008f*w;
     V p=along(pt,tap,rise+emboss);
     V norm=unit(along(tap,axis,t==0?-1.f:t==1?-.51f:t==2?.25f:.03f));
     row[t]=(RobePoint){p,norm,.62f*(u+1),.28f*w+.17f*l};
     if(i>-span&&t){
      // A single course of exposed scales under the yoke.
      int mat=t<3?255:iron&&l==rows-2?240:241;
      int color=t==1?0x211415:t==2?dye(gold,.84f):iron?0x53463e:l&1?leather:patina;
      robePatch(last[t-1],row[t-1],row[t],last[t],color,mat);
     }
    }
    if(fine&&i&&abs(i)==span-1){
     V pin=along(row[3].p,row[3].n,.001f);
     tube(pin,along(pin,n,.004),.0056f,.0042f,gold,6);
    }
    memcpy(last,row,count*sizeof(*row));
   }
  }
 }
}
