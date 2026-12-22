// A lateral stumble loads the near boot ahead of the hip. The trailing
// boot peels off the stone as the leading knee yields. Invert the current
// fall transform so the planted sole actually stays in court coordinates.
static void missStep(LegDraw *l,FallFrame f){
 Ground *g=ground+l->id;
 if(state!=PLAY||g->time<2||g->time>21)return;
 float t=g->time,mix=crowdFall(g)*ease(t,1,5)*(1-ease(t,13,21));
 if(mix<=0)return;
 float yaw0=mob[l->id].ang+g->returnYaw*ease(t,1,27);
 V forward=dir(yaw0),side=cross(forward,up);
 int lead=l->sign*dot(side,g->travel)>0;
 float step=lead?ease(t,2,9):ease(t,8,16);
 float station=lead?.52f*step:.82f*step;
 V p=along(rise(f.origin,.103f),g->travel,station-fallTravel(g,t));
 p=along(p,side,l->sign*.166f);
 p=rise(p,step*(1-step)*(lead?.276f:.44f));
 V ankle=unrollPoint(p,f);
 V bend=unrollDir(unit(along(forward,side,l->sign*.29f)),f);
 V target=elbow(l->root,ankle,bend,.409f);
 l->foot=between(l->foot,ankle,mix);l->knee=between(l->knee,target,mix);
 V toe=unit(along(forward,side,l->sign*.19f));
 l->toe=unit(between(l->toe,unrollDir(toe,f),mix));
 l->rt=unit(between(l->rt,unrollDir(cross(toe,up),f),mix));
}
static void braceLeg(LegDraw *l,FallFrame f){
 int i=l->id;
 if((l->sign>0)!=(i%2==0))return;
 float load=heelHold(i);if(load<=0)return;
 V ankle=unrollPoint(supportPoint(i,0),f);
 float a=mob[i].ang+ground[i].returnYaw*(.276f-ease(ground[i].rising,7,29));
 V toe=unrollDir(dir(a+.19f*l->sign),f);
 if(ground[i].rising<9){
  float yaw0=mob[i].ang-ground[i].returnYaw*ease(ground[i].rising,7,29);
  V floor=along(along(rise(f.origin,.103f),dir(yaw0),.761f),dir(yaw0+PI*.5f),l->sign*.218f);
  V path=rise(between(floor,supportPoint(i,0),load),.033f*sinf(load*PI));
  l->foot=unrollPoint(path,f);
 }else l->foot=between(l->foot,ankle,load);
 V bend=unrollDir(unit(rise(dir(a),.94f)),f);
 V knee=elbow(l->root,l->foot,bend,.414f);
 l->knee=between(l->knee,knee,load);
 l->toe=unit(between(l->toe,toe,load));l->rt=unit(between(l->rt,unrollDir(dir(a+PI*.5f+.19f*l->sign),f),load));
}
