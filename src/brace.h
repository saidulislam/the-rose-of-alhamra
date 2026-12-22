// Pressure travels through the pair. Both actors read the same captured
// catch axis. The hilt constraint remains owned by the weapon solver.
static void meetWeight(int id,V *hip,V *neck){
 SteelBind *b=&lockedSteel;
 if(state!=PLAY||!b->ready||!b->id||b->id>count||(id&&id!=b->id)||ground[id].time)return;
 float t=frame-b->begin;
 if(t<0||t>=26||!mob[b->id].hp||ground[b->id].time)return;
 // Opposite redirections, swept checks and heavy overhead cuts.
 static const struct {float mass,redirect,delay;} captain[7]={
  {1.04f,.66f,.5f},{.76f,1.16f,0},{.98f,-.87f,1},
  {.82f,-1.12f,0},{1.26f,.43f,1.8f},{.88f,1.13f,.5f},{1.18f,-.83f,1.4f}
 };
 int c=b->id>1?mob[b->id].type:ch;
 V axis=unit(sub(b->anchor[1],b->anchor[0]));
 V turn=mul(cross(axis,up),b->side*captain[c].redirect);
 float delay=captain[c].delay;
 float weight=captain[c].mass*(1-ease(t,6,26));
 if(!id&&(hero.atk||dash||leap))weight*=1-ease(t,4,11);
 float accept=pulse(t,0,4+delay,12);
 float push=pulse(t,3,10+delay,19);
 float shed=pulse(t,6,14+delay,26);
 float knees=pulse(t,1,7+delay,20);
 V pelvis=along(mul(axis,id?-.049f*accept+.046f*shed:-.071f*accept+.045f*push),
                turn,(id?-.029f:.035f)*push);
 V ribs=along(mul(axis,id?-.080f*accept+.099f*shed:-.106f*accept+.071f*push),
              turn,id?-.076f*shed:.065f*push);
 // Counter-weight the release on the opposite side of the pelvis.
 CrossCut shape=catchShape(b->id);
 float loadAhead=pulse(t,0,6+delay,17);
 ribs=along(ribs,cross(axis,up),(id?-1:1)*shape.slant*loadAhead);
 pelvis=along(pelvis,cross(axis,up),(id?1:-1)*shape.slant*.65f*loadAhead);
 ribs.y+=shape.height*.45f*loadAhead;
 // Rear foot receives the impulse before the front leg drives the return.
 float step=pulse(t,2,8+delay,17);
 float returnUp=pulse(t,10,17+delay,26);
 pelvis=along(pelvis,axis,(id?.015f:-.019f)*step);
 ribs=along(ribs,axis,(id?.019f:-.016f)*returnUp);
 *hip=along(*hip,rise(pelvis,-.067f*knees+.012f*returnUp),weight);
 *neck=along(*neck,rise(ribs,-.068f*knees+(id?.038f:.012f)*shed),weight);
}
