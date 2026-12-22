static void finishFloorPoses(void){
 loop(i,count+1){
  Figure *g=figure+i;if(!g->active)continue;
  makeFold(i,g->pos,g->fw);
  Pose *h=&g->hand;
  if(ground[i].low&&state==PLAY&&mob[i].atk){
   int target=i?0:ground[i].low;
   float t=i?(22-mob[i].atk)/10.f:(27-hero.atk)/13.f;
   float load=pulse(t,0,.41f,.95f),drive=pulse(t,.28f,1,1.98f);
   V reach=unit(sub(mob[target].p,g->pos));
   // The pelvis starts forward before the edge. Settle weight into the
   // lead knee, then pull the weapon free before straightening.
   float sink=pulse(t,.18f,.97f,2.05f),hips=pulse(t,.03f,.83f,1.94f);
   g->hip=along(rise(g->hip,-.092f*sink),reach,.095f*hips-.027f*load);
   g->neck=along(rise(g->neck,.026f*load-.096f*sink),reach,.097f*hips-.064f*load);
   float forward=clamp(len(sub(mob[target].p,g->pos))-1.01f,.34f,.72f);
   V hand=along(rise(g->pos,1.13f+.47f*load-.45f*drive),reach,.37f+(forward-.37f)*drive);
   g->neck=along(rise(g->neck,-.132f*drive),reach,.105f*drive);
   h->gripNeck=g->neck;
   h->hand=between(h->hand,hand,min(1.f,load+drive));
   V to=unit(sub(rise(mob[target].p,.238f),hand));
   V lifted=unit(along(up,reach,.24f));
   turnSteel(h,between(between(h->axis,lifted,load),to,drive));
   if(drive>.5f){
    // Account for the blade's changing curvature at the contact point.
    float depth=clamp((len(sub(rise(mob[target].p,.24f),hand))-.143f)/steels[h->kind].length,0.f,1.f);
    V correction=mul(h->normal,steels[h->kind].curve*depth*depth);
    V line=unit(sub(sub(rise(mob[target].p,.24f),hand),correction));
    turnSteel(h,between(h->axis,line,ease(drive,.5f,1.f)));
    float gap=.058f-bladePoint(*h,1).y;
    if(gap>0)h->hand.y+=gap;
   }
  }
  float w=folds[i].weight;if(w<=0)continue;
  float settle=ease(w,.04f,.95f);
  float brace=pulse(w,.06f,.59f,1.f);
  g->hip=between(g->hip,rise(g->pos,.90f),w);
  g->neck=between(g->neck,along(rise(g->pos,1.488f),g->fw,.007f),w);
  int getting=state==PLAY&&ground[i].rising;
  float side=(i&1)?-1.f:1.f;
  // In a crowded lane, lead with a shoulder, then let the hips follow.
  float bank=state==PLAY&&!getting?ground[i].bank:0;
  g->neck=along(g->neck,g->rt,.186f*bank*pulse(ground[i].time,0,11,26));
  g->hip=along(g->hip,g->rt,-.079f*bank*pulse(ground[i].time,3,15,28));
  if(state==PLAY&&ground[i].dead&&i>1){
   float rest=side*ease(w,.38f,1.f);
   g->neck=along(g->neck,g->rt,.054f*rest);

  }
  float tuck=getting?.265f:.164f;
  g->neck=along(rise(g->neck,-.063f*brace),g->fw,tuck*brace+.023f*settle);
  g->neck=along(g->neck,g->rt,side*(getting?.095f:.055f)*brace);
  g->hip=along(g->hip,g->rt,-side*.032f*brace);
  g->chestDir=unit(between(g->chestDir,g->fw,w));
  if(state==PLAY&&i>1&&ground[i].dead)g->chestDir=unit(along(g->chestDir,g->rt,side*.22f*ease(w,.38f,1.f)));
  g->chestDir=unit(along(g->chestDir,g->rt,side*brace*(getting?.32f:.18f)));
  g->crossDir=unit(cross(g->chestDir,up));g->twist*=1-w;
  float handSide=state==PLAY&&ground[i].weaponX?ground[i].weaponX:1;
  float angle=state==PLAY?ground[i].weaponY:.31f;
  V rest=along(along(rise(g->pos,.9f),g->rt,.437f*handSide),g->fw,-.117f);
  V downAxis=rise(mul(g->rt,handSide*sinf(angle)),-cosf(angle));
  Pose flat={.axis=downAxis,.side=g->fw,.normal=cross(g->fw,downAxis)};
  h->hand=between(h->hand,rest,settle);
  V newAxis=bindArc(h->axis,flat.axis,g->fw,settle);
  h->side=rollEdge(*h,flat,newAxis,settle);
  h->axis=newAxis;h->normal=cross(h->side,h->axis);
  h->gripNeck=g->neck;h->gripRight=g->crossDir;
  g->trail=0;trailLength[i]=0;
 }
}
// The ordinary sword solver has to see the new horizontal silhouette, too.
// Use the same pelvis pivot as the rendered mesh for the former standing hull.
static void restHulls(void){
 if(state!=PLAY)return;
 loop(i,count+1)if(figure[i].active&&lie(i)>=.68f){
  Figure*g=figure+i;
  makeFold(i,g->pos,g->fw);
  FallFrame f=folds[i];
  loop(k,STATIC_HULL){
   Volume *h=&hull[i][k];
   float alongSpine=(float[]){.75f,.45f,.235f,-.061f,.46f,.46f,-.32f,-.32f,-.67f,-.41f,-.41f,-.22f,-.22f,-.14f,-.14f,-.17f,-.17f,.81f}[k];
   float side=k==4||k==5?.20f:k>=6&&k<=16?.15f:0;
   V spot=along(rise(g->pos,alongSpine+.9f),g->rt,k%2?side:-side);
   h->center=add(rise(g->pos,f.height),rolled(sub(spot,rise(g->pos,.9f)),f));
  }
 }
}
