// One hilt frame drives both wrists, rendered steel, and swept contact.
typedef struct{V hand,axis,side,normal;float torso,bend,lean;int kind; V gripRight,gripNeck;float palmFollow;} Pose;
static V gripWrist(Pose,int);
#include "profiles.h"
// A directed second cut ends the combination with the point. Both paths
// share the first cut's low recovery and the same collision sampler.
static int pierce, turnChecked;
static int lunging(void){return pierce&&combo==1&&hero.atk;}
// Render and contact both start from the same authored cut. The contact sweep
// always sees fixed simulation ticks, including when the camera slows down.
// Rear leg carries the caster while the front foot marks the rising
// crest. Both the sword and the ankle key off the live deadline.
#include "tcdriver.h"
#include "fencing.h"
#include "fajr_stunts.h"
#include "paired.h"
#include "matar_duel.h"
static Pose bladeSample(int index,float remaining,int visual){
 Actor *a=&mob[index];int player=!index;
 float f=player?(duration(combo)-remaining)/(float)duration(combo):(22-remaining)/22.f;
 f=clamp(f,0.f,1.f);
 if(!player&&a->wind)f=0;
 float palmFollow=0;
 float heading=a->ang,y=.035f,pitch=.255f,rollAngle=.09f,handYaw=.035f,reach=.614f,level=1.165f;
 float twist=.04f,lean=.058f,bend=0;
 // Give the idle hand room to breathe. Fade its small offsets before the
 // blade accelerates so the start and end of a cut share the ready posture.
 if(visual){
  float reflect=ch==2&&state==PLAY&&mirrorFlash?ease(26-mirrorFlash,0,6)*ease(mirrorFlash,0,9):0;
  int court=ch==2&&state==PLAY;
  float relaxed=1;
  if(player&&remaining>0)relaxed=1-ease(f,0,.17f)+ease(f,.83f,1);
  if(!player&&(remaining>0||a->wind)){
   float load=steelWind(a)-a->wind;
   relaxed=a->wind?1-ease(load,0,12):ease(f,.83f,1);
  }
  // Reintroduce the moving guard over the entire recovery. The last
  // four ticks alone cannot carry a low point up to temple height.
  if(state==PLAY&&remaining>0&&!a->wind&&(!player||!queue)){
   float phase=exitPhase(index,f);
   if(phase>0)relaxed=smooth(phase);
  }
  if(player&&guard)relaxed*=1-ease((assist?20:17)-guard,0,4)*ease(guard,0,6);
  if(player&&dash)relaxed*=1-ease(16-dash,0,5)*ease(dash,0,7);
  if(relaxed>.001f){
   float breath=sinf(frame*.039f+index*2.17f),pace=sinf(a->step)*a->speed;
   float lift=.5f-.5f*cosf(a->step*2.f);
   pitch+=relaxed*(.017f*breath+.013f*a->speed*sinf(a->step*2));
   level+=relaxed*(.010f*breath+.018f*a->speed*lift);
   twist+=relaxed*(.015f*breath-.083f*pace);
   y-=relaxed*.064f*pace;handYaw-=relaxed*.055f*pace;
   lean+=relaxed*(.012f*breath+.073f*a->speed);
   bend+=relaxed*(.032f+.019f*a->speed);
   if(!player){
    // Broad guard, low counter guard and high guard have different silhouettes.
    float stance=a->type==1?-1.f:a->type==2?1.f:0.f;
    pitch+=relaxed*stance*.26f;
    level+=relaxed*stance*.097f;
    y+=relaxed*(.15f+.31f*stance);
    handYaw+=relaxed*(.11f+.16f*stance);
    twist+=relaxed*(.08f+.12f*stance);
   }
   if((state==STUDY&&portrait&&!remaining)||state==PLAY){
    // Vary the ready position without disturbing any contact sample. Each
    // wrist is still derived from the same rotating grip. The palm initiates
    // the transfer, then the tip settles a beat later.
    typedef struct {float az,pitch,wrist,level,reach,roll,twist,lean,bend;} Ready;
    static const Ready guardLine[]={
     {.18,.94,.13,1.29,.475,.08,.14,.052,.038},
     { .59,.92,.52,1.34,.45,-.46,.34,.033,.036},
     {-.46,-.38,-.26,1.08,.57,.31,-.15,.103,.086},
     { .05,.12,-.13,1.25,.67,.78,-.11,.095,.061},
     {-1.20,.35,.21,1.25,.40,.72,.19,.049,.024},
     { .48,-.56,.33,1.09,.57,-.58,.31,.049,.082},
     {-.71,.04,-.58,1.08,.54,.35,-.39,.099,.092},
     { .76,1.22,.55,1.29,.43,-.53,.36,.013,.012}};
    int owner=player?0:index==1?ch+1:1+index%6;
    Ready g=guardLine[owner];
    if(state==STUDY&&!player){
     // Support the blade away from the chest with the point raised.
     if(owner==1)g=(Ready){.92f,.50f,.23f,1.255f,.46f,-.11f,.25f,.02f,.048f};
     if(owner==5)g=(Ready){1.37f,.72f,.29f,1.265f,.49f,-.08f,.16f,.085f,.10f};
     if(owner==7)g=(Ready){1.32f,1.31f,.51f,1.31f,.455f,-.52f,.31f,.03f,.023f};
    }
    // The guard sits diagonally outside the face in the study. Move the
    // entire hilt frame so neither wrist slips on the leather.
    if(state==STUDY&&player){
     // The lead hand sets the elevation. Fold the elbows to draw up the
     // hilt as the point returns to the centre line, then guard the temple.
     float riseGuard=ease(guardPhase,0,1),high=ease(guardPhase,1,2);
     g=(Ready){.98f-.61f*riseGuard+1.02f*high,
      1.02f+.28f*riseGuard-.91f*high,.18f-.18f*riseGuard-.48f*high,
      1.275f+.019f*riseGuard+.468f*high,.442f-.066f*riseGuard+.012f*high,
      .05f+.81f*high,.16f-.11f*riseGuard+.10f*high,.031f-.033f*high,.021f};
    }
    float tick=frame*.034f+owner*1.763f;
    float load=.5f-.5f*cosf(tick);
    float give=sinf(tick-.44f);
    float mix=state==STUDY?1:relaxed*(player?.72f:.42f)*(1-ease(a->speed,.35f,1.f));
    if(state==PLAY&&player){
     if(guard||dash||leap||riftFlash)mix=0;
     else if(mirrorFlash)mix*=court?1-reflect:0;
    }
    y+=mix*(g.az+.109f*give-y);
    pitch+=mix*(g.pitch+.073f*sinf(tick-.71f)-pitch);
    handYaw+=mix*(g.wrist+.057f*sinf(tick)-handYaw);
    level+=mix*(g.level+.022f*give-level);
    reach+=mix*(g.reach+.028f*load-reach);
    rollAngle+=mix*(g.roll+.086f*give-rollAngle);
    twist+=mix*(g.twist+.055f*sinf(tick+.26f)-twist);
    lean+=mix*(g.lean+.023f*load-lean);
    bend+=mix*(g.bend+.015f*load-bend);
   }
   if(state==PLAY||state==LESSON){
    // Keep the hero's blade in a high outside line at rest. Drop the
    // point diagonally across the body at speed. Blend out before the
    // live damage frames, and leave gallery and cinematic poses alone.
    StageStroke live=stageCarry(index);
    float k=relaxed*(player?1.f:.64f);
    if(player){
     k*=court&&mirrorFlash&&!leap&&!landTime?1-reflect:1-ease(leap+landTime+mirrorFlash+riftFlash,0,6);
     float advance=ease(a->speed,.16f,.87f);
     float opening=.24f+.50f*advance;
     y+=k*(.29f-1.18f*advance);
     pitch+=k*(.34f-.68f*advance);
     handYaw+=k*(.085f+.455f*advance);
     level+=k*(.117f-.155f*advance);
     rollAngle+=k*(.32f+.29f*advance);
     twist+=k*(.058f+.059f*advance);
     reach-=k*(.088f+.071f*opening);
     bend+=k*.027f;
    }
    handYaw+=k*live.sweep*.72f;
    pitch+=k*(1.28f*live.level+.22f*live.roll);
    rollAngle+=k*live.roll;
    y+=k*live.sweep;
    level+=k*(live.level-live.sink*.4f);
    reach+=k*live.radius;
    twist+=k*live.chest*.74f;
    if(state==PLAY){
     // Recover to the outside shoulder. Test the long line, disengage
     // across the opponent's point, then raise the guard at the temple.
     Watch w=watchLine(index);
     float offer=w.probe,back=w.draw,high=w.high,tap=w.beat;
     float side=player?1.f:(a->type==1?-1.f:1.f);
     float use=w.set*relaxed;
     if(player)use*=court&&mirrorFlash&&!leap&&!landTime?1-reflect:1-ease(leap+landTime+mirrorFlash+riftFlash,0,6);
     if(index==1&&curse)use*=1-ease(castLength-curse,0,8)*ease(curse,0,8);
     if(!player)use*=.76f;
     float take=use*(player?.94f:.67f);
     y+=take*(side*(1.00f-1.26f*offer-.23f*back-1.63f*high-.35f*tap)-y);
     pitch+=take*(.78f-.66f*offer-.67f*back+.28f*high-.53f*tap-pitch);
     handYaw+=take*(side*(.45f-.51f*offer+.16f*back-.70f*high-.18f*tap)-handYaw);
     level+=take*(1.31f-.20f*offer-.24f*back+.22f*high-.14f*tap-level);
     rollAngle+=take*(side*(.46f-.35f*offer-.66f*back+.53f*high-.68f*tap)-rollAngle);
     reach+=take*(.446f+.249f*offer+.075f*back-.044f*high+.126f*tap-reach);
     twist+=take*(side*(.36f-.49f*offer+.19f*back-.64f*high-.14f*tap)-twist);
     lean+=take*(.065f+.071f*offer-.083f*back-.018f*high+.052f*tap-lean);
     bend+=use*(.036f*offer-.027f*high+.027f*tap);
    }
   }
   if(player&&(state==PLAY||state==LESSON)){
    float mirror=relaxed*(court?reflect:ease(27-mirrorFlash,0,6)*ease(mirrorFlash,0,12));
    if(court&&mirrorFlash){
     // Sink behind the guard, receive high, then extend along the
     // other edge to return the spell instead of posing through it.
     float send=ease(26-mirrorFlash,6,17)*mirror;
     float brace=mirror-send;
     twist+=.21f*brace-.59f*send;lean+=.127f*send-.052f*brace;
     bend+=.111f*brace+.057f*send;
     handYaw+=.27f*brace-.54f*send;reach+=.064f*send-.086f*brace;
     y+=.23f*brace-.47f*send;pitch-=.81f*send;
     level+=.078f*brace-.164f*send;
    }
    float rift=relaxed*ease(riftFlash,0,18);
    float jump=relaxed*ease(39-leap,0,10)*ease(leap,0,14);
    float land=relaxed*(.43f*ease(8-leap,0,7)*ease(leap,0,1)
        +ease(13-landTime,0,4)*ease(landTime,0,9));
    float unfurl=jump*ease(39-leap,12,30);
    pitch+=.51f*jump-.82f*unfurl;twist+=.15f*jump-.31f*unfurl;
    level+=.14f*jump-.19f*unfurl;
    // Mirror catches high. Rift emerges beyond the target in a low finish.
    pitch+=.79f*mirror-.57f*rift-.28f*jump;
    level+=.22f*mirror-.08f*rift+.12f*jump;
    y+=-.66f*mirror-1.23f*rift+.57f*jump;
    rollAngle+=.45f*mirror+.82f*rift;
    handYaw+=.12f*mirror-.61f*rift+.39f*jump;
    twist+=.18f*mirror-.48f*rift+.29f*jump;
    lean+=.097f*rift+.066f*jump+.09f*land;
    bend+=.1f*rift+.062f*jump+.107f*land;
   }
  }
 }
 if(visual&&index==1&&ch==2&&state==PLAY){
  // Nadir lifts with the chest, then the hilt, then the tip. A reflected
  // wave folds his guard over the planted thigh instead of cutting to idle.
  float echo=rainEcho();
  float crest=crestLoad(index);
  float load=magicType==2?(curse?rainLoad(curse):echo*rainLoad(reflectedPhase)):0;
  float stamp=blast?ease(blast,0,11)*(1-ease(blast,11,14)):0;
  float recoil=mirrorFlash?.8f*ease(26-mirrorFlash,2,13)*ease(mirrorFlash,0,13):0;
  twist-=.47f*load+.12f*crest-.19f*stamp-.48f*recoil;
  level+=.37f*load+.12f*crest-.143f*stamp-.19f*recoil;
  pitch+=1.42f*load+.13f*crest-.42f*stamp-.46f*recoil;
  y-=.87f*load+.13f*crest-.77f*recoil;
  handYaw-=.57f*load+.09f*crest-.34f*recoil;
  rollAngle+=.44f*load-.21f*recoil;
  reach-=.145f*load;lean+=.126f*stamp-.046f*load+.142f*recoil;
  bend+=.121f*stamp+.052f*load+.114f*recoil;
  if(a->wind){
   // Offer the point before chambering the rising return, timed to
   // clear the contact pose eight ticks before Nadir strikes.
   float draw=ease(steelWind(a)-a->wind,0,14)*ease(a->wind,8,28);
   twist-=.25f*draw;handYaw-=.22f*draw;pitch+=.52f*draw;
   level+=.135f*draw;bend+=.075f*draw;lean-=.039f*draw;
  }
 }
 if(visual&&index==1&&state==PLAY&&curse&&ch!=2&&!a->atk&&!a->wind){
  // Pillars are drawn upward. Wave casters sweep the fuller out to
  // their left, then release with a downward motion before impact.
  int wave=magicType==2;
  float coil=ease(castLength-curse,0,17)*ease(curse,3,17);
  float send=ease(21-curse,0,14)*ease(curse,0,7);
  float side=(ch==3||ch==5)?-1:1;
  y+=side*((wave?-1.22f:.63f)*coil+.58f*send);
  handYaw+=side*((wave?-.62f:.41f)*coil+.23f*send);
  level+=(wave?.087f:.241f)*coil-.094f*send;
  pitch+=(wave?.092f:.77f)*coil-.423f*send;
  rollAngle+=.62f*coil;twist+=side*((wave?-.38f:.28f)*coil+.33f*send);
  lean+=.102f*send-.044f*coil;bend+=.094f*send;
 }
 if(player&&guard){
  // Catch on the strong third of the blade, braced above the forward knee.
  float k=ease((assist?20:17)-guard,0,4)*ease(guard,0,6),beat=ease((assist?19:16)-guard,2,9)*ease(guard,0,6);
  y-=1.14f*k-.24f*beat;pitch+=.49f*k+.08f*beat;level+=.23f*k-.041f*beat;
  rollAngle+=.74f*k;handYaw+=.41f*k-.105f*beat;twist+=.32f*k-.10f*beat;
  reach-=.103f*k-.047f*beat;
  if(visual&&state==PLAY){
   // Shoulder takes the load first. The tip and the palm lag, then
   // spring back into line as the forward knee takes the weight.
   float t=(assist?20:17)-guard;
   float set=ease(t,0,3)*(1-ease(t,3,8));
   float release=ease(t,8,13)*(1-ease(t,13,17));
   bend+=.081f*k+.043f*set+.013f*release;
   lean+=.066f*beat-.036f*set;
   twist+=.076f*set-.052f*release;
   rollAngle+=.097f*set-.075f*release;
   pitch+=.104f*set-.098f*release;
   handYaw-=.063f*release;
   y+=.103f*set-.174f*release;
  }else{bend=.083f*k;lean+=.061f*beat;}
 }
 if(player&&dash&&visual&&state==PLAY){
  // Direction is held in world space by the controller. Resolve it
  // in the fighter's frame, including diagonal and backward escapes.
  float t=16-dash;
  float forwardStep=dot(roll,dir(heading));
  float lateral=dot(roll,dir(heading+PI*.5f));
  float out=max(0.f,forwardStep),back=max(0.f,-forwardStep);
  float load=ease(t,0,3.8f)*(1-ease(t,3.8f,8.4f));
  float drive=ease(t,.15f,6.6f)*(1-ease(t,7.4f,14.2f));
  float brake=ease(t,8.4f,12.1f)*(1-ease(t,12.1f,16.f));
  float lag=ease(t,1.9f,8.3f)*(1-ease(t,8.3f,15.7f));
  float sweep=ease(t,.7f,5.8f)*(1-ease(t,6.9f,15.f));
  // Step across the line with the chest angled into the slip. A reverse
  // push gives ground while keeping a high point between both fighters.
  bend+=.135f*load+(.146f+.041f*out)*drive+.118f*brake;
  lean+=.049f*load+(.214f*out-.163f*back+.107f*fabsf(lateral))*drive-.053f*forwardStep*brake;
  twist+=lateral*(.36f*drive-.155f*brake)-.365f*out*sweep+.21f*back*sweep;
  handYaw+=lateral*(.14f*drive-.19f*lag)-.548f*out*sweep+.209f*back*sweep;
  // The tip trails the crossing motion; avoid a sign flip near a straight
  // forward dodge. Retraction on landing lets the wrists reset first.
  y+=(-.94f*lateral-.99f*out+.31f*back)*lag+.128f*lateral*brake;
  pitch+=.064f*load+(.35f*back-.453f*out-.18f*fabsf(lateral))*lag+.102f*brake;
  level+=.041f*load+(.137f*back-.047f*out+.078f*fabsf(lateral))*drive+.072f*brake;
  rollAngle+=(-.516f*lateral-.418f*out+.27f*back)*lag;
  reach-=.063f*load+.045f*drive+.058f*brake;
 }else if(player&&dash){
  float k=ease(16-dash,0,5)*ease(dash,0,7);
  float trailing=ease(16-dash,1,7)*ease(dash,0,5);
  float side=dot(roll,dir(heading+PI/2))>0?-1:1;
  if(visual){
   float lateral=dot(roll,dir(heading+PI/2));
   side=-lateral/sqrtf(.11f+lateral*lateral);
   float retreat=max(0.f,-dot(roll,dir(heading)));
   lean-=.247f*retreat*k;pitch+=.42f*retreat*k;
   bend+=.054f*ease(16-dash,6,10)*ease(dash,0,6);
  }
  lean+=.196f*k;bend=.217f*k;pitch-=.42f*trailing;
  reach-=.037f*k;y+=side*1.23f*trailing;handYaw+=side*.65f*k;
  twist+=side*.54f*k;level+=.063f*k;rollAngle+=side*.46f*trailing;
 }
 // Use the same loaded posture on the last tell and the first strike frame.
 if(remaining>0||(!player&&a->wind)){
  int reverse=player?combo==1:index==1&&ch==5?echoCut==1:a->type==1;
  int chop=!player&&(index==1&&ch==5?echoCut==2:a->type==2);
  float side=reverse?-1:1;
  float wind=player?ease(f,0,.21f):a->wind?ease(steelWind(a)-a->wind,0,21):1;
  float s=wind*(1-ease(f,.63f,1));
  if(visual&&index==1&&ch==0&&a->wind){
   // Harith dips his leading shoulder just before committing the chop.
   float set=ease(17-a->wind,0,10)*ease(a->wind,0,5);
   bend+=.085f*set;lean+=.092f*set;twist+=.12f*set;
   level-=.075f*set;pitch+=.15f*set;
  }
  if(player&&combo==2){
   // Pivot: counter-wind over the back foot. The lower body unwinds,
   // followed by the grip, followed by the much longer arc of the tip.
   float coil=ease(f,0,.144f)*(1-ease(f,.16f,.38f));
   float hips=ease(f,.081f,.689f),arms=ease(f,.123f,.735f);
   float steel=ease(f,.158f,.759f);
   // Saturate the rotational lead so the shoulders never run a whole
   // quadrant ahead of the grip, even at peak speed.
   float drive=4*arms*(1-arms);
   float brace=ease(f,.535f,.722f)*(1-ease(f,.76f,1));
   float brake=ease(f,.69f,.799f)*(1-ease(f,.799f,1));
   float load=ease(f,0,.163f)*(1-ease(f,.665f,1));
   twist+=hips*TAU-.51f*coil-.21f*drive+.109f*brace-.062f*brake;
   handYaw+=arms*TAU-.33f*coil+.065f*drive+.20f*brace;
   y+=steel*TAU-.16f*coil+.17f*drive+.38f*brake;
   pitch-=.384f*load-.171f*sinf(steel*TAU)+.097f*brace;
   level+=.149f*load-.085f*drive+.053f*brake;
   rollAngle+=1.255f*load+.137f*drive;
   reach+=.108f*drive-.078f*coil-.048f*brake;
   lean+=.152f*drive-.062f*coil+.113f*brace;
   bend=.084f*load+.069f*coil+.071f*brace;
   /* Once the lone target takes the early hit, withdraw the hands
      and carry the edge upward through the rest of the turn. */
   if(state==PLAY&&turnChecked&&hitMask&&alive==1){
    float draw=ease(f,.42f,.69f)*(1-ease(f,.76f,.98f));
    float gather=ease(f,.435f,.708f)*(1-ease(f,.785f,.965f));
    pitch+=1.10f*gather;reach-=.13f*draw;handYaw-=.20f*draw;
    level+=.05f*draw;rollAngle-=.52f*gather;lean-=.043f*draw;
   }
  }else if(player&&lunging()){
   // Pull the grip back at the left hip, turn the edge flat, drive off
   // the back leg. The tip stays on line until the front knee unloads.
   float coil=ease(f,0,.18f)*(1-ease(f,.19f,.39f));
   float drive=ease(f,.14f,.425f)*(1-ease(f,.53f,.86f));
   float set=ease(f,0,.21f)*(1-ease(f,.64f,1));
   float brake=ease(f,.42f,.56f)*(1-ease(f,.56f,.87f));
   twist-=.50f*coil-.24f*drive;
   handYaw-=.58f*coil+.058f*drive;
   y-=.87f*coil+.031f*drive;
   pitch-=.34f*set+.31f*coil-.084f*drive;
   level+=.096f*drive-.104f*coil;
   rollAngle-=1.26f*set;
   reach+=.18f*drive-.134f*coil;
   lean+=.239f*drive-.079f*coil;
   bend=.116f*set+.073f*brake;
  }else if(player){
   // A diagonal descending draw and a faster rising return. The lead
   // shoulder decelerates before the tip finishes crossing the target.
   float shift=reverse?-.029f:0.f;
   float hips=ease(f,.137f+shift,.529f+shift);
   float hands=ease(f,.198f+shift,.588f+shift);
   float edge=ease(f,.249f+shift,.633f+shift);
   float windup=ease(f,0,.185f+shift*.5f);
   float core=windup*(1-ease(f,.558f+shift,1));
   float grip=windup*(1-ease(f,.624f+shift,1));
   float tip=windup*(1-ease(f,.678f+shift,1));
   float weight=4*hands*(1-hands);
   float coil=windup*(1-ease(f,.171f+shift,.401f+shift));
   float carry=ease(f,.426f+shift,.608f+shift)*(1-ease(f,.684f+shift,.973f));
   float brake=ease(f,.575f+shift,.703f+shift)*(1-ease(f,.703f+shift,.902f));
   float release=ease(f,.77f,.88f)*(1-ease(f,.88f,1));
   twist+=side*(.646f*(1-2*hips)*core-.091f*carry+.053f*release);
   handYaw+=side*(.807f*(1-2*hands)*grip-.112f*carry);
   y+=side*((reverse?1.30f:1.56f)*(1-2*edge)*tip-.23f*brake+.057f*release);
   float high=reverse?-.694f:.635f,low=reverse?.448f:-.818f;
   pitch+=tip*(high+(low-high)*edge)-.082f*brake*side+.049f*release*side;
   level+=grip*(reverse?-.079f+.382f*hands:.329f-.491f*hands)+.052f*carry;
   rollAngle+=side*((reverse?.68f:.93f)*grip+.15f*weight-.088f*brake);
   reach+=.123f*weight-.092f*coil-.063f*brake;
   lean+=.182f*weight-.067f*coil+.127f*carry-.029f*release;
   bend=.065f*core+.064f*coil+.069f*carry+.022f*brake;
  }else if(index==1&&ch==4){
   // Bashir sets the point outside his right arm, then lines it up
   // under his opponent's breastplate. Both contact and render sample
   // this path. The elbow folds first on the measured withdrawal.
   float set=wind*(1-ease(f,.54f,.96f));
   float drive=ease(f,.026f,.326f)*(1-ease(f,.406f,.74f));
   float coil=wind*(1-ease(f,0,.302f));
   float point=wind*(1-ease(f,.532f,.972f));
   float brake=ease(f,.28f,.445f)*(1-ease(f,.445f,.78f));
   twist+=.48f*coil-.254f*drive-.114f*brake;
   handYaw+=.438f*coil-.042f*drive+.042f*brake;
   y+=.55f*coil-.088f*drive-.106f*brake;
   pitch-=point*.329f-.14f*coil+.041f*brake;
   level+=.19f*set+.054f*drive;
   rollAngle+=.95f*set;
   reach+=.191f*drive-.141f*coil;
   lean+=.172f*drive-.074f*coil+.094f*brake;
   bend=.079f*set+.087f*drive+.054f*brake;
  }else{
   float start=player?(reverse?.165f:.19f):.01f;
   float hips=ease(f,start-.05f,start+.365f);
   float cut=ease(f,start,start+.421f);
   float steel=ease(f,start+.029f,start+.45f);
   float drive=4*cut*(1-cut);
   float settle=ease(f,.485f,.68f)*(1-ease(f,.68f,.97f));
   float arc=chop?.42f:reverse?1.28f:1.56f;
   twist+=side*((chop?.26f:.55f)*(1-2*hips)*s-.07f*settle);
   handYaw+=side*((chop?.28f:.76f)*(1-2*cut)*s-.09f*settle);
   y+=side*(arc*(1-2*steel)*s-.16f*settle);
   float high=chop?1.02f:reverse?-.714f:.59f;
   float low=chop?-.99f:reverse?.44f:-.82f;
   pitch+=s*(high+(low-high)*steel)+.12f*settle*side;
   level+=s*(chop?.46f-.65f*cut:reverse?-.12f+.43f*cut:.31f-.48f*cut);
   rollAngle+=side*(chop?.24f:reverse?.63f:.87f)*s;
   reach+=s*(-.081f+.188f*drive);
   lean+=.168f*s*drive+.08f*settle;bend=.092f*s+.027f*settle;
  }
 }
 // Fade the measured wrist offsets out during active sword contact, with
 // an extra sample of clearance for the swept tests at the leading edge.
 if(remaining>0||(!player&&a->wind)){
  StageStroke s=stagePlay(index,f);
  float free=player?(combo==2?ease(f,.78f,.92f):
   1-ease(f,.105f,.164f)+ease(f,.666f,.805f)):ease(f,.516f,.76f);
  stageGrip(s,free,1,&handYaw,&level,&reach,&rollAngle,&pitch,&y);
 }
 // Let the wrist unwind after the cut. Keep the follow-through on
 // the previous line until the tip catches up to the recovering fist.
 if(remaining>0&&state==PLAY&&(!player||!queue)){
  if(visual){
   recoverBlade(index,f,&handYaw,&level,&reach,&y,&pitch,&rollAngle,&twist,&lean,&bend);
  }else{
   float brake=player?(combo==2?.81f:.693f):.61f;
   float r=clamp((f-brake)/(1.f-brake),0.f,1.f);
   float trail=ease(r,0,.36f)*(1-ease(r,.36f,1)),catch=ease(r,.27f,.72f)*(1-ease(r,.72f,1));
   float sign=player?(combo==1?-1.f:1.f):((index+ch)&1?-1.f:1.f);
   float load=player&&combo==2?1.24f:1.f;
   twist-=sign*.092f*trail;
   handYaw+=sign*(.11f*catch-.082f*trail);
   rollAngle+=sign*load*(.24f*trail-.085f*catch);
   pitch+=load*(.13f*catch-.18f*trail);
   y-=sign*load*(.21f*trail-.061f*catch);
   level-=.048f*trail;
   bend+=.031f*trail;
  }
 }
 // A linked combination has one moving recovery, not a sequence of
 // returns to idle. Carry the falling cut into the low return, then roll
 // the high return across the chest as the hips prepare the turning cut.
 // Keep every active sample on the contact path.
 if(visual&&player&&remaining>0&&state==PLAY){
  int exit=queue&&!lunging()&&combo<2&&f>.665f;
  int enter=continued&&combo>0&&f<(combo==2?.12f:.22f);
  if(exit||enter){
   int heavy=exit?combo==1:combo==2;
   float time=exit?(f-1.f)*duration(combo):f*duration(combo);
   float phase=ease(time,heavy?-8.5f:-8.9f,heavy?5.f:5.7f);
   float carry=exit?ease(time,heavy?-8.5f:-8.9f,-4.f):1-ease(time,.2f,heavy?5.f:5.7f);
   float drop=4.f*phase*(1.f-phase);
   float toYaw=heavy?1.39f-1.74f*phase:-1.52f+.24f*phase;
   float toPalm=heavy?.79f-1.07f*phase:-.73f-.047f*phase;
   float toPitch=heavy?.67f-.72f*phase+.16f*drop:-.57f+.146f*drop;
   float coil=heavy?.558f-1.01f*phase:-.51f-.049f*phase;
   y+=carry*(toYaw-y);
   twist+=carry*(coil-twist);
   handYaw+=carry*(toPalm-handYaw);
   pitch+=carry*(toPitch-pitch);
   level+=carry*((heavy?1.44f-.112f*phase:1.016f+.05f*phase)-level);
   rollAngle+=carry*((heavy?-.49f+1.62f*phase:-.84f+.084f*phase)-rollAngle);
   reach-=.039f*drop*carry;
   lean-=.037f*drop*carry;
  }
  // On a threatened low finish, the blade rolls around the outside
  // before crossing the body. The wrists lead the recovery, leaving a
  // usable high line for a guard cancel. If the player takes the queued
  // return instead, blend out on its entry before steel becomes active.
  if(!lunging()&&((combo==0&&queue&&f>.665f)||(combo==1&&continued&&f<.164f))){
   float threat=0,room=0;
   for(int j=1;j<=count;j++){
    Actor *b=mob+j;
    if(!b->hp||(!b->wind&&!b->atk))continue;
    float t=b->wind?b->wind:b->atk-22;
    V d=sub(b->p,a->p);
    float proximity=1-ease(dot(d,d),3.24f,5.29f);
    float urgent=proximity*(1-ease(t,10,17))*ease(t,-11,-4);
    threat=max(threat,urgent);
    // Keep the narrow guard for a flanking attack. Only open the
    // bevel when the opponent is directly in the line of the cut.
    room=max(room,urgent*ease(dot(unit(d),dir(heading)),.82f,.98f));
   }
   float t=combo?f*duration(combo):-remaining;
   // On the low follow-through, leave the point out past the elbow.
   // The support hand draws back as the blade lifts. Lead back into
   // the original line before the queued return or a late guard.
   float outside=1-ease(t,-3.5f,.94f);
   float lift=threat*ease(t,-10.07f,-1.5f-.48f*outside)*(1-ease(t,-1,4.2f));
   float wrist=threat*ease(t,-10.f,-2.5f)*(1-ease(t,-2,4.2f));
   // Gather the low edge around the outside of the forward wrist
   // so the point describes a loop before the guard comes upright.
   float sweep=threat*ease(t,-10.1f,-5.65f)*(1-ease(t,-5.65f,-1.4f));
   y-=sweep*.568f;
   handYaw+=sweep*.024f;
   pitch+=lift*(.815f+.058f*outside-pitch);
   y+=lift*(-1.035f-.430f*outside-y);
   handYaw+=wrist*(-.253f-handYaw);
   twist+=wrist*(-.174f-twist);
   level+=wrist*(1.238f-level);
   rollAngle+=wrist*(.19f-rollAngle);
   // Turn the flat outward only once the cut has cleared the target.
   // The supporting wrist follows the wrap of the hilt through guard.
   float ready=room*wrist*ease(t,-7.6f,-3.3f)*outside;
   rollAngle-=ready*.5f;
   palmFollow=room*wrist*outside*.39f;
  }
 }
 // Last fraction of the captain's preparation. Both actors work from
 // one clock. Hand the weapon back to the original swept path before
 // the release and keep evasive inputs, contact and hit timing intact.
 if(visual&&state==PLAY&&index<=1&&count&&mob[1].hp&&mob[1].wind>2){
  int left=mob[1].wind-2;
  int span=min(29,steelWind(mob+1)-2);
  if(left<span&&span>0){
   Shift3 q=pairedTake(ch,index,1.f-left/(float)span);
   float take=player?(!remaining&&!dash&&!leap&&!impact?.41f:0.f):.80f;
   twist+=take*q.turn;lean+=take*q.lean;bend+=take*q.sink;
   level+=take*q.lift;reach+=take*q.reach;handYaw+=take*q.sweep;
   rollAngle+=take*q.roll;
  }
 }
 if(player&&state==EXPLORE&&visual&&!remaining){
  // Carry the blade high and clear of the moving mechanisms.
  float lift=1-ease(len(sub(a->p,v(a->p.x<0?-3:3,0,-.5))),1.12f,2.45f);
  pitch+=.96f*lift;y+=.71f*lift;reach-=.17f*lift;
 }
 V axis=add(mul(dir(heading+y),cosf(pitch)),mul(up,sinf(pitch)));
 V across=dir(heading+y+PI/2);
 V normal=unit(cross(across,axis));
 V side=add(mul(across,cosf(rollAngle)),mul(normal,sinf(rollAngle)));
 V spine=cross(side,axis),out=dir(heading+handYaw),chest=dir(heading+twist);
 // Project the pommel onto the radial line and keep it outside the cuirass.
 float chestLevel=clamp((level-.91f-.278f*axis.y)/.61f,0.f,1.f);
 float minimum=(player?.283f:.307f)+.278f*dot(axis,out)+lean*chestLevel*dot(chest,out);
 reach=max(reach,minimum);
 // Limit the shared hilt to the intersection of both shoulder reach spheres.
 V rt=dir(heading+twist+PI/2);
 float maxReach=.79f;
 loop(h,2){
  float sign=h?1:-1;
  V wrist=gripWrist((Pose){.kind=weaponFor(index),.axis=axis,.side=side,.normal=spine,.gripRight=rt,.palmFollow=palmFollow,.gripNeck=rise(sub(mul(chest,lean),mul(out,reach)),1.52f+.025f*fabsf(sinf(a->step)*a->speed)-level)},h);
  V shoulder=add(mul(chest,lean),mul(rt,.192f*sign));
  V offset=rise(sub(wrist,shoulder),level-1.423f-.025f*fabsf(sinf(a->step)*a->speed));
  float q=dot(offset,out);
  float upper=sqrtf(max(0.f,.727f*.727f-dot(offset,offset)+q*q))-q;
  maxReach=min(maxReach,upper);
 }
 reach=max(minimum,min(reach,maxReach));
 V hand=rise(along(a->p,out,reach),level-bend);
 if(visual&&remaining>0){
  // The knees load before the edge reaches speed and absorb the stop.
  // Articulate the shoulders under the shared grip. The blade stays on
  // its authored path through contact, independent of the body offsets.
  int turning=player&&combo==2;
  float start=turning?.118f:player?.193f:.015f;
  float finish=turning?.744f:player?.605f:.46f;
  float stroke=ease(f,start,finish);
  float plant=4*stroke*(1-stroke);
  float load=ease(f,0,start+.03f)*(1-ease(f,start,.39f));
  float brake=ease(f,finish-.13f,finish+.01f)*(1-ease(f,finish+.01f,1));
  float reverse=(player?combo==1:a->type==1)?-1.f:1.f;
  float high=!player&&a->type==2;
  twist+=reverse*((turning?.032f:.062f)*load-.048f*brake);
  lean+=.044f*plant-.033f*load+.034f*high*brake;
  bend+=(player?.021f:.038f)*load+(player?.025f:.047f)*brake-.024f*plant;
  if(player&&state==PLAY){
   // Ease the braced knees back to the idle crouch without a height
   // discontinuity at either boundary of an attack.
   float relax=1-ease(f,0,.15f)+ease(f,.82f,1);
   bend+=relax*(.032f+.019f*a->speed);
   if(continued)bend+=.042f*(1-ease(f,0,.16f));
   if(combo<2&&queue)bend+=.042f*ease(f,.69f,.99f);
  }
 }
 return (Pose){hand,axis,side,spine,twist,bend,lean,weaponFor(index),dir(heading+twist+PI/2),zero,palmFollow};
}
// A parry or dash can cancel an attack at any angle. Retain the old
// hilt in character-relative polar coordinates for the first few frames.
// Interpolate yaw along the short arc so the handle cannot pass through
// the chest. Never filter contact samples, trail queries or the finale.
static Pose bladeTransition(Pose target){
 static int lastFrame=-1,wasAttack,wasGuard,wasDash,blendTicks;
 static float priorHeading;
 static Pose prior,source;
 if(lastFrame==frame){Pose same=prior;same.hand=add(hero.p,same.hand);return same;}
 if(lastFrame!=frame-1||age<3)blendTicks=0;
 else{
  int cancel=(guard&&!wasGuard&&wasAttack)||(dash&&!wasDash&&(wasGuard||wasAttack));
  int lateLink=hero.atk==duration(combo)&&continued&&!wasAttack;
  if(cancel||lateLink){
   source=prior;source.torso+=wrap(priorHeading-hero.ang);blendTicks=3;
  }
 }
 if(blendTicks>0){
  float w=smooth((4-blendTicks)*.25f);
  blendTicks--;
  V a=source.hand,b=sub(target.hand,hero.p);
  float spin=wrap(yaw(b)-yaw(a)),angle=yaw(a)+w*spin;
  float radius=hypotf(a.x,a.z)*(1-w)+hypotf(b.x,b.z)*w;
  target.hand=rise(along(hero.p,dir(angle),radius),a.y*(1-w)+b.y*w);
  float az=yaw(source.axis)+w*wrap(yaw(target.axis)-yaw(source.axis));
  float el=asinf(clamp(source.axis.y,-1.f,1.f))*(1-w)+asinf(clamp(target.axis.y,-1.f,1.f))*w;
  float ra=atan2f(source.side.y,source.normal.y),rb=atan2f(target.side.y,target.normal.y);
  float rollRad=ra+w*wrap(rb-ra);
  target.axis=rise(mul(dir(az),cosf(el)),sinf(el));
  V rightAxis=dir(az+PI*.5f);
  target.side=add(mul(rightAxis,cosf(rollRad)),mul(cross(rightAxis,target.axis),sinf(rollRad)));
  target.normal=cross(target.side,target.axis);
  target.palmFollow=source.palmFollow+w*(target.palmFollow-source.palmFollow);
  target.torso=source.torso+w*wrap(target.torso-source.torso);
  target.lean=source.lean*(1-w)+target.lean*w;
  target.bend=source.bend*(1-w)+target.bend*w;
 }
 // A landed cut compresses the elbows against the stationary hilt.
 // React once per newly struck body, then damp out through the knees.
 // Only the rendered shoulder and knee channels are modified here:
 // neither contact nor the wrist frame can diverge during hit stop.
 static int seenMask,reactionTick=-99,handedness;
 if(lastFrame!=frame-1||age<3||!hero.atk||hero.atk==duration(combo)){
  seenMask=0;reactionTick=-99;
 }
 if(hero.atk&&hitMask!=seenMask){
  seenMask=hitMask;
  if(hitMask){reactionTick=frame;handedness=combo==0?1:-1;}
 }
 int elapsed=frame-reactionTick;
 if(hero.atk&&elapsed>=0&&elapsed<11){
  float shock=ease(elapsed+1,0,2)*(1-ease(elapsed,2,6));
  float repay=ease(elapsed,3,6)*(1-ease(elapsed,6,11));
  float recoil=(shock-.36f*repay)*(combo==2?1.19f:1.f)*ease(hero.atk,0,4);
  target.torso+=handedness*.062f*recoil;
  target.lean-=.041f*recoil;
  target.bend+=.031f*shock;
  // Let the contacts decelerate the edge before the second cut.
  // Keep the hand away from the body and carry the steel outside
  // the shoulder during impact compression.
  if(combo==0&&!dash&&elapsed>0&&hero.atk>6){
   float t=ease(elapsed,0,3.5f)*(1-ease(elapsed,3.5f,9.f))*ease(hero.atk,6,11);
   V forward=dir(hero.ang),tangent=dir(hero.ang+PI*.5f);
   target.hand=rise(along(along(target.hand,forward,t*-.105f),tangent,t*-.02f),t*.082f);
   // Lift off a falling escort and pull back toward the front shoulder.
   // A flat exit would meet the falling body a second time, sending the
   // tip around to the other side of the collision volume in one tick.
   float peel=0;
   if(ch==2){
    for(int id=2;id<=count;id++)if((hitMask&(1<<(id-1)))&&mob[id].fall)peel=t;
   }
   if(peel)target.hand=along(target.hand,forward,-.06f*peel);
   V next=unit(rise(along(target.axis,tangent,t*-.16f+.12f*peel),t*.28f+.25f*peel));
   target.side=unit(along(target.side,next,-dot(next,target.side)));
   target.axis=next;
   target.normal=cross(target.side,target.axis);
  }
 }
 prior=target;prior.hand=sub(target.hand,hero.p);priorHeading=hero.ang;
 wasAttack=hero.atk;wasGuard=guard;wasDash=dash;lastFrame=frame;
 return target;
}
Pose pose(int index,int remaining){
 float sample=remaining;
 if(!index&&remaining>0&&state==STUDY){
  // The study clock advances once every three frames. Sample between the
  // authored poses on all three, including the windup and return to guard.
  sample+=((2-frame%3)/3.f);
 }else if(!index&&state==FINALE&&hero.atk){
  float rem=hero.atk*(1-ease(age,0,46));
  if(remaining==(int)(rem+.5f))sample=rem;
 }
 Pose outPose=bladeSample(index,sample,1);
 if(!index&&state==PLAY&&remaining==hero.atk)return bladeTransition(outPose);
 return outPose;
}
V bladePoint(Pose p,float t){
 return along(along(p.hand,p.axis,.143f+steels[p.kind].length*t),p.normal,steels[p.kind].curve*t*t);}
// Test a curved blade as two segments against a vertical torso volume. Clip the
// segment to torso height first, so a glancing overhead pass cannot hit empty air.
static int clipsBody(V x,V y,V body,V*hit){
 V d=sub(y,x);float low=.33f+body.y,high=1.925f+body.y;
 if((x.y<low&&y.y<low)||(x.y>high&&y.y>high))return 0;
 float first=0,last=1;
 if(x.y<low)first=(low-x.y)/d.y;
 else if(x.y>high)first=(high-x.y)/d.y;
 if(y.y<low)last=(low-x.y)/d.y;
 else if(y.y>high)last=(high-x.y)/d.y;
 float s=((body.x-x.x)*d.x+(body.z-x.z)*d.z)/(d.x*d.x+d.z*d.z+.000001f);
 V h=along(x,d,clamp(s,first,last)),r=sub(h,body);
 float radius=.35f-.115f*ease(r.y,1.51f,1.83f);
 if(r.x*r.x+r.z*r.z>radius*radius)return 0;
 *hit=h;return 1;
}
// Last fixed-tick poses, including both actors' movement and jump height.
// Warp displacements are discontinuities, not cuts through the intervening space.
static Pose priorEdge[N+1];
static V priorRoot[N+1];
static int priorTick=-1;
static void rememberMotion(void){
 priorTick=frame;
 loop(i,count+1){
  priorRoot[i]=rise(mob[i].p,i?0:altitude);
  if(mob[i].atk){
   priorEdge[i]=bladeSample(i,mob[i].atk,0);
   if(!i)priorEdge[i].hand=rise(priorEdge[i].hand,altitude);
  }
 }
}
int contact(int i,int j,V*hit){
 Actor*a=&mob[i],*b=&mob[j];
 float f=i?(22-a->atk)/22.f:swingTime();
 // No damage during draw or return to stance.
 if(!i&&lunging()&&(f<.30f||f>.55f))return 0;
 if(i?(f<.06f||f>.51f):combo==2?(f<.12f||f>.78f):(f<.22f||f>.665f))return 0;
 if(len(sub(a->p,b->p))>2.89f)return 0;
 Pose q=bladeSample(i,a->atk,0);
 if(!i)q.hand=rise(q.hand,altitude);
 V root=rise(a->p,i?0:altitude),now=rise(b->p,j?0:altitude);
 int live=priorTick==frame&&len(sub(priorRoot[i],root))<.72f&&len(sub(priorRoot[j],now))<.72f;
 Pose p=live?priorEdge[i]:q;
 V oldBody=live?priorRoot[j]:now;
 V x0=bladePoint(p,0),x1=bladePoint(q,0),m0=bladePoint(p,.5f),m1=bladePoint(q,.5f),y0=bladePoint(p,1),y1=bladePoint(q,1);
 loop(k,5){
  float t=k*.25f;V m=between(m0,m1,t),body=between(oldBody,now,t);
  if(clipsBody(between(x0,x1,t),m,body,hit)||clipsBody(m,between(y0,y1,t),body,hit))return 1;
 }
 return 0;
}
