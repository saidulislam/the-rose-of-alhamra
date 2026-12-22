// Sweep eight longitudinal strips on each face. Tangents come from the
// same quadratic spine used for hit, clearance and pair tests.
static void saifBlade(Pose p,int hi){
 const Temper *d=steels+p.kind;
 int rail=hi==2?64:hi?20:10;
 const float section[]={-1,-.84f,-.39f,-.24f,-.15f,.38f,.47f,.74f,1};
 const float depth[]={0,.52f,.97f,1,.66f,.66f,1,.89f,0};
 int straight=d->curve<.04f;
 int stamp=p.kind==8?250:p.kind==7?251:p.kind==3||p.kind==4?252:253;
 const float ridge[]={0,.52f,.98f,.78f,.68f,.68f,.78f,.98f,0};
 const float flutes[]={-1,-.76f,-.42f,-.36f,-.30f,.30f,.36f,.42f,1};
 const float *z0=straight?flutes:section,*loft=straight?ridge:depth;
 int color[]={0xeff7ff,d->metal,d->metal,0x89949f,d->groove,0x9aafc2,d->metal,straight?0xe2e6ee:0x74808d};
 if(straight){color[7]=color[0];color[6]=color[1];color[5]=color[2]=0x657581;}
 V oldRow[2][9],oldNormal[2][8];
 loop(i,rail+1){
  float t=i/(float)rail;
  float w=halfEdge(p.kind,t);
  float h=.0048f*(1-.45f*t)*(1-ease(t,.911f,1));
  V center=bladePoint(p,t);
  V axis=unit(along(p.axis,p.normal,2*d->curve*t/d->length));
  V width=unit(cross(p.side,axis));
  for(int k=0;k<2;k++){
   V face=mul(p.side,k?1:-1);
   V row[9];
   loop(j,9){
    row[j]=along(along(center,width,w*z0[j]),face,loft[j]*h);
   }
   loop(j,8){
    float slope=(loft[j+1]-loft[j])/(z0[j+1]-z0[j]);
    V normal=unit(along(face,width,-slope*h/max(.001f,w)));
    if(i==rail)normal=oldNormal[k][j];
    if(i){
     V a=oldRow[k][j],b=oldRow[k][j+1],c=row[j+1],e=row[j],m=oldNormal[k][j];
     float x=(i-1)/(float)rail,y=.5f+.5f*z0[j],z=.5f+.5f*z0[j+1];
     int tint=color[j];
     // The two tempers change the fuller itself. No floating decals or
     // new triangles in battle. At the bench split the central strip
     // into chased lozenges within the existing two boundaries.
     int ornament=!p.kind&&run.blade&&t<=.78f;
     if(ornament){
      if(j==3||j==5)tint=run.blade==1?0xbc8844:0xffd182;
      if(j==4)tint=run.blade==1?0x523325:0x064958;
     }
     if(ornament&&hi==2&&j==4&&i<36){
      int gild=run.blade==1?0xcb9d58:0xffcf75;
      V left=between(a,b,.5f),rightPoint=between(e,c,.5f);
      V low=between(a,e,.5f),high=between(b,c,.5f);
      V edge[]={a,left,b,high,c,rightPoint,e,low};
      V pole=between(left,rightPoint,.5f),n=unit(add(m,normal));
      loop(q,4){
       V back=edge[(2*q+7)%8],corner=edge[2*q],ahead=edge[2*q+1];
       int fill=i%4==0&&run.blade==2?0x38c2c3:tint;
       put(back,n,fill,255,x,.5f);put(corner,n,fill,255,t,.5f);put(ahead,n,fill,255,x,.5f);
       put(back,n,gild,255,x,.5f);put(ahead,n,gild,255,t,.5f);put(pole,n,gild,255,x,.5f);
      }
     }else{
     put(a,m,tint,stamp,x,y);put(b,m,tint,stamp,x,z);put(e,normal,tint,stamp,t,y);
     if(i<rail){put(e,normal,tint,stamp,t,y);put(b,m,tint,stamp,x,z);put(c,normal,tint,stamp,t,z);}}
    }
    oldNormal[k][j]=normal;
   }
   memcpy(oldRow[k],row,sizeof row);
  }
 }
}
static void mountSaif(Pose p,int id,int hi){int start=num;saifHilt(p,id,hi);
 for(int i=start;i<num;i++){
  V q=sub(data[i].p,p.hand);
  data[i].u=dot(q,p.axis)+.396f;
  data[i].t=dot(q,p.normal)+.5f;
 }
 saifBlade(p,hi);}
