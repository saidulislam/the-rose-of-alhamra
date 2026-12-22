#define main game_main
#include <storm.c>
#undef main
int main(void){
 testing=1;run=fresh;titleScreen();eye=v(0,2,5);
 loop(mode,3)loop(c,7){
  freshBattle(c);
  if(mode){loop(i,count)mob[i+1].hp=mob[i+1].maxhp=100000;}
  V prior[N+1][6]={0},vel[N+1][6]={0};
  int tick[N+1]={0},valid[N+1]={0};
  for(int n=0;n<(mode?400:2400)&&state==PLAY;n++){
   int keys=trialInput();
   if(mode){hero.hp=125;camYaw+=.009f;keys=n%9?0:A;
    if(mode==2)keys=n%73<32?(n%9?0:A):n%73==32?X:n%73==44?B|LEFT:RIGHT;}
   update(keys);num=0;
   if(state!=PLAY)break;
   arrange();
   printf("sim %d %d %d %d %d %d %d %d %d %d %d\n",mode,c,n,keys,frame,hero.hp,mob[1].hp,hero.atk,mob[1].atk,hitMask,parries);
   loop(id,count+1){
    if(mob[id].atk){
     Pose q=bladeSample(id,mob[id].atk,0);
     V tip=bladePoint(q,1);
     printf("sim edge %d %a %a %a %a %a %a %a %a %a\n",id,q.hand.x,q.hand.y,q.hand.z,tip.x,tip.y,tip.z,q.axis.x,q.axis.y,q.axis.z);
    }
    if(!figure[id].active||!mob[id].hp||tick[id]==frame)continue;
    Figure g=figure[id];Pose p=g.hand;
    V sample[]={p.hand,bladePoint(p,1),g.hip,g.neck,bootPos[id][0],bootPos[id][1]};
    if(tick[id]&&tick[id]==frame-1){
      if(valid[id])printf("%d %d %d %d %d %d %d %d %d %d %d",mode,c,id,frame,mob[id].atk,mob[id].wind,combo,guard,dash,partner,impact);
      loop(j,6){
       V d=sub(sample[j],prior[id][j]);
       if(valid[id])printf(" %.5f %.5f",len(d),len(sub(d,vel[id][j])));vel[id][j]=d;
      }
      if(valid[id])puts("");valid[id]=1;
    }else valid[id]=0;
    loop(j,6)prior[id][j]=sample[j];tick[id]=frame;
   }
  }
 }
 reportFit();
 return gloveHits||sleeveHits||piercing||ownFaults||pairHits||silkHits||pomFaults||handFaults||guardFaults||fistFaults;
}
