// Bashir carries sealed orders. The telegraph and footwork test share
// the line he chose before committing. A dash straight through him,
// a blocked attack or simply waiting beyond reach cannot shake them loose.
// Carry the 1.32 m advance through the last preparation step and the
// point extension. The final step and tell use the same distance curve.
static float keeperDrive(int phase){
 return 1.32f*ease((float)phase,-12,7);
}
static int canDropOrders(void){
 return state==PLAY&&ch==4&&!duel&&secondPhase&&mob[1].hp&&!orders.secured&&!orders.remaining;
}
static void markThrust(Actor*a){
 orders.armed=canDropOrders();
 if(!orders.armed)return;
 orders.origin=a->p;
 orders.forward=dir(a->ang);
 orders.side=cross(orders.forward,up);
 orders.start=dot(sub(hero.p,a->p),orders.side);
}
static void spillOrders(void){
 if(!orders.armed||!canDropOrders())return;
 orders.armed=0;
 Actor*b=mob+1;
 V d=sub(hero.p,orders.origin);
 float side=dot(d,orders.side),advance=dot(d,orders.forward);
 // Clear the locked line with actual sideways travel and stay beside
 // the thrust. An actor stopped against the parapet can't drop a case.
 if(fabsf(side)<1.04f||fabsf(side-orders.start)<.96f||advance<-.45f||advance>3.62f
    ||dot(sub(b->p,orders.origin),orders.forward)<.92f)return;
 V sideDir=mul(orders.side,side>0?-1:1);
 orders.from=rise(along(b->p,sideDir,.31f),.94f);
 orders.place=along(along(orders.origin,orders.forward,-.36f),sideDir,.91f);
 float d0=len(orders.place);
 if(d0>6.15f)orders.place=mul(orders.place,6.15f/d0);
 orders.remaining=orders.limit=assist?390:240;
 accent(DRAW);
}
static void recoverOrders(void){
 if(!orders.remaining||!mob[1].hp||state!=PLAY)return;
 int t=orders.limit-orders.remaining;
 if(t==25)signalTone(1);
 if(t>=25&&altitude<.23f&&len(sub(hero.p,orders.place))<.89f){
  orders.remaining=0;orders.secured=1;
  silkTap(1);scatter(rise(orders.place,.24f),GOLD,17);
  tell("My seal? I never signed this.");
 }else if(!--orders.remaining)tell("Orders lost. Bait another long thrust.");
}
// Ivory parchment, brass ferrules, dark silk and a red wax seal.
// Tumble from the belt, then lie flat. Keep the shadow on the ground.
static void orderCase(void){
 if(state!=PLAY||!orders.remaining)return;
 float u=clamp((orders.limit-orders.remaining)/25.f,0,1);
 float theta=TAU*u;
 V axis=add(mul(orders.side,cosf(theta)),mul(up,sinf(theta)));
 V midpt=rise(between(orders.from,rise(orders.place,.066f),u), .80f*u*(1-u));
 tube(along(midpt,axis,-.165f),along(midpt,axis,.165f),.051f,.051f,0xffde97,10);
 for(int s=-1;s<=1;s+=2){
  V out=mul(axis,s);
  tube(along(midpt,out,.126f),along(midpt,out,.151f),.054f,.054f,0x7d4924,10);
  tube(along(midpt,out,.151f),along(midpt,out,.181f),.055f,.062f,GOLD,10);
 }
 tube(along(midpt,axis,-.038f),along(midpt,axis,.038f),.056f,.057f,0x128182,10);
 V seal=cross(axis,orders.forward);
 tube(along(midpt,seal,.043f),along(midpt,seal,.067f),.039f,.035f,0xb82922,10);
}
static void orderLight(void){
 if(state!=PLAY||!orders.remaining)return;
 float t=orders.remaining/(float)orders.limit;
 V p=rise(orders.place,.039f);
 disc(p,.34f,0x160e14,168);
 ring(p,.48f,.019f,0,TAU,GOLD,133,36);
 ring(p,.51f,.046f,0,TAU*t,t<.25f?0xff8240:GOLD,248,36);
 float a=.031f*frame;
 loop(i,8){
  V r=dir(a+i*PI/4),pt=along(p,r,.4f),w=mul(cross(r,up),.036f);
  plane(along(pt,r,-.062f),add(pt,w),along(pt,r,.063f),sub(pt,w),zero,0xffedbe,204);
 }
}
