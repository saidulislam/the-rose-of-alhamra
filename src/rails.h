// A second solve for pinched layouts. Along a candidate slide the railing
// gives an upper bound, and each other body excludes an interval. Intersect
// projections of the two swept spine segments on their separating axes.
static float slideLane(V source,V alongBody,V slide,int *others,int n,float maxSlide){
 float lo[N+1],hi[N+1];
 for(int s=-1;s<=1;s+=2){
  V tip=along(source,alongBody,.87f*s);
  float b=dot(tip,slide),disc=b*b+6.878f*6.878f-dot(tip,tip);
  if(disc<0)return -1;
  maxSlide=min(maxSlide,sqrtf(disc)-b);
 }
 if(maxSlide<0)return -1;
 float move=0;
 for(int s=-1;s<=1;s+=2){
  V tip=along(source,alongBody,.87f*s);
  float b=dot(tip,slide);
  move=max(move,-b-sqrtf(max(0.f,b*b+6.878f*6.878f-dot(tip,tip))));
 }
 loop(m,n){
  int j=others[m];V u=ground[j].line,d=sub(source,add(mob[j].p,ground[j].pending));
  // The four spine normals alone give the feet square corners.
  // Clip the interval against a circumscribed 12-sided end cap too.
  const V axes[]={cross(u,up),cross(alongBody,up),u,alongBody,
   {.5f,0,.8660254f},{-.5f,0,.8660254f},{.8660254f,0,.5f},{-.8660254f,0,.5f},{0,0,1},{1,0,0}};
  lo[m]=-10;hi[m]=10;
  loop(a,10){
   V axis=axes[a];float v=dot(slide,axis),z=dot(d,axis);
   float r=.655f+.77f*(fabsf(dot(axis,u))+fabsf(dot(axis,alongBody)));
   if(fabsf(v)<.00001f){
    if(fabsf(z)>=r){lo[m]=10;hi[m]=-10;break;}
   }else{
    float left=(-r-z)/v,right=(r-z)/v;
    lo[m]=max(lo[m],min(left,right));hi[m]=min(hi[m],max(left,right));
    if(lo[m]>=hi[m])break;
   }
  }
 }
 for(int pass=0;pass<=n;pass++){
  float prior=move;
  loop(m,n)if(move>lo[m]&&move<hi[m])move=hi[m]+.0001f;
  if(move>maxSlide)return -1;
  if(prior==move)return move;
 }
 return -1;
}
static void findLandingLane(int id,int *others,int n){
 Actor*a=mob+id;Ground*g=ground+id;
 float best=5;
 V lanes[24];loop(l,24)lanes[l]=dir(l*PI/12);
 for(int k=-6;k<=6;k++){
  float turn=k*PI/12,penalty=.022f*turn*turn;
  V line=mul(dir(a->ang+turn),-1);
  loop(l,24){
   if(penalty>best)continue;
   float t=slideLane(a->p,line,lanes[l],others,n,min(1.53f,sqrtf(best-penalty)));
   if(t<0)continue;
   float cost=t*t+penalty;
   if(cost>=best)continue;
   best=cost;g->pending=mul(lanes[l],t);g->turn=turn;g->line=line;
  }
 }
}
