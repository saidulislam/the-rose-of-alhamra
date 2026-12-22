// Generate paired wrist tracks. Compile this host tool with bake.sh.
// Future samples are available offline, so both fighters can anticipate
// a clearance adjustment instead of reacting a tick after it happens.
#define PREPARE_DUELS
#define main originalMain
#include "storm.c"
#undef main
typedef struct{Figure f[2];Volume h[2][32];} Moment;
static Moment poses[210],rawPoses[210];
static Pose blend(Pose p,Pose q,float w){
 V d=unit(between(p.axis,q.axis,w));
 p.side=rollEdge(p,q,d,w);p.axis=d;p.normal=cross(p.side,d);
 p.hand=between(p.hand,q.hand,w);return p;
}
static float reachError(Figure*g,Pose p){
 float worst=.675f;
 loop(j,2){
  V a=gripWrist(p,j),b=along(rise(g->neck,-.097f),g->crossDir,j?.192f:-.192f);
  worst=max(worst,len(sub(a,armRoot(b,a,g->chestDir))));
 }
 return worst;
}
static void optimize(int n){
 int savedFrame=frame;
 loop(it,60){
  // Alternate both traversal order and arm priority.
  for(int s=1;s<n-1;s++){
   int t=it%2?s:n-1-s;
   age=t;partner=lockPartner();
   if(partner>0)continue;
   memcpy(figure,poses[t].f,sizeof poses[t].f);
   memcpy(hull,poses[t].h,sizeof poses[t].h);
   loop(j,2){
    int k=(it+j)%2;
    // Only the attacking blade has a mark on the final beat.
    if(!k&&t==cuts[cut].hit)continue;
    Pose p=figure[k].hand,base=rawPoses[t].f[k].hand;
    Pose mid=blend(poses[t-1].f[k].hand,poses[t+1].f[k].hand,.5f);
    // Penalize a change of velocity as well as speed. The symmetric
    // fourth difference distributes a correction before and after
    // contact. Do not extrapolate the twisting blade's tangent frame.
    if(t>=2&&t+2<n){
     Pose far=blend(poses[t-2].f[k].hand,poses[t+2].f[k].hand,.5f);
     float carry=(cut==2&&k&&t<firstBind())?-.05f:.24f;
     mid.hand=between(mid.hand,far.hand,-carry);
     V direction=unit(between(mid.axis,far.axis,-carry));
     turnSteel(&mid,direction);
    }
    Pose goal=blend(mid,base,.010f);
    // Continue on the contact side until the point has cleared the
    // opponent. Starting a withdrawal across the centreline forces a
    // correction to choose opposite sides of the chest on adjacent ticks.
    int u=t-cuts[cut].hit;
    if(k==0&&u>0&&(cut==3||cut==4)){
     float side=cut==3?-1:1;
     float out=cut==3?21:17;
     Pose pull=base;
     turnSteel(&pull,unit(v(side*(cut==3?.61f:.42f),-.26f,-1)));
     pull.hand.z+=.087f;
     goal=blend(goal,pull,.31f*pulse(u,0,7,out));
    }
    if(k==0&&cut==1&&u<0){
     Pose slip=base;
     turnSteel(&slip,unit(v(-.7f,.67f,-1.f)));
     goal=blend(goal,slip,.26f*pulse(u,-21,-8,0));
    }
    Pose q=blend(p,goal,.78f);
    q.hand=add(base.hand,capped(sub(q.hand,base.hand),.119f));
    float bound=reachError(figure+k,base)+.001f;
    loop(r,2){
     V wrist=gripWrist(q,r);
     V root=along(rise(figure[k].neck,-.097f),figure[k].crossDir,r?.192f:-.192f);
     V out=sub(wrist,armRoot(root,wrist,figure[k].chestDir));
     if(len(out)>bound)q.hand=along(q.hand,unit(out),bound-len(out));
    }
    figure[k].hand=q;refresh(k);
   }
   // Project both wrists onto the feasible set after each smoothing
   // step. Tangential motion survives even when the edge grazes a hull.
   loop(pass,14){
    int change=0;
    loop(j,2){
     int k=(it+j)%2;
     Pose*q=&figure[k].hand;
     int moved=hiltSpace(k,0);moved|=blocked(k,0);
     if(bladePoint(*q,1).y<.051f){avoidFloor(q);moved=1;}
     if(moved){change=1;refresh(k);}
    }
    if(pairSolve(0,1,0)){refresh(0);refresh(1);change=1;}
    if(!change)break;
   }
   memcpy(poses[t].f,figure,sizeof poses[t].f);
   memcpy(poses[t].h,hull,sizeof poses[t].h);
  }
 }
 frame=savedFrame;
}
static void xyz(V a){
 printf("%d,%d,%d,",(int)roundf(a.x*8000),(int)roundf(a.y*8000),(int)roundf(a.z*8000));
}
int main(void){
 testing=0;run=fresh;titleScreen();eye=v(0,2,5);
 printf("// Baked by finesse.c. Tangent frames and palm centres at 60 Hz.\nstatic const short duelSamples[][2][9]={\n");
 int offset[7],total=0;
 loop(c,7){
  watchCut(c);offset[c]=total;
  int n=cuts[c].end;
  loop(t,n){
   num=0;arrange();
   memcpy(poses[t].f,figure,sizeof poses[t].f);
   memcpy(poses[t].h,hull,sizeof poses[t].h);rawPoses[t]=poses[t];update(0);
  }
  state=FINALE;cut=c;fallen=1;actors=2;ids[0]=0;ids[1]=1;
  optimize(n);
  loop(t,n){
   printf("{");
   loop(j,2){
    Pose q=poses[t].f[j].hand;
    if(len(q.hand)>3.99f)return 2;
    printf("{");xyz(q.hand);xyz(q.axis);xyz(q.side);printf("},");
   }
   printf("},\n");
  }
  total+=n;state=STUDY;
 }
 printf("};\nstatic const int duelStart[]={");
 loop(i,7)printf("%d,",offset[i]);printf("};\n");
 return total!=1044;
}
