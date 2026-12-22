static void beacon(V p,int color){
 float t=.5+.5*sinf(frame*.065);
 ring(rise(p,.048),.7,.033,0,TAU,color,213,32);
 ring(rise(p,.048),.72+.19*t,.015,0,TAU,color,170-90*t,32);
 V h=rise(p,1.58f+t*.1f);
 V u=mul(right,.091);
 plane(rise(h,.145),add(h,u),rise(h,-.145),sub(h,u),zero,color,240);
}
static void waypoints(void){
 if(state==RAIN){
  if(!run.route){beacon(dock(0),JADE);beacon(dock(1),GOLD);}
  else if(riverRide==100)beacon(v(0,0,-3.9),JADE);
 }
 if(state==GATE&&!pathTicks&&cutting<11)beacon(lever(),JADE);
 if(state==SLUICE&&(!sluiceOpen||sluiceOpen==90)&&cutting<11)beacon(sluiceOpen?v(0,0,-6.46):lever(),JADE);
}
static void districtMarks(void){
 if(state!=EXPLORE)return;
 if(pathChoice){
  beacon(north(),JADE);
  if(pathTicks<49)ring(rise(north(),.055),.9+pathTicks*.021,.043,0,TAU,GOLD,220-4*pathTicks,48);
 }else{
  if(pathAction!=2)beacon(station(1),JADE);
  if(ch!=6&&pathAction!=1)beacon(station(2),GOLD);
 }
 if(ch==1&&(pathAction==1||blast)){
  V u=rise(station(1),.07);
  disc(u,1.55,VIO,57);ring(u,1.55,.048,0,TAU,VIO,245,48);
  ring(u,1.49,.093,0,TAU*pathTime/72.f,WHITE,230,40);
  loop(i,14){float a=i*TAU/14+.023f*frame;
   V l=along(u,dir(a),1.54),r=along(u,dir(a+.1),1.54);
   float h=blast?blast*.245f:pathTime*.012;
   plane(l,r,rise(r,h),rise(l,h),zero,VIO,137);}
 }
 if(ch==3&&pathAction==2)ring(rise(hero.p,.1),.3+3*(95-pathTime)/95.f,.054,0,TAU,pathTime>45?JADE:VIO,230,48);
 if(mirrorFlash)loop(i,5)ring(rise(hero.p,.2+i*.34),.9,.055,0,TAU,JADE,mirrorFlash*9,32);
 if(riftFlash){V a=rise(riftFrom,.25),b=rise(hero.p,.25);plane(a,b,rise(b,1.46),rise(a,1.46),zero,VIO,riftFlash*8);}
}
