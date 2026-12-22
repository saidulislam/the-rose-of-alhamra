// Score the hilt, pommel and curved edge once, using the actor's final
// landing frame. Keep the sword beside the releasing hand when possible.
static void laySteel(int id){
 Ground *g=ground+id;
 V center=add(mob[id].p,g->pending),rt=cross(up,g->line);
 Temper s=steels[weaponFor(id)];
 float best=1e7f;
 for(int side=1;side>=-1;side-=2)for(int j=-5;j<=6;j++){
  float angle=j*PI/12,dx=side*sinf(angle),dy=-cosf(angle);
  V axis=along(mul(rt,dx),g->line,dy),normal=cross(up,axis);
  V hand=along(center,rt,.437f*side);
  float cost=.21f*(side<0)+.06f*fabsf(angle-.26f);
  for(int k=-2;k<=8;k++){
   float f=max(0.f,k*.125f);
   V p=along(along(hand,axis,k<0?k*.125f:.143f+s.length*f),normal,s.curve*f*f);
   float wall=max(0.f,len(p)-6.88f);cost+=30*wall*wall;
   loop(m,count+1){
    if(!ground[m].time)continue;
    V u=ground[m].line,r=sub(p,add(mob[m].p,ground[m].pending));
    float q=clamp(dot(r,u),-.81f,.79f);
    float gap=len(along(r,u,-q));
    float need=(m==id?.31f:.34f)-.064f*ease(fabsf(q),.32f,.73f);
    float loss=max(0.f,need-gap);cost+=18*loss*loss;
   }
   if(cost>=best)break;
  }
  if(cost<best){g->weaponX=side;g->weaponY=angle;best=cost;}
 }
}
