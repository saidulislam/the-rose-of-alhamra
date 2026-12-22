#include "hair.h"
static _Thread_local V lastHeadF,lastHeadR;
// Contours sampled at forehead, brow, orbit, nose, upper lip and jaw.
// Build a continuous skull with a separate profile for the prince and Layla.
typedef struct {float y,w,front,back,nose;} Contour;
static const Contour profiles[2][20]={
{{-18,2,0,0,0},{-8,66,57,68,0},{10,101,82,105,0},{32,111,96,117,0},{57,108,99,123,0},{83,100,99,122,0},{99,96,100,118,2},{110,94,96,116,6},{119,93,94,113,10},{134,93,98,110,14},{151,92,99,105,19},{169,89,99,97,24},{178,87,99,93,22},{186,85,100,90,8},{197,83,104,86,1},{209,80,103,78,0},{223,75,101,64,0},{238,66,102,41,0},{256,41,98,-13,0},{263,3,69,-66,0}},
{{-15,2,0,0,0},{-7,62,55,62,0},{10,91,77,90,0},{32,108,87,109,0},{65,109,93,119,0},{88,101,96,118,0},{110,95,97,114,2},{121,92,94,110,5},{133,91,92,108,9},{145,88,95,106,12},{163,84,98,99,18},{179,81,98,95,19},{186,79,98,93,17},{195,76,99,90,5},{210,72,100,84,0},{222,68,100,71,0},{233,61,98,59,0},{249,48,96,28,0},{260,30,92,-29,0},{266,2,76,-73,0}}};
// Catmull-Rom between the measured silhouettes. Use a denser set of
// rings around the eyelids, alar cartilage and lip line for portraits.
static float skullCurve(float a,float b,float c,float d,float t){
 return b+.5f*t*((c-a)+t*((2*a-5*b+4*c-d)+t*(3*(b-c)+d-a)));
}
static Contour skullSection(const Contour *p,int j,float t){
 Contour a=p[max(0,j-1)],b=p[j],c=p[min(19,j+1)],d=p[min(19,j+2)];
 #define SECTION(m) skullCurve(a.m,b.m,c.m,d.m,t)
 return (Contour){SECTION(y),SECTION(w),SECTION(front),SECTION(back),SECTION(nose)};
 #undef SECTION
}
#include "acting.h"
#include "matar_faces.h"
#include "sahar_faces.h"
typedef struct {float knit,blink,squint,smile,drop,gazeX,gazeY,round,stretch,seal,raise,uneven,wide;Inflection inflect;} FacePose;
#include "facefit.h"
#include "reunionacting.h"
#include "auricle.h"
// The two close-ups in eastShot are singles. Carry both world-space
// hair followers through the cut without building the unseen costume.
// Render normally for the shoulder-to-shoulder shot and any other state.
static int unseenRoyal(int girl){
 return state==FREE && ch==6 && (girl ? age>=114&&age<251 : age>=251&&age<339);
}
// A catch cancels the opponent's attack timer. Keep looking at that
// opponent through the bind, and at the intended target of a riposte.
// In a lull prefer a close, visible opponent to an empty centre line.
static int watchedOpponent(V f,int threat){
 int pair=riposteId?riposteId:guard?catchId:answerTicks?answerId:0;
 if(pair&&mob[pair].hp)return pair;
 if(threat)return threat;
 int best=0;
 float score=0;
 for(int j=1;j<=count;j++){
  if(!mob[j].hp||heldBack(j))continue;
  V to=sub(mob[j].p,hero.p);
  float front=dot(f,to);
  if(front<=0)continue;
  float weight=front/(.84f+dot(to,to));
  if(weight>score){score=weight;best=j;}
 }
 return best;
}
// An escort has one packed face and no alternate hair pass in PLAY.
static _Thread_local Vertex *escortFace;
static int receiveFace(int id);
static void laylaThroat(Cranial q);
static void headModel(V h,V f,V r,int girl,int id,V collar){
 int foe=id>0,chief=id==1&&state!=LESSON;
 int slender=chief&&(ch==1||ch==3);
 float length=chief?((float[]){.976f,1.f,1.013f,.99f,.975f,1.01f,1.006f})[ch]:1;
 int atlas=6;
 // Nadir owns cell 2. An older, grey-bearded guard takes the
 // alternate escort slot in his district, never his own double.
 int escortCell=id%2?0:(ch==2?4:2);
 int cell=foe?(chief?ch:state==LESSON?6:escortCell):7+girl;
  // Pupil midpoint, spacing, lip seam and chin within 300-pixel cells.
  // Rescale the entire atlas into the shader's 78-unit eye baseline.
  static const float registration[9][5]={
   {154.11f,82.75f,102.16f,194,269},{152.52f,94,103.27f,206,268},{159.23f,88.74f,98.75f,204,275},
   {160.34f,92.52f,100.06f,205,268},{156.48f,81.86f,102.34f,189,281},{155.27f,83.08f,101.71f,199,265},
   {159.11f,92.62f,100.43f,211,283},{153.84f,90.21f,103.21f,207,283},{154.78f,104.37f,102.62f,217,282}};
  const float *landmark=registration[cell];
  float ratio=78.f/landmark[2];
 float size=900*ratio;
 float mx=(300*(cell%3)+landmark[0])*ratio,my=(300*(cell/3)+landmark[1])*ratio;
 float mouth=(landmark[3]-landmark[1])*ratio;
 // Unequal pauses, with a quick second blink in one cycle.
 int period=198+cell*5+id*7;
 int cycle=(frame+id*57+girl*27+cell*13)%(period*3);
 int beat=cycle%period;
 int phase=beat-(cycle<period?0:cycle<2*period?39:-19);
 float blink=ease(phase,36,40)*(1-ease(phase,41,48));
 if(cycle>=2*period)blink=max(blink,.91f*pulse(phase,54,58,66));
 float follow=attention-posture;
 float stress=foe?(mob[id].hurt||mob[id].wind||mob[id].atk?1:.15):girl?(state==FREE?0:1):hero.hurt||hero.atk||guard?1:.1f;
 Inflection acting={0};
 float studyDrop=0,effortJaw=-1;
 float smile=0,liftBrow=0,bias=0,widen=0;
 float glanceX=0,glanceY=0,roll=0;
 int threat=state==PLAY&&!girl&&!foe?threatId():0;
 int watch=state==PLAY&&!girl&&!foe?watchedOpponent(f,threat):0;
 float steelLook=0;
 if(state==FREE){
  float t=age,row[CHANNELS];
  reunionLine(girl,t,row);
  NeckCue cue=reunionNeck(girl,t);
  // Two visual clues, his raised fingers and her hand over her heart.
  // The chin settles on each clue before the eyes return to the partner.
  if(girl){
   float heart=heldBeat(t,228,258,266,299);
   cue.pitch-=.146f*heart;
   cue.turn+=.072f*heart;
   cue.cant+=.048f*heart-.059f*heldBeat(t,274,305,330,379);
  }else{
   float fingers=heldBeat(t,110,137,146,179);
   cue.pitch-=.142f*fingers;
   cue.turn-=.073f*fingers;
   cue.cant+=.051f*fingers-.048f*heldBeat(t,162,204,239,286);
  }
  roll=cue.cant;smile=row[SMILE];bias=row[UNEVEN];
  stress=row[KNIT];liftBrow=row[RAISE];widen=row[WIDE];
  acting=(Inflection){row[INNER],row[PRESS],row[LEAD],row[CHEEK],row[BREATH]};
  // Gaze changes in three to six ticks. Do not interpolate eyes at
  // the slower rate of the head. Lids follow the descending iris.
  if(girl){
   blink=max(heldBeat(t,38,42,45,53),pulse(t,151,155,162));
   blink=max(blink,.32f*heldBeat(t,246,252,262,268));
   blink=max(blink,max(heldBeat(t,310,315,317,325),pulse(t,392,396,402)));
   float warmth=heldBeat(t,283,297,303,312);
   // Her focus returns before the chin comes up. One brow stays
   // lifted through the question, then settles into the smile.
   float recognize=heldBeat(t,267,274,281,294);
   float relief=heldBeat(t,312,319,326,338);
   liftBrow+=.32f*recognize;
   bias+=.29f*recognize-.23f*relief;
   acting.inner+=.36f*recognize;
   widen+=.41f*recognize;
   acting.cheek+=.19f*relief;
   widen+=.28f*warmth-.11f*heldBeat(t,273,279,285,291);
   liftBrow+=.16f*warmth;
   // A breath in the silence. The tension leaves the lower lids
   // before the mouth relaxes. Let the smile reach one side first.
   float catchIn=pulse(t,158,182,211),relax=heldBeat(t,207,235,247,273);
   acting.inner+=.38f*catchIn;widen+=.21f*catchIn;
   glanceY+=.86f*pulse(t,195,205,224);
   acting.side-=.29f*relax;acting.cheek+=.46f*relax;
   smile+=.17f*relax;liftBrow-=.21f*relax;
   float hand=heldBeat(t,244,248,270,275);
   // Stay on Zayd through the words. Transfer attention to the city
   // just before her shoulders follow, without glancing back mid-turn.
   float city=heldBeat(t,379,387,402,424);
   glanceX=2.4f*pulse(t,23,27,64)+2.4f*heldBeat(t,65,70,80,86)
             -3.1f*hand-2.3f*city;
   glanceY+=1.4f*(1-ease(t,64,94))+4.5f*hand-.85f*city;
  }else{
   blink=max(pulse(t,85,89,97),heldBeat(t,147,151,153,160));
   blink=max(blink,max(pulse(t,262,266,273),pulse(t,378,382,389)));
   blink=max(blink,.34f*pulse(t,193,199,208));
   float count=heldBeat(t,114,119,148,153);
   float meet=heldBeat(t,151,157,174,181);
   // The brow holds after his eyes come up. Drop the outside
   // corner in relief before the cheek comes up on "alive".
   float understand=heldBeat(t,209,217,226,242);
   acting.inner+=.34f*meet+.43f*understand;
   liftBrow+=.18f*meet-.19f*understand;
   bias-=.26f*understand;
   widen+=.31f*understand;
   // Give the last word time to settle. Keep the eyes available to
   // her through the nod. A small, closed smile precedes the exhale.
   float shared=heldBeat(t,346,355,370,381);
   float lift=heldBeat(t,353,361,372,380);
   widen+=.80f*lift;
   smile+=.082f*shared-.248f*lift;
   acting.cheek*=1-.27f*lift;
   acting.side*=1-.54f*shared;
   bias*=1-.4f*shared;
   glanceX=-1.4f*pulse(t,15,18,89)+3.6f*count-.44f*meet;
   glanceY=4.05f*count-.15f*meet;
  }
  // The shared shot lets us see both reactions at once. She waits
  // for his nod before answering with her cheek, then watches the
  // lights. Hold both mouth seals on their recorded cues.
  if(girl){
   float question=heldBeat(t,337,350,359,368);
   float answer=pulse(t,363,376,393);
   glanceX-=.85f*question;
   bias-=.35f*question;liftBrow+=.29f*question;
   acting.inner+=.27f*question;acting.cheek+=.21f*answer;
  }else{
   float listen=heldBeat(t,328,341,350,365);
   float reply=pulse(t,353,365,379);
   glanceY+=.64f*listen;acting.inner+=.32f*listen;
   bias+=.24f*listen;
   acting.side+=.22f*reply;
  }
  f=unit(along(rise(f,cue.pitch),r,cue.turn));r=unit(cross(f,up));
 }
 if(state==TRUCE){
  // Follow the blade up, blink on recognizing the second note, then
  // lift the gaze before the chin. Each man returns the other's bow.
  float t=age;
  float move=foe?pulse(t,176,217,260):pulse(t,246,271,311);
  float doubt=heldBeat(t,50,74,88,108);
  float accept=ease(t,97,147);
  float know=pulse(t,88,116,159);
  float regard=heldBeat(t,134,146,158,181);
  blink=foe?max(pulse(t,89,94,102),pulse(t,216,222,230)):
    max(pulse(t,51,56,62),pulse(t,260,265,273));
  stress=.52f*(1-accept);widen=.62f*doubt+.74f*know-.24f*accept;
  glanceY=-1.84f*heldBeat(t,13,21,60,70)+3.27f*heldBeat(t,63,73,85,94)
         -.56f*know+.66f*move;
  glanceX=(foe?1.f:-1.f)*(.84f*doubt-1.12f*regard);
  acting.inner=.72f*doubt+.88f*know;acting.pressure=.3f*accept;
  liftBrow=.47f*doubt+1.17f*know;bias=.79f*doubt-.67f*know;
  smile=.26f*accept;
  // The two notes draw his eyes before he commits to the reply.
  // Keep the masked man's response in the brow, then ease it off.
  effortJaw=0;
  if(foe){
   // He checks the crossed blades on "two taps", recognizes the
   // signal and commits to Zayd. The eyelid follows the iris down.
   float steel=heldBeat(t,116,120,130,134);
   float verify=heldBeat(t,119,124,131,137);
   glanceY+=3.27f*steel-.88f*pulse(t,133,141,158);
   glanceX-=2.56f*steel;
   widen-=.31f*verify+.32f*doubt;
   blink=max(blink,.12f*verify);
   bias+=.18f*pulse(t,133,138,147);
   liftBrow*=.65f;acting.inner*=.55f;
   stress+=.32f*heldBeat(t,138,151,170,186);
   widen+=.27f*pulse(t,99,106,123);
  }else{
   // Listen. Layla is alive. Leave space between the two thoughts.
   effortJaw=.28f*pulse(t,9,16,22)+.16f*pulse(t,21,27,34)
      +.36f*pulse(t,39,48,55)+.25f*pulse(t,52,58,64)
      +.14f*pulse(t,63,66,71)+.38f*pulse(t,72,82,93);
  }
  // One dip during the recognition, then a separate bow. The previous
  // head loop traced the same downward path as the torso twice.
  float pitch=.032f*pulse(t,18,48,72)-.088f*doubt-.133f*move;
  float turn=foe?.102f*doubt-.028f*accept:0.f;
  if(foe){
   // His eyes alone check the blades while his head settles.
   pitch+=.014f*know;
  }else{
   float thanks=heldBeat(t,248,281,304,333);
   glanceY-=.93f*ease(t,275,302);
   // Acknowledge the offered way out with the eyes first, then
   // the head, and return to Khalid before the cut.
   float stair=heldBeat(t,295,301,311,320);
   float follow=pulse(t,299,311,332);
   glanceX+=2.85f*stair;
   glanceY-=1.22f*stair;
   turn-=.064f*follow;
   pitch+=.031f*follow;
   bias-=.27f*follow;
   widen+=.37f*pulse(t,295,302,314);
   blink=max(blink,.17f*pulse(t,308,311,318));
   acting.inner+=.34f*thanks;smile+=.21f*thanks;
   glanceY+=2.48f*heldBeat(t,243,258,272,286);
   widen+=.38f*pulse(t,277,292,322);
   roll-=.061f*thanks;
   liftBrow+=.32f*thanks;pitch+=.045f*ease(t,282,320);
  }
  f=unit(along(rise(f,pitch),r,turn));r=unit(cross(f,up));
  if(foe)r=unit(along(r,cross(r,f),.041f*doubt));
 }
 if(state==PLAY&&!girl){
  // Compression during preparation gives way to an exhale through
  // contact. Derive these curves from the action timers, never draws.
  Actor *a=mob+id;
  float wind=foe&&a->wind?ease(steelWind(a)-a->wind,0,13):0;
  float strike=a->atk?(foe?(22-a->atk)/22.f:swingTime()):0;
  float ready=wind+(foe&&a->atk?1-ease(strike,0,.38f):0);
  float attack=pulse(strike,0,.37f,1),exhale=pulse(strike,.17f,.56f,1);
  float block=foe?0:pulse(guard,0,11,19);
  float pain=foe?pulse(24-balance[id].ticks,0,4,16):pulse(17-hero.hurt,-1,4,17);
  stress=.17f+.45f*ready+.76f*attack+.58f*block+.35f*pain;
  bias=(cell%2?1:-1)*(.4f*ready-.31f*attack+.46f*pain);
  smile=-.32f*attack-.48f*pain;
  widen=.33f*ready+.25f*block;
  // Don't spend a spontaneous blink on the instant of contact.
  float alert=ready+attack+block;
  if(!foe&&threat){
   Actor *danger=mob+threat;
   float prepare=danger->wind?steelWind(danger)-danger->wind:100;
   float spot=pulse(prepare,0,6,19);
   float read=danger->wind?ease(prepare,0,9):ease(danger->atk,10,16);
   alert+=read;
   widen+=.82f*spot;
   liftBrow+=.48f*spot;
   stress+=.25f*read;
   // Look from the raised hand back to the face before release.
   glanceY+=1.86f*heldBeat(prepare,1,4,10,15);
  }
  blink*=1-ease(alert,.06f,.82f);
  blink=max(blink,.98f*pain);
  // Track the threat with the eyes, then tuck the chin on contact.
  // A hit interrupts that motion and briefly lifts the face.
  float duck=.041f*ready+.077f*attack+.071f*block;
  float brace=ready+block+attack;
  if(id<=1){
   // The defender shelters under the brow and recoils off the
   // centre line. Recover focus while the blade is still returning.
   float cover=clamp(ready+block,0,1)*(1-pain);
   float collect=pulse(strike,.46f,.69f,.98f)*(1-pain);
   duck+=.033f*cover-.022f*collect;
   static const float evasion[7]={.04f,-.071f,.069f,-.089f,.035f,.083f,-.059f};
   float check=foe?evasion[ch]:-.084f;
   f=unit(along(f,r,check*(.60f*cover-.2f*collect)+.68f*check*pain));
   glanceY-=.67f*cover;
   bias+=(foe?-.4f:.35f)*cover;
   smile-=.23f*cover;
  }
  float recover=pulse(strike,.54f,.79f,1.f);
  f=unit(rise(f,.062f*pain-.88f*duck+.012f*recover));r=unit(cross(f,up));
  glanceY+=-.87f*brace+.72f*recover;
  widen+=.25f*recover;
  bias+=.21f*recover;
  roll=(cell%2?1:-1)*(.047f*pain-.022f*attack);
  liftBrow+=.43f*pain+.17f*ready-.22f*attack;
  effortJaw=.015f+.43f*exhale+.36f*pain;
  acting=(Inflection){.34f*pain-.28f*attack,.8f*ready+.72f*block,
    bias,.23f*pain,exhale};
  // A short lid reflex precedes the grimace. The struck side stays
  // gathered until the eyes find the opponent again.
  if(pain>0){
   float t=foe?24-balance[id].ticks:17-hero.hurt;
   float side=balance[id].twist;
   float flinch=heldBeat(t,-1,2,5,11);
   float catchBreath=pulse(t,5,11,17);
   blink=max(blink,flinch);
   acting.cheek+=.73f*pain;
   acting.side+=.61f*side*pain;
   bias+=.46f*side*catchBreath;
   widen+=.76f*catchBreath;
   liftBrow+=.42f*catchBreath;
   effortJaw+=.16f*catchBreath;
  }
  if(lockedSteel.id&&(!foe||id==lockedSteel.id)){
   float t=frame-lockedSteel.begin;
   // The defender holds the line. His opponent checks the bind,
   // opens in surprise, then sets the jaw before regaining guard.
   float lock=heldBeat(t,-1,1,5,14);
   float check=heldBeat(t,3,8,12,21)*(1-pain);
   steelLook=foe?heldBeat(t,0,3,9,14):heldBeat(t,0,2,5,9);
   if(foe){
    float gather=pulse(t,12,23,38)*(1-pain);
    liftBrow+=.85f*check;
    widen+=1.13f*check;
    bias+=lockedSteel.side*.53f*check;
    acting.inner+=.64f*check;
    effortJaw+=.41f*check;
    stress+=.41f*lock+.62f*gather;
    acting.pressure+=.81f*gather;
    smile-=.31f*gather;
   }else{
    stress+=.78f*lock;
    acting.pressure+=.91f*lock;
    acting.cheek+=.48f*lock;
    bias-=.38f*lockedSteel.side*check;
    widen+=.45f*check;
   }
   if(!pain)blink*=1-clamp(lock+check,0,1);
  }
 }
 if(state==PLAY&&!girl&&id>=0&&id<=count){
  Ground *g=ground+id;
  // Look down before the blade is lowered. Find the attacker again
  // as the supporting palm takes weight. Close the eyelids on contact.
  float impactBeat=pulse(g->time,24,30,37);
  float aware=ease(g->time,32,43)*(1-ease(g->rising,10,27));
  float work=pulse(g->rising,0,9,26);
  float low=g->low&&mob[id].atk?pulse(mob[id].atk,0,foe?12:14,foe?23:28):0;
  float lookDown=g->low?low:g->target&&mob[id].wind?.52f*ease(steelWind(mob+id)-mob[id].wind,0,11):0;
  // The eye moves first. Different opponents concede the line,
  // search for an opening or stay on the prince through the exchange.
  if(chief&&lockedSteel.ready&&id==lockedSteel.id){
   static const float reactions[7][4]={
    {-.3f,.82f,.2f,1},{.74f,.36f,.62f,2},{-.5f,.15f,.94f,3},
    {.31f,.81f,.41f,1},{-.73f,.92f,.57f,4},{.6f,.52f,.15f,0},{-.4f,.47f,.82f,2}};
   const float *r=reactions[ch];float t=frame-lockedSteel.begin;
   float load=pulse(t,0,4+r[3],15),release=pulse(t,7,14+r[3],30);
   bias+=r[0]*load;acting.cheek+=r[1]*load;
   acting.pressure+=r[1]*load*.6f;acting.inner+=r[2]*release;
   glanceX+=r[0]*pulse(t,1,5,11);effortJaw+=.19f*r[2]*release;
   liftBrow+=r[2]*.45f*release;roll+=r[0]*.053f*load;
  }
  float shock=lockedSteel.ready&&(!id||id==lockedSteel.id)?pulse(frame-lockedSteel.begin,0,3,10):0;
  blink=max(blink,max(impactBeat,shock*(foe?.77f:.39f)));
  if(!g->dead){
   acting.pressure+=.72f*work+.45f*lookDown;
   acting.cheek+=.42f*impactBeat+.42f*work+.32f*shock;
   acting.inner+=.32f*aware;
   widen+=.49f*aware;
   effortJaw+=.33f*pulse(g->time,26,35,49);
   liftBrow+=.31f*aware-.24f*work;
   glanceY+=.77f*lookDown;
   f=unit(rise(f,-.246f*lookDown-.175f*aware-.116f*work));
   r=unit(cross(f,up));
  }else{
   float rest=ease(g->time,12,40);
   effortJaw*=1-rest;stress*=1-rest;
   acting.pressure*=1-rest;acting.cheek*=1-rest;
  }
 }
 if(state==PLAY&&chief&&curse){
  // Each spell starts with a different intention. Ease the look out
  // before release so a hit can still interrupt it.
  static const float cast[7][4]={
   // pitch, cant, raised brow, mouth corner
   {-.076f,-.087f,-.24f,-.47f},{.103f,.106f,.56f,.49f},
   {-.125f,.042f,.31f,-.27f},{.057f,-.124f,.27f,.25f},
   {-.062f,.036f,-.33f,-.42f},{.083f,.105f,.61f,-.23f},
   {.129f,-.064f,.21f,.17f}};
  const float *intent=cast[ch];
  float t=castLength-curse,focus=ease(t,0,19)*ease(curse,0,10);
  float aim=heldBeat(t,1,5,13,20),release=pulse(curse,0,7,18);
  f=unit(rise(f,intent[0]*focus-.074f*release));r=unit(cross(f,up));
  roll+=intent[1]*focus;
  liftBrow+=intent[2]*focus;
  bias+=3.9f*intent[1]*focus;
  stress+=(.78f-stress)*focus;smile+=(intent[3]-smile)*focus;
  glanceY+=1.91f*aim;
  acting.pressure+=.59f*focus;
  acting.breath+=.66f*release;
  effortJaw+=.39f*release;
 }
 if(state==FINALE){
  float t=age-cuts[cut].hit;
  float exert=pulse(t,-23,-5,18);
  stress=(foe?.79f:.41f)+.49f*exert;
  smile=-(foe?.64f:.36f)*exert;
  // Never lose the opening to an idle blink. Let the closure land
  // on the actor's own response cue, identically on every replay.
  if(cut<7)blink=0;
  if(!foe)blink=max(blink,.6f*pulse(t,7,10,14));
  float lock=pulse(age,firstBind()-6,firstBind()+1,firstBind()+10);
  if(cut==3||cut==6)lock+=pulse(age,35,42,51);
  if(cut==6)lock+=pulse(age,57,64,72);
  V aimAt=between(rise(cuePosition(!foe,age),1.48),meetAt(age),lock);
  float nod=clamp((aimAt.y-h.y)*.26f,-.16f,.13f);
  float brace=lock*.073f+exert*.038f;
  float reaction=foe?defeatNod(t):-.08f*ease(t,6,32);
  if(cut==5&&!foe){
   // Follow the rival's knees with the eyes before the chin settles.
   glanceY+=2.53f*ease(t,24,43)-.64f*ease(t,60,83);
   reaction-=.177f*ease(t,33,59)+.045f*pulse(t,63,76,93);
   roll-=.08f*ease(t,48,77);
  }
  f=unit(rise(f,.62f*nod-.68f*brace+reaction));r=unit(cross(f,up));
  stress+=lock*.24f;
  float shock=pulse(t,-3,5,22),release=ease(t,15,51);
  acting=(Inflection){foe?.79f*shock:-.27f*exert,.69f*lock,
    (foe?-.49f:.39f)*exert,.29f*shock,exert};
  effortJaw=.09f+.34f*exert+(foe?.54f*shock+.15f*release:.23f*shock);
  // The winner watches the fall, swallows, then releases the
  // lower face. A short eye closure lands after the blade clears.
  if(!foe){
   float swallow=heldBeat(t,13,22,29,45);
   acting.pressure+=.86f*swallow;
   acting.inner+=.64f*pulse(t,16,32,53);
   effortJaw*=1-.9f*swallow;
   effortJaw+=.18f*pulse(t,30,46,66);
   blink=max(blink,heldBeat(t,21,25,27,35));
  }
  if(foe)blink=max(blink,ease(t,0,10));
  liftBrow=foe?.5f*pulse(t,-8,0,11):0;
  bias=.39f*exert*(foe?-1:1);
  widen=.45f*pulse(t,-13,-6,1);
  if(foe)blink=max(blink,.57f*lock);
  if(!foe&&t>30)stress-=.36f*ease(t,30,63);
  if(cut<7){
   DuelLook beat=duelLook(foe,age);
   f=unit(along(rise(f,.49f*beat.pitch),r,.54f*beat.turn));r=unit(cross(f,up));
   roll+=.53f*beat.tilt;
   glanceY+=beat.eyes;
   blink=max(blink,beat.blink);
   effortJaw=clamp(effortJaw*(1-.88f*beat.brace)+beat.air,0,.86f);
   stress=clamp(stress-.73f*beat.alarm+.15f*beat.grit,0,1.18f);
   liftBrow+=.78f*beat.alarm;
   widen+=.69f*beat.alarm;
   acting.inner+=.33f*beat.alarm;
   acting.pressure=clamp(acting.pressure+.8f*beat.brace,0,1);
   acting.cheek+=.59f*beat.grit;
   acting.side+=(foe?.31f:-.27f)*beat.grit;
  }
 }
 if(state==STUDY){
  acting=portraitBeat(cell);
  float shift=.020f*sinf(frame*.021f+id)+(girl?-.023f:.025f)*settleHands;
  f=unit(rise(f,shift));r=unit(cross(f,up));
  // A different response to the viewer for each member of the cast.
  // Brow tension, mouth corner lift and jaw opening are independent.
  static const float reaction[9][3]={
   {1.02f,-.63f,.65f},{.47f,.68f,.21f},{.86f,-.36f,.95f},
   {-.39f,.88f,.34f},{1.17f,-.46f,.4f},{.95f,-.26f,.24f},
   {.61f,.48f,.28f},{.94f,-.48f,.77f},{-.45f,1,.41f}};
  if(foe)f=unit(along(rise(f,-.023f*posture),r,.035f*settleHands));
  r=unit(cross(f,up));
  stress=reaction[cell][0]*attention;
  smile=reaction[cell][1]*(.26f*attention+.74f*posture);
  studyDrop=max(0.f,reaction[cell][2]*(attention-.49f*settleHands)+.17f*acting.breath);
  // One brow leads with surprise before the lower face commits.
  liftBrow=1.63f*follow+.17f*posture;
  bias=((float[]){.36f,-.66f,.28f,.47f,-.56f,.22f,.68f,-.38f,.51f})[cell]*posture;
  widen=1.43f*follow+.19f*attention;
  // Suppress a coincident idle blink on the first look.
  blink*=1-ease(follow,.02f,.18f);
  // Let the cast break their stare at different points in a reaction.
  // Keep this a function of the existing filters so toggling midway
  // reverses cleanly without rendering or audio state.
  static const float attitude[9][3]={
   {-.12f,-.07f,.082f},{.14f,.069f,-.13f},{.09f,.108f,.039f},
   {-.14f,.034f,.11f},{.04f,-.102f,-.044f},{-.13f,.06f,.094f},
   {.115f,-.06f,-.094f},{-.184f,-.086f,-.093f},{.17f,.063f,.134f}};
  float recoil=clamp(3.1f*follow,-1,1),commit=clamp(3.7f*(posture-settleHands),-1,1);
  const float *key=attitude[cell];
  // Recoil is a transient for brows and gaze only on the royal pair.
  // A single small turn follows the slower shoulder, with no kick back.
  if(!foe){recoil*=.43f;commit*=.42f;}
  float angle=foe?key[0]*.54f*settleHands:(girl?.038f:-.047f)*settleHands;
  f=unit(along(rise(f,foe?key[1]*.56f*settleHands:(girl?.036f:-.044f)*settleHands),r,angle));
  r=unit(cross(f,up));
  roll=key[2]*.55f*settleHands;
  glanceX=key[0]*22.f*recoil;glanceY=1.51f*commit;
  // Never pin a half blink to a pose weight. The eyes stay open
  // through the first look, then narrow with the lower cheek.
  float listen=1-ease(attention,.02f,.82f);
  float glance=heldBeat(beat,57,61,79,84)-heldBeat(beat,128,132,146,150);
  float returnLook=pulse(beat,80,90,111);
  float character=key[0]*listen;
  bias+=character*(1.45f-1.9f*glance);
  acting.inner+=listen*(.14f+.27f*returnLook);
  liftBrow+=listen*(.1f+.26f*returnLook);
  widen+=listen*(.09f+.31f*returnLook);
  if(foe){
   blink*=1-ease(commit,.14f,.55f);
   acting.cheek+=.23f*max(0.f,commit);
   bias+=1.7f*key[2]*commit;
  }
  // The first look passes into a held attitude. Stagger the brows
  // and the jaw instead of moving them together on the button edge.
  static const float leadSide[9]={-.58f,.72f,-.46f,.56f,-.56f,.79f,-.73f,.62f,-.57f};
  float settle=settleHands*settleHands;
  float lead=leadSide[cell],inward=max(0.f,commit);
  bias+=lead*(.58f*recoil-.39f*settle);
  acting.side+=lead*.56f*commit;
  roll=foe?roll+lead*(.025f*posture-.023f*settle):(girl?.039f:-.025f)*settleHands;
  if(foe){
   float defiant=(cell==0||cell==4||cell==6)?1.f:0.f;
   acting.pressure+=.47f*defiant*settle;
   studyDrop*=1-.69f*defiant*settle;
   acting.inner+=.39f*(1-defiant)*inward;
   widen+=.35f*settle;
   glanceY+=.51f*inward;
  }else{
   acting.cheek+=(girl?.29f:.14f)*settle;
   liftBrow+=.24f*inward;
   glanceX+=lead*1.68f*inward;
  }
  liftBrow+=.37f*recoil-.18f*commit;
  widen+=.49f*recoil;
  studyDrop+=.16f*max(0,commit);
  {
   float breath=.5f+.5f*sinf(frame*.058f+cell);
   studyDrop*=1-.44f*settleHands*breath;
   bias+=.24f*settleHands*breath;
   if(!foe){
    // Let recognition precede the smile. Leave the pupil visible
    // and allow a real blink instead of holding a half-closed lid.
    smile*=girl?.48f:.71f;
    studyDrop*=girl?.54f:.71f;
    stress*=girl?.46f:.71f;
    bias*=.64f;liftBrow*=.52f;acting.inner*=.55f;
    widen=(girl?.28f:.56f)*widen+.12f*attention;
    if(girl) {
     liftBrow-=.16f*posture;
     acting.inner*=.73f;
     glanceY-=.52f*attention;
    }
    glanceY*=.53f;glanceX*=.72f;
    acting.cheek*=.67f;
   }
  }
 }
 else if(foe&&!mob[id].hp)blink=max(blink,state==FINALE?ease(age-cuts[cut].hit,0,12):ease(47-mob[id].fall,3,18));

 if(state==PLAY&&foe&&balance[id].ticks){
  Balance *b=balance+id;
  f=unit(rise(f,clamp(.24f*dot(b->recoil,f)-.46f*b->dip,-.2f,.14f)));
  r=unit(cross(f,up));}
 if(state==PLAY&&ch==2&&foe){
  float bow=id==2&&!mob[id].hp?.57f*ease(47-mob[id].fall,14,35):
    id==1&&mirrorFlash?.24f*pulse(26-mirrorFlash,13,20,26)-.15f*pulse(26-mirrorFlash,9,14,19):0;
  f=unit(rise(f,-bow));r=unit(cross(f,up));roll-=.165f*bow;
 }
 if(state==PLAY&&!foe&&!girl){
  // A glance into a developing threat that fades through the big spin.
  int next=threat;
  float turn=next?clamp(wrap(yaw(sub(mob[next].p,hero.p))-yaw(f)),-.43f,.43f)*ease(steelWind(mob+next)-mob[next].wind,0,11):0;
  if(combo==2&&hero.atk)turn*=ease(hero.atk,35,42);
  f=unit(along(f,r,.42f*turn));r=unit(cross(f,up));
 }
 if((state==PLAY||state==FINALE)&&!girl&&id<=1){
  // Only the two leads have history. Escort heads run on two threads.
  // Stabilize gaze in world space, then enforce the collar limits.
  // During Rift, carry only the gaze across the spatial discontinuity.
  typedef struct {int scene,chapter,stamp,tick;V pos,angles;} Look;
  static Look history[2];
  Look *prev=history+id;
  float bearing=yaw(collar),offset=wrap(yaw(f)-bearing);
  float limit=state==PLAY?.77f:1.27f;
  V target=v(bearing+clamp(offset,-limit,limit),asinf(clamp(f.y,-1.f,1.f)),roll);
  int dt=frame-prev->stamp;
  if(prev->scene==state&&prev->chapter==ch&&dt>=0&&dt<=3&&age-prev->tick==dt&&(len(sub(h,prev->pos))<.44f||(!id&&state==PLAY&&riftFlash>=20))){
   if(!dt)target=prev->angles;
   else{
    V change=sub(target,prev->angles);
    change.x=wrap(change.x);
    float gain=dt==1?.34f:dt==2?.5644f:.7125f;
    target=add(prev->angles,capped(mul(change,gain),.154f*dt));
    target.x=bearing+clamp(wrap(target.x-bearing),-limit,limit);
   }
  }
  *prev=(Look){state,ch,frame,age,h,target};
  V horizontal=dir(target.x);
  f=rise(mul(horizontal,cosf(target.y)),sinf(target.y));
  r=cross(horizontal,up);roll=target.z;
 }
 if(state==STUDY&&!foe){ 
  float clock=frame;
  float turn=.021f*sinf(clock*.016f);
  f=unit(along(f,r,turn));r=unit(cross(f,up));
  h=rise(h,.0028f*sinf(clock*.033f));
 }
 // A small counter-roll keeps attention on the opponent as the weight
 // changes feet. Blend the impression of exertion across attack boundaries.
 if(!foe||state==STUDY||state==PLAY||(state==FINALE&&cut<7)){
  float tilt=roll;
  if(state==STUDY&&!foe)tilt+=(girl?.039f:.016f)*sinf(frame*.028f+girl*.93f);
  if(state==FINALE&&(!foe||cut==2))tilt+=.023f*pulse(age-cuts[cut].hit,-12,3,24);
  r=unit(along(r,cross(r,f),tilt));
 }
 if(state==FREE){
  // Rotate about an upper cervical pivot behind and below the skull.
  V axis=unit(cross(r,f));
  h=along(along(h,sub(axis,up),.042f),sub(f,collar),.011f);
 }
 if(!foe&&unseenRoyal(girl)){
  Cranial still={h,r,unit(cross(r,f)),f};
  V lag[2];settleLocks(still,girl?N+1:0,girl,lag);
  if(girl)laylaVeil(still,1);
  return;
 }
 if(girl)laylaThroat((Cranial){h,r,unit(cross(r,f)),f});
 lastHeadF=f;lastHeadR=r;
 if(!escortFace){flush(0,brocade);bindMode(-1);
 feature4(marks,mx,my,mouth,size);}
 // The eyes arrive just before the head. Keep saccades small relative to
 // the iris and let the eyelid carry the occlusion.
 float dx=0,dy=0;
 if(state==FINALE){
  V mark=rise(cuePosition(!foe,age),1.55f);
  float focus=pulse(age,firstBind()-8,firstBind(),firstBind()+9);
  if(cut==3||cut==6)focus+=pulse(age,32,40,48);
  if(cut==6)focus+=pulse(age,55,62,70);
  mark=between(mark,meetAt(age),focus);
  V toward=unit(sub(mark,h));
  dx=-dot(toward,r)*5.8f;
  dy=(f.y-toward.y)*4+glanceY;
 }else if(state==PLAY&&!girl){
  if(foe||watch){
   V mark=rise(mob[watch].p,1.56f+(foe?altitude:0)-balance[watch].dip);
   int subject=foe?0:watch;
   if(ground[subject].time)mark=between(mark,rise(mob[subject].p,.28f),lie(subject));
   if(steelLook>0&&lockedSteel.ready)
    mark=between(mark,lockedSteel.meet,steelLook);
   V toward=unit(sub(mark,h));
   float face=ease(dot(toward,f),.04f,.57f);
   dx=-dot(toward,r)*11.6f*face;
   dy=glanceY-dot(toward,unit(cross(r,f)))*8.9f*face;
  }
 }else if(state==STUDY){
  // Follow the viewer within a comfortable orbit, then release.
  V target=unit(sub(eye,h));
  float lock=ease(dot(f,target),.18f,.79f);
  float search=heldBeat(beat,57,61,79,84)-heldBeat(beat,128,132,146,150);
  dx=glanceX-12.4f*dot(target,r)*lock+1.45f*search;
  dy=glanceY-10.8f*dot(target,unit(cross(r,f)))*lock
      +1.17f*heldBeat(beat,128,132,146,150)+.32f;
 }else if(state==FREE){
  V target=unit(sub(girl?rise(hero.p,1.746f):add(princessPos,v(.06f,1.556f,.25f)),h));
  float gaze=ease(age,50,122)*(1-ease(age,379,401));
  dx=-dot(target,r)*13.35f*gaze+glanceX;

  dy=-dot(target,unit(cross(r,f)))*12.6f*gaze+glanceY;
  dy+=girl?1.3f*(1-ease(age,12,88))-.13f-.19f*heldBeat(age,313,347,376,396):.41f;
  // Preserve one horizontal shift between the partner's eyes. Do
  // not add an iris displacement for each syllable or for jaw motion.
  if(girl)dx+=.65f*heldBeat(age,302,309,331,341);
  else dx-=.62f*heldBeat(age,210,216,235,246);
  dy-=(girl?.43f:.39f)*clamp(acting.cheek,0,1);
  // The cornea stands forward of the canthi. In a single, its
  // projected centre drifts to the outside of the far eye as the
  // head turns. Recede the optical centre into the orbit a little.
  V viewer=unit(sub(eye,h));
  float single=heldBeat(age,113,114,338,339);
  // Let the eyes lead the response to the final word. The outer
  // canthus keeps its own timing during a turn.
  dx=.75f*dx-1.16f*dot(viewer,r)*single;
  dy=.80f*dy-.85f*dot(viewer,unit(cross(r,f)))*single;
  if(girl)dy+=.62f*heldBeat(age,255,278,341,363);
  else dy+=.43f*heldBeat(age,156,176,231,244)+.91f*heldBeat(age,205,214,236,246);
 }
 if(state==TRUCE){
  V target=unit(sub(rise(mob[!foe].p,1.58f),h));
  dx=-10.f*dot(target,r)+glanceX;
  dy=5.2f*(f.y-target.y)+glanceY;
 }
 // Keep fixation through the blink. The eyelid occludes the eye.
 dx=clamp(dx,-5.7f,5.7f);dy=clamp(dy,-2.7f,3.5f);

 if((state==PLAY||state==FINALE)&&id>=0&&id<=count&&!mob[id].hp)blink=max(blink,ease(fallWeight(id),.23f,.84f));
 int close=state==STUDY||state==FREE;
 int fine=close||state==FINALE||state==TRUCE||cutting;

 float scale=girl?.000935f:foe?.000964f:.000926f;
 Cranial q={h,r,unit(cross(r,f)),f};
 float rounding=0,stretch=0,seal=0;
 float open=clamp(stress*.77f+.15f*smile+.085f*sinf(frame*.077f),0.f,1.f);
 if(effortJaw>=0)open=effortJaw;
 if(state==TRUCE&&!foe){
  float answer=pulse(age,277,291,316);
  seal=(1-ease(open,.01f,.14f))*(1-.97f*answer);
  stretch=.35f*pulse(age,38,44,54)+.21f*pulse(age,63,66,72);
  open+=.11f*answer;
 }
 if(state==FREE||cutting){
  int speech=SDL_AtomicGet(&speakingJaw),line=(speech>>12)-1;
  int layla=line==0||line==2||line==5;
  if(!foe&&line>=0&&line<6&&layla==girl){
   SpeechShape cue=shapes[line][min(speech&4095,240)];
   // Shape the corners ahead of a vowel. The jaw follows the
   // recording itself and bilabial closures keep their exact keys.
   SpeechShape next=shapes[line][min((speech&4095)+2,240)];
   open=clamp((state==FREE?1.17f:1.32f)*cue.open,0.f,.96f);
   rounding=(.74f*cue.round+.26f*next.round)*(1-cue.seal);
   stretch=(.81f*cue.stretch+.19f*next.stretch)*(1-cue.seal);
   seal=cue.seal;
   // Keep a common lip seal. Round with the corners gathered, spread
   // laterally for the bright vowels and separate the jaw a beat later.
   if(line==1||line==2){
    float closed=clamp(cue.seal,0.f,1.f);
    float round=clamp(rounding,0.f,1.f);
    float spread=clamp(stretch,0.f,1.f);
    rounding=clamp(rounding*1.16f,-.45f,1.f);
    stretch=clamp(stretch*1.21f,0.f,.92f);
    open=clamp(open*(1.f-.18f*round+.13f*spread),0.f,.95f);
    // A bilabial seal closes the aperture, but does not erase the
    // smile at its corners as she says "remember".
    float held=girl&&state==FREE?heldBeat(age,303,321,351,367):0;
    smile*=1-.57f*round-.45f*closed*(1-held);
    acting.side*=1-.38f*round;
    acting.pressure+=.41f*closed;
    if(state==FREE&&girl&&line==2){
     // Shape the reply from the recording cursor.
     // "Knew" gathers tightly, "you'd" is a more open echo. Unround
     // before the two lip contacts in "remember".
     int time=speech&4095;
     float knew=heldBeat(time,10,19,22,28);
     float you=heldBeat(time,24,32,35,41);
     float prepare=heldBeat(time,39,45,46,49);
     float accent=heldBeat(time,53,59,62,67);
     float finish=heldBeat(time,71,76,79,88);
     open=clamp(open*(1-.09f*knew+.40f*you-.32f*prepare+.10f*accent-.08f*finish),0,.95f);
     rounding=clamp(rounding+.14f*knew-.27f*you+.18f*prepare+.28f*finish,-.45f,1);
     stretch=clamp(stretch+.13f*accent-.09f*finish,0,1);
     acting.pressure+=.29f*prepare+.21f*closed;
     smile+=.05f*you+.065f*accent;
    }
   }
   if(state==FREE&&(line==1||line==2)){
    float round=clamp(rounding,0.f,1.f);
    float vowel=(1-seal)*ease(open,.16f,.56f);
    // The lips anticipate a round vowel. Keep a fuller aperture below
    // the incisors while the corners unload and the upper lip leads.
    open=clamp(open*(1+.29f*round+.10f*vowel),0,.88f);
    rounding=rounding*(1-.18f*round);
    stretch+=.10f*vowel*(1-round);
    spokenAccent(line,speech&4095,&smile,&liftBrow,&bias,&widen,&open,&rounding,&acting);
   }
   smile*=1-(state==FREE?.32f:.35f)*open;liftBrow+=open*.14f;
  }
  else open=state==FREE?.02f:open*.22f;
  // Narrow the opening under the incisors on the final v.
  // This is shorter than a full bilabial closure.
  if(line==1&&!girl&&!foe){
   float vSound=heldBeat(speech&4095,119,123,125,128);
   seal=max(seal,(state==FREE?.64f:.46f)*vSound);
   stretch+=.23f*vSound;
  }
  // Carry the mandible through short phonemes while the lips make
  // the consonant. Only the adjacent vowel is allowed to anticipate.
  if(line>=0&&line<6&&!foe&&layla==girl&&state==FREE){
   int tick=speech&4095;
   float draw=shapes[line][min(240,max(0,tick-2))].open;
   float approach=shapes[line][min(240,tick+1)].open;
   open=clamp((.82f*open+.21f*draw+.09f*approach)*(1-.62f*seal),0,.86f);
   liftBrow-=.11f*open;
  }
  float quiet=1-ease(open,.01f,.18f);
  seal=max(seal,quiet*clamp(acting.pressure,0,1));
  open+=quiet*.24f*acting.breath*(1-seal);
 }
 if(state==FREE&&!girl){
  // Close his lips as he listens. Release on the answering breath.
  float listen=heldBeat(age,335,349,370,388);
  float respond=heldBeat(age,367,377,382,393);
  seal=max(seal,.98f*listen);
  open+=respond*(1-seal)*.10f;
  // An intake of breath releases the lips as he finishes listening.
  open*=1.f-listen;
  float breath=heldBeat(age,369,375,378,389);
  open+=.095f*breath;seal*=1-.94f*breath;
 }
 if(state==FREE){
  // Let the lips touch without clenching the jaw through a pause.
  // A breath or the start of a vowel can still break the seal.
  seal=max(seal,(1-ease(open,.018f,.115f))*(1-clamp(acting.breath,0,1)));
  // The vocal accents overlap the head keys on the recognition beats.
  // Ease out the last part of the brow lift and cheek contraction.
  acting.inner-=.68f*max(0.f,acting.inner-.55f);
  acting.cheek-=.68f*max(0.f,acting.cheek-.64f);
  widen-=.54f*max(0.f,widen-.38f);
 }
 if(state==PLAY&&!girl)open=clamp(open,0,.87f);
 if(state==PLAY&&!girl)seal=clamp((1-ease(open,.02f,.14f))*(.45f+.53f*acting.pressure),0,1);
 float squint=clamp(.20f+.74f*max(stress,0.f)+.46f*smile-.19f*widen,0.f,1.f);
 if(state==FREE&&!girl){
  squint*=1-.78f*heldBeat(age,321,337,370,394)-.39f*heldBeat(age,209,219,236,252);
  squint*=1-.4f*heldBeat(age,352,357,366,374);
  squint*=1-.63f*heldBeat(age,224,236,253,267);
 }
 if(state==FREE&&girl){
  float release=heldBeat(age,292,313,355,391);
  squint*=1.f-.61f*release;
  float breathe=heldBeat(age,363,371,378,388);
  open+=breathe*.12f;
  seal*=1-breathe;
  stretch+=.13f*breathe;
 }
 if(state==STUDY){
  // Brow and eyes anticipate the mouth. The jaw continues to move
  // while the head settles and the smile draws into the cheeks.
  open=studyDrop*clamp(.84f+.18f*attention+.19f*follow-.24f*posture,0,1);
  smile*=1-.33f*max(follow,0.f);
  if(!foe)squint*=girl?.96f:.68f;
  // Lower eyelid and nasolabial tension follow the cheek, with a
  // trailing side to break symmetry. Avoid a held open speaking jaw.
  float hold=ease(posture,.14f,.93f);
  float lead=clamp((attention-settleHands)*1.63f,-1.f,1.f);
  static const float corner[9]={-.52f,.74f,-.43f,.59f,-.64f,.38f,-.28f,.51f,-.48f};
  float side=corner[cell];
  acting.side+=side*(.61f*hold+.48f*lead);
  acting.cheek+=hold*(.26f+.42f*max(smile,0.f));
  acting.pressure+=max(stress,0.f)*.38f*hold;
  liftBrow+=.16f*lead-.18f*hold*max(stress,0.f);
  squint+=hold*(.08f+.11f*max(0.f,stress));
  smile+=hold*max(0.f,smile)*.29f;
  open*=1-.52f*hold;
  stretch=smile*.19f;
  rounding=studyDrop*.13f;
 }
 // The Layla sculpt already carries a lifted lip line. Preserve room
 // for the cheek as it rises and soften the end of the smile curve.
 if(girl&&smile>.54f)smile=.54f+.38f*(smile-.54f)/(smile-.27f);
 if(state==FREE){
  // Transfer fixation only once between the hand and the partner.
  float look=girl?heldBeat(age,236,251,266,279):heldBeat(age,112,127,148,161);
  float meet=girl?heldBeat(age,268,278,291,316):heldBeat(age,150,164,189,218);
  float relief=heldBeat(age,291,317,358,391);
  if(girl){
   dx-=1.08f*heldBeat(age,271,277,299,307);
   dy-=.98f*heldBeat(age,269,279,348,370);
  }else{
   dx+=1.14f*heldBeat(age,150,157,173,180);
   dy-=.47f*heldBeat(age,209,217,256,270);
  }
  dx=clamp(dx*(girl?.94f:.97f),-5.7f,5.7f);
  // Bias gaze down in his close-up to match her lower eye line.
  float focus=girl?.36f*relief:1.72f*heldBeat(age,149,160,249,274);
  dy=clamp(dy+1.4f*look-.41f*meet+focus,-2.7f,3.9f);
 }
 smile=clamp(smile,-.85f,1.f);
 // Let the eyes acquire the mark before the head settles. Keep the
 // release smaller to avoid an equal and opposite snap on button-up.
 if(state==STUDY){
  float pick=max(0.f,attention-settleHands);
  float release=max(0.f,settleHands-posture);
  dx=clamp(dx+(girl?-1.f:1.f)*(1.65f*pick-.65f*release),-5.4f,5.4f);
  dy=clamp(dy-.85f*pick+.68f*release,-2.8f,3.2f);
 }
 if(!escortFace)feature2(gazeLoc,dx,dy);
 FacePose pose={stress,blink,squint,smile,open,dx,dy,rounding,stretch,seal,liftBrow,bias,widen,acting};
 if(state==FREE&&!foe)directExpression(&pose,girl,age);
 if(state==STUDY&&!foe){
  // The eyes recognise the visitor, then the mouth catches up. A held
  // button state should leave a resting expression, not a held grimace.
  float rise=max(0.f,attention-settleHands);
  float fade=max(0.f,settleHands-attention);
  float held=settleHands*settleHands;
  pose.uneven*=.63f;
  pose.inflect.side*=.60f;
  pose.inflect.inner+=.32f*rise-.14f*fade;
  if(girl){
   pose.smile=pose.smile*(.79f-.17f*held)+.095f*rise;
   pose.drop*=.65f;
   pose.inflect.cheek=.64f*pose.inflect.cheek+.17f*posture;
   pose.squint=.71f*pose.squint+.075f*held;
   pose.wide=.70f*pose.wide+.14f*rise;
   pose.inflect.pressure+=.12f*held;
  }else{
   pose.knit*=.81f;
   pose.squint*=.78f;
   pose.drop*=.59f;
   pose.inflect.pressure+=.16f*held;
   pose.inflect.cheek+=.13f*rise;
  }
 }
 if(state==STUDY){
  // Inner brow, cheek, lip corner, jaw pressure. Break the uniform
  // timing of the mouth with a different anticipation for each actor.
  static const float response[9][4]={
   {.33f,.39f,-.12f,.41f},{-.25f,.19f,.17f,.53f},{.46f,.31f,-.28f,.09f},
   {.12f,.24f,.18f,.39f},{-.14f,.45f,-.25f,.24f},{.22f,.16f,.11f,.62f},
   {.41f,.27f,.31f,.11f},{-.27f,.37f,-.17f,.30f},{.63f,.56f,.28f,.06f}};
  const float *a=response[foe?cell+1:girl?8:0];
  float catchEye=max(0.f,attention-settleHands);
  float exhale=max(0.f,settleHands-attention);
  float gather=posture*(.28f+.72f*settleHands);
  pose.inflect.inner+=a[0]*(catchEye+.41f*posture);
  pose.inflect.cheek+=a[1]*gather;
  pose.inflect.side+=a[2]*(posture-.51f*exhale);
  pose.inflect.pressure+=a[3]*gather;
  pose.drop=clamp(pose.drop*(1.f-.53f*catchEye)+.14f*exhale,0,1);
  if(girl)pose.smile+=.18f*gather+.08f*exhale;
  if(!foe&&!girl){pose.knit+=.18f*posture;pose.squint+=.15f*gather;}
 }
 // Brow leads the smile. Keep the jaw quiet as the eyes soften.
 if((state==STUDY||state==FREE)&&!foe){
  float lead=state==STUDY?max(0.f,attention-posture):pulse(age,138,155,190);
  float answer=state==STUDY?posture:pulse(age,154,212,318);
  float rest=state==STUDY?max(0.f,settleHands-attention):pulse(age,249,287,335);
  pose.raise+=.31f*lead+.11f*rest;
  pose.uneven+=(girl?1:-1)*(.22f*lead+.14f*answer);
  pose.inflect.side+=(girl?.18f:-.13f)*answer;
  pose.inflect.cheek+=(girl?.24f:.14f)*answer;
  pose.squint+=.14f*answer-.06f*lead;
  pose.drop*=1-.17f*answer;
  if(girl||state==FREE)pose.smile+=.16f*answer+.08f*rest;
  else pose.inflect.pressure+=.19f*answer;
 }
 if((state==PLAY||state==FINALE)&&chief&&ch==2){
  // Nadir watches the hilt just before the bind, then looks up
  // under the brow when bracing for the returning wave.
  float read=state==PLAY?steelLook:pulse(age,firstBind()-13,firstBind()-5,firstBind()+3);
  float shock=state==PLAY&&mirrorFlash?pulse(26-mirrorFlash,7,13,21):0;
  pose.uneven-=.42f*read;
  pose.inflect.inner+=.38f*read;
  pose.knit+=.23f*read;
  pose.inflect.pressure+=.34f*read;
  pose.wide+=.35f*read;
  pose.blink=max(pose.blink,shock);
  blink=pose.blink;
 }
 if(escortFace){
  Vertex *body=data;data=escortFace;
  emitHead(q,cell,scale,pose,length,1);
  data=body;num=0;
  return;
 }
 feature4(expr,pose.blink,pose.squint,pose.drop,state==FREE?(girl?-1.145f:-1.045f):state==STUDY?1.f:1.07f);
 int startOfFace=num;
 int packed=(state==PLAY||state==FINALE)&&!recording&&!cutting&&!startOfFace&&prepareHeadElements();
 if(packed){if(!receiveFace(id))emitHead(q,cell,scale,pose,length,1);}
 else castHead(q,cell,scale,pose,length);
 // This pass is reserved for face close-ups. In the arena the
 // silhouette is already sampled at subpixel intervals.
 if((state==STUDY&&wide==0)||(state==FREE&&len(sub(h,eye))<1.61f))
  settleSilhouette(startOfFace);
 if(close)lidEdges(q,cell,scale,pose);
 if(!girl&&!slender&&(fine||!foe))auricles(q,cell,mx,my,size,state==STUDY||fine);
 if(packed)flushPackedHead(sky[atlas]);else flush(-1,sky[atlas]);
 if(!foe||slender){
  bindMode(-1);
  feature4(marks,491,132,89,650);
  feature4(expr,0,0,0,1);
  // Layla's short portrait ends at the hairline. A fitted cap
  // continues the middle part under the veil using her hair texture.
  if(girl&&atlas==6){
   int arcs=state==STUDY?62:28;
   Vertex prev[12];
   for(int i=0;i<=arcs;i++){
    float a=(i/(float)arcs-.5f)*TAU;
    float x=sinf(a),z=cosf(a);
    Vertex row[12];
    loop(k,12){
     int j=k/2;
     Contour c=skullSection(profiles[1],j,.5f*(k%2));
     float y=c.y;
     float sweep=ease(y,10,96)*ease(fabsf(x),.38f,1);
     float px=(c.w+4)*x,pz=.5f*(c.front*(1+z)-c.back*(1-z))+z*(4+16*x*x);
     float dy=133-y-sweep*15;
     if(k>8)dy+=(y-65)*.70f;
     if(k==11){px*=.81f;pz*=.86f;}
     V p=crownAt(q,px*scale,dy*scale,pz*scale);
     V n=unit(add(add(mul(q.right,x),mul(q.front,z)),mul(q.vertical,1.4f*(1-ease(y,-8,76)))));
     float u=491-78*x,vv=5+ease(y,3,100)*(50+18*sweep);
     int c0=223+25*z;
     row[k]=(Vertex){p,n,{c0,c0,c0,255},u/650.f,vv/325.f};
     if(i&&k){
      data[num++]=prev[k-1];data[num++]=row[k-1];data[num++]=row[k];
      data[num++]=row[k];data[num++]=prev[k];data[num++]=prev[k-1];
     }
    }
    memcpy(prev,row,sizeof row);
   }
  }
  silkLocks(q,girl||slender,(state==STUDY||(state==FREE&&age<404&&len(sub(eye,h))<1.9f))?2:fine?1:0,slender?ch:0,girl?N+1:id);
  if(!girl&&!foe)breezeLocks(q,state==STUDY?2:fine?1:0);
  flush(-1,sky[5]);
 }
 if(foe)return;
 if(girl)laylaVeil(q,0);else zaydWrap(q,state==STUDY?2:fine?1:0);
}
static void royalHead(V h,V f,V r,int girl,V collar){headModel(h,f,r,girl,0,collar);}
static void enemyFace(int id,V h,V f,V r,V collar){headModel(h,f,r,0,id,collar);}
