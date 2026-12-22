// These teaching encounters are safe. Each optional spell route has a
// physical counterpart and the choice survives death or a cold resume.
static V station(int side){return ch==6?v(0,0,-4.5):v(side==1?-3:3,0,-.5);}
static V north(void){return v(0,0,-5.3);}
static void resolvePath(int side){
 run.path=pathChoice=side;pathTicks=1;pathAction=pathStep=pathTime=notice=0;
 run.phase=PASSAGE;checkpoint();
 scatter(rise(station(side),1.1),side==2?GOLD:JADE,39);fx(2);
}
static void advanceSafe(V d,int k){
 V prev=hero.p;travel(d,k);limitCrossing(prev);hero.p.z=max(hero.p.z,-6.1f);
 if(ch==6&&pathChoice)return;
 for(int i=1;i<=(ch==6?1:2);i++){
  V h=station(i);if(ch==4||ch==5)h.z-=.47;
  V q=sub(hero.p,h);float radius=ch==6?.64:.76;
  if(len(q)<radius)hero.p=along(h,len(q)<.001?v(0,0,1):unit(q),radius);
 }
}
static void passageTick(int k,int p){
 dec(notice);dec(blast);dec(riftFlash);dec(mirrorFlash);dec(hero.atk);
 V d=stickMove(v(moveX(k),0,-moveY(k)));
 if(pathChoice){
  if(pathTicks<90)pathTicks++;
  shelterTick(p);
  advanceSafe(d,k);
  if(pathTicks>=40&&closeTo(north())&&(p&A)){run.phase=CAMPFIRE;checkpoint();startFight();}
  return;
 }
 if(pathAction){
  int side=pathAction;
  pathTime++;
  if(ch==1&&side==1){
   advanceSafe(d,k);
   if(pathTime==36)signalTone(0);
   if(pathTime>=72){
    if(len(sub(hero.p,station(1)))>=1.55f){blast=14;resolvePath(1);}
    else{pathTime=0;tell("Move clear of the ring. The spell will strike again.");}
   }
  }else if((ch==3||ch==4)&&side==1){
   if(k&A){if(pathTime%15==1)fx(1);pathStep++;}
   else if(pathStep)pathStep--;
   hero.ang+=wrap(yaw(sub(station(side),hero.p))-hero.ang)*.17;
   if(pathStep>=60)resolvePath(side);
   else if(p&B)pathAction=pathTime=pathStep=0;
  }else if(ch==3){
   if(pathTime==46)signalTone(1);
   if((p&L)&&pathTime>=46&&pathTime<=82){mirrorFlash=26;resolvePath(side);}
   else if(pathTime>95)pathTime=0;
  }else if(ch==5&&side==2){
   int wanted=pathStep==0?X:A;
   if(pathTime>90){pathStep=pathTime=0;}
   if(p&(A|X)){
    if((p&wanted)&&pathTime>=24&&pathTime<=64){
     fx(4);pathStep++;pathTime=0;if(pathStep==2)resolvePath(side);
    }else{pathStep=pathTime=0;fx(7);}
   }
  }else if(pathTime>=26)resolvePath(side);
  if((p&B)&&!pathChoice&&ch!=1)pathAction=pathTime=pathStep=0;
  return;
 }
 advanceSafe(d,k);
 int side=closeTo(station(1))?1:ch!=6&&closeTo(station(2))?2:0;
 if(!side)return;
 int key=side==1?A:ch==3?L:ch==4?R:ch==5?X:A;
 if(!(p&key))return;
 pathAction=side;pathStep=pathTime=notice=0;
 hero.ang=yaw(sub(station(side),hero.p));hero.speed=0;
 if(ch==1&&side==1){rune=station(1);fx(3);}
 else if(ch==4&&side==2){
  riftFrom=hero.p;hero.p=v(2.01,0,-2.4);riftFlash=22;hero.ang=0;fx(3);
 }else if(ch==5&&side==1){combo=0;hero.atk=27;fx(0);}
 else if(ch==6){toll();}else fx(4);
}
