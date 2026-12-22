// Two damped followers in world space, one behind each ear. Let the
// roots turn with the skull, and progressively lag the free ends.
// Integrate once per simulation tick even if a shadow pass revisits us.
typedef struct {V pos,vel,anchor,trail,tipSpeed,under,drift;} HairTip;
typedef struct {HairTip side[2];int scene,stamp,ready;} HairMemory;
static HairMemory lockState[N+2];
static void settleLocks(Cranial q,int key,int longHair,V *lag){
 HairMemory *memory=lockState+key;
 int dt=frame-memory->stamp;
 float span=longHair?.219f:.132f;
 loop(j,2){
  HairTip *p=memory->side+j;
  V target=crownAt(q,(j?1:-1)*.102f,-span,longHair?.051f:-.094f);
  if(!memory->ready||memory->scene!=state||dt<0||dt>8||len(sub(target,p->anchor))>.24f){
   *p=(HairTip){target,zero,target,target,zero,target,zero};
  }else if(dt){
   for(int i=1;i<=dt;i++){
    V goal=between(p->anchor,target,(float)i/dt);
    p->vel=add(mul(p->vel,longHair?.746f:.69f),mul(sub(goal,p->pos),longHair?.072f:.105f));
    p->pos=add(p->pos,p->vel);
    V slip=sub(p->pos,goal);float d=len(slip);
    if(d>.047f){p->pos=along(goal,slip,.047f/d);p->vel=mul(p->vel,.55f);}
    // Separate the heavier curl above the ear from the light tip.
    // Both integrate on the simulation clock. Clamp in world space so
    // a sudden reversal cannot sling a curl across the face.
    p->tipSpeed=add(mul(p->tipSpeed,longHair?.68f:.62f),
                    mul(sub(p->pos,p->trail),longHair?.108f:.151f));
    p->trail=add(p->trail,p->tipSpeed);
    // The shorter underlayer settles sooner. Independent state
    // preserves phase across camera cuts and changes in detail.
    p->drift=add(mul(p->drift,.58f),mul(sub(goal,p->under),longHair?.15f:.21f));
    p->under=add(p->under,p->drift);
    V inner=sub(p->under,goal);
    if(dot(inner,inner)>.0009f){
     p->under=along(goal,unit(inner),.03f);
     p->drift=mul(p->drift,.5f);
    }
    V slack=sub(p->trail,p->pos);
    if(dot(slack,slack)>.000484f){
     p->trail=along(p->pos,unit(slack),.022f);
     p->tipSpeed=between(p->tipSpeed,p->vel,.58f);
    }
   }
   p->anchor=target;
  }
  V d=sub(between(p->pos,p->trail,longHair?.54f:.43f),target);
  // Under the veil keep the side curls clear of her cheeks. As the
  // head nods, the free length retains a fraction of world vertical.
  d=along(d,sub(q.vertical,up),span*.34f);
  lag[j]=add(mul(q.right,clamp(dot(q.right,d)*.63f,longHair&&j?-.004f:-.021f,longHair&&!j?.004f:.021f)),
   add(mul(q.front,clamp(dot(q.front,d)*.68f,longHair?-.008f:-.024f,longHair?.021f:.011f)),mul(q.vertical,clamp(dot(q.vertical,d)*.26f,-.008f,.013f))));
 }
 memory->stamp=frame;memory->scene=state;memory->ready=1;
}
