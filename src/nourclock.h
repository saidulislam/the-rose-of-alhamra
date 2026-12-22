// A cut has its own 60 Hz time line. Reuse the simulation (including
// every audio cue) while letting the GPU present fewer in-between poses.
typedef struct {double owed;int previous,slow;} CutClock;
static int contactFrame(int t){
 if(t==cuts[cut].hit)return 1;
 if(cut>=7)return 0;
 return t==firstBind()||((cut==3||cut==6)&&t==41)||(cut==6&&t==63);
}
static int advanceCut(CutClock *c,int k){
 if(c->previous!=cut+1||c->slow!=halfSpeed)c->owed=0;
 c->previous=cut+1;c->slow=halfSpeed;
 int spent=1;
 // The first pose after a cut, crosses and fatal blow must actually
 // reach the screen. Never let a late frame consume the next scene.
 while(c->owed>=.99999&&spent<3&&age>0&&age<cuts[cut].end-1&&
       !contactFrame(age)&&!exitHold&&!quit){
  // Particle movement normally runs inside effects(). Maintain the
  // same integration when a non-contact pose goes unpresented.
  loop(i,350){
   Spark *s=sparks+i;if(!s->life)continue;
   s->life--;s->vel=mul(rise(s->vel,-.0049f),.955f);s->p=add(s->p,s->vel);
  }
  // Feet, knee poles, cloth and arm clearance have pose history.
  // Advance that history even when this pose will never be drawn.
  // The presented pose is still solved exactly once in render().
  skipLegMesh=1;arrange();skipLegMesh=0;
  c->owed-=1.;spent++;
  update(k);score();
  if(state!=FINALE||c->previous!=cut+1)break;
 }
 return spent;
}
static void tallyCut(CutClock *c,double dt){
 // Bound catch-up on long system stalls. An overrun must not shorten
 // the following fight or carry from a replay into player control.
 double due=c->owed+dt*(c->slow?30.:60.)-1.;
 c->owed=due<-.65?-.65:due>3.?3.:due;
}
