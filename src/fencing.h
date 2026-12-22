// Live fencing. Cue the feet first, then the turn of the trunk and
// finally the line of the point. Timings are in 60 Hz simulation ticks.
// No new battle state or hit-test inputs.
typedef struct {
 float set,probe,draw,high,beat,forward[2],wide[2];
} Watch;
static Watch watchLine(int id){
 Watch g={0};
 Actor *a=mob+id;
 if(state!=PLAY||!a->hp)return g;
 // Each fighter marks a different tempo. Open the line twice, the
 // second time withdrawing from it, then settle over the leading knee.
 int period=id?163+((id*11+ch*7)%31):154;
 // Exchange short and long measures. A rest occurs only when
 // both soles have settled so the next cycle starts in balance.
 int unitTicks=age+id*63+ch*17;
 int bar=unitTicks%(period*3+57);
 int measure=bar<period?0:bar<2*period+39?1:2;
 int tick=bar-(measure==0?0:measure==1?period:2*period+39);
 if(measure==1)tick=max(0,tick-39);
 float t=min(tick,period)*(154.f/period);
 float range=id?len(sub(a->p,hero.p)):10.f;
 if(!id)loop(j,count)if(mob[j+1].hp)range=min(range,len(sub(mob[j+1].p,a->p)));
 float tight=1-ease(range,1.72f,2.65f);
 #define MARK(l,m,r) (ease(t,l,m)*(1.f-ease(t,m,r)))
 #define HOLD(l,m,n,r) (ease(t,l,m)*(1.f-ease(t,n,r)))
 float set=1-ease(a->speed,.13f,.80f);
 g.set=set;
 g.probe=HOLD(7,24,32,57)*(measure==1?.56f:1.f)*(1-.22f*tight);
 g.draw=HOLD(49,70,79,103)*(1.f-.34f*tight);
 g.high=HOLD(80,102,110,142)*(measure==2?.62f:1.f);
 g.beat=MARK(111,124,146);
 // Every change of mark is an instruction to the free leg, not a
 // displacement applied to a planted boot. Rear foot moves second.
 g.forward[1]=.135f*HOLD(0,8,48,56)-.077f*HOLD(48,56,95,103);
 g.forward[0]=.127f*HOLD(16,24,36,44)-.086f*HOLD(36,44,80,88);
 g.wide[1]=.048f*HOLD(0,8,48,56)-.035f*HOLD(48,56,95,103);
 g.wide[0]=.045f*HOLD(16,24,36,44)+.068f*HOLD(36,44,80,88);
 #undef HOLD
 #undef MARK
 return g;
}
