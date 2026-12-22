// Camera cuts are staged in a local ring. The actors' live positions remain
// untouched so the fight can resume if the captain falls before the escorts.
typedef struct {const char *name;int hit,end,col;float orbit,arc,tilt;} LastCut;
static const LastCut cuts[]={
 {"Cinder Guard   /   The Falling Sun",47,128,0xffa440,1.18,.78,.18},
 {"Veil of Ash   /   Through the Veil",51,135,0xdf9bff,-1.35,-.39,.28},
 {"River Wolf   /   Undertow",52,132,0x67dcff,1.86,-.82,.05},
 {"Sister Flood   /   Mirror Tide",64,152,0x67fff1,-1.04,-1.08,.19},
 {"Bell Keeper   /   Bronze Thunder",60,148,0xfbd374,1.29,.65,-.07},
 {"Hollow Prince   /   The Empty Step",61,156,0xd69cff,-1.86,.66,.26},
 {"Regent Zahir   /   The Ninth Stroke",88,193,0xffdb71,1.08,1.22,.09},
 {"The last guard",26,61,0xffcb6d,-1.47,-.42,.12}};
static int cut,replay,cutMask,fightAge;
// The two wrists, captured shoulders, impact audio, lens, and FX all
// follow this same score. Four frames of sustained pressure per bind.
static int firstBind(void){
 static const unsigned char opening[]={14,17,16,18,18,14,17,15};
 return opening[cut];
}
static V finishContact(void);
static int glintBegin=-1,glintFrame=-1;
static V contactOrigin;
static void beginCut(int id,int gallery){
 if(state!=FINALE)fightAge=age;
 fallen=id;replay=gallery;cut=id==1?ch:7;
 if(!gallery&&id==1)cutMask|=1<<ch;
 mode(FINALE);aim=mob[id].p;
 memset(sparks,0,sizeof sparks);fx(3);
}
static void watchCut(int which){
 ch=which;wave(maps[ch],1);mob[1].hp=0;mob[1].fall=47;alive=0;
 beginCut(1,1);
}
static float pulse(float t,float l,float mid,float r){return ease(t,l,mid)*(1-ease(t,mid,r));}
#include "duets.h"
typedef struct {V pos;float yaw,drop;Pose grip;} Acting;
// The blow travels through the chest first. Each pair of marks describes
// the first catch and the final support, measured from steel contact.
// Pitch and bank rotate the spine. Grip travel is relative to the ribs,
// so a folding fighter can brace the point without stretching the arms.
typedef struct {
 float sink,pitch,bank,twist;
 float wrist,edge,tilt,lower;
} YieldPose;
typedef struct {
 int catchAt,release,land;
 float turn,nod;
 YieldPose catchPose,rest;
} Response;
static const Response answers[]={
 // Cinder catches on the trailing knee, then doubles over the guard.
 {10,23,49, .29,-.88, {.11,-.09,.09,-.25, .03,.91,.18,.34},
                       {.43,.91,-.21,.24, .22,.65,-.53,.28}},
 // Veil turns after the passing blade. The raised guard unspools last.
 {15,22,51, 1.69,-.33, {.09,-.22,-.26,.44, .42,.63,.72,-.11},
                        {.15,.44,-.46,-.29, -.52,-1.03,-.83,.40}},
 // Wolf is lifted onto his heels and sits back with both legs out.
 {12,14,37, -.18,-.23, {.04,-.46,-.12,-.23, .34,1.36,.44,-.05},
                        {.65,-.53,-.13,.11, .31,1.07,-.37,.19}},
 // Flood twists into a deep, wide lateral stop, the sword across the knee.
 {14,16,43, .52,-.52, {.17,.07,.48,.63, .51,.97,.21,.18},
                       {.32,.65,.35,.48, .73,1.39,-.43,.29}},
 // Bell staggers back twice and plants his point as a walking staff.
 {10,19,49, -.04,-.81, {.13,-.38,.02,-.09, .17,1.51,.39,.05},
                        {.11,.79,.02,-.07, -.05,.36,-1.25,.03}},
 // The Prince turns away, stoops, then tries once to stand.
 {17,23,53, -1.67,-.65, {.33,.86,-.27,-.58, -.64,-.84,-.46,.21},
                         {.37,.54,.09,.08, .17,.69,-.44,.19}},
 // The Regent holds his ground until one knee gives, then the other.
 {15,30,60, -.43,-.92, {.10,-.27,-.28,-.47, -.14,.98,.12,.21},
                        {.43,.84,-.12,-.08, .09,.94,-.34,.31}}
};
static float defeatNod(float u){
 if(cut==5)return .33f*pulse(u,1,7,22)-.57f*ease(u,36,57)+.25f*pulse(u,56,69,82)-.19f*ease(u,71,89);
 if(cut==7)return .23f*pulse(u,0,6,22)-.33f*ease(u,18,52);
 const Response *r=answers+cut;
 return (cut==0?-.34f*pulse(u,0,5,16):.33f*pulse(u,1,7,22))+r->nod*ease(u,r->release+5,r->land+10)
  -.19f*pulse(u,r->land-2,r->land+6,r->land+22);
}
static YieldPose yieldAt(float u){
 const Response *r=answers+cut;
 YieldPose a=r->catchPose,b=r->rest;
 float load=ease(u,0,r->catchAt),settle=ease(u,r->release,r->land);
 float bounce=pulse(u,r->land-7,r->land+1,r->land+14);
 float chest=ease(u,r->release+2,r->land+4);
 float wrist=ease(u,r->release+5,r->land+11);
 float fold=a.sink*load+(b.sink-a.sink)*settle+.039f*bounce;
 if(cut==6)fold+=.102f*pulse(u,20,36,57);
 YieldPose q={fold,a.pitch+(b.pitch-a.pitch)*chest+.128f*bounce,
  a.bank+(b.bank-a.bank)*chest,a.twist+(b.twist-a.twist)*chest,
  a.wrist+(b.wrist-a.wrist)*wrist,a.edge+(b.edge-a.edge)*wrist,
  a.tilt+(b.tilt-a.tilt)*wrist-.099f*bounce,a.lower+(b.lower-a.lower)*wrist};
 // The supporting leg catches before the arm. Each stagger has an
 // intermediate effort and residual motion after the principal landing.
 // A dropped shoulder carries the grip with it, delaying the blade.
 float hold=pulse(u,r->catchAt-4,r->release+3,r->land+1);
 float late=pulse(u,r->land+3,r->land+14,r->land+29);
 float spent=ease(u,r->land+10,cuts[cut].end-cuts[cut].hit);
 switch(cut){
 case 0:{
  // A retreating pace and attempted check with the strong of the blade.
  // The rear knee yields. Catch, half rise, then fold over the guard.
  float check=pulse(u,9,23,40),give=ease(u,20,39);
  // The cuirass takes the blow, the near shoulder rolls away, then
  // he folds toward the struck side. His attempted parry loses height.
  float recoil=pulse(u,0,5,14), curl=pulse(u,5,15,28);
  q.pitch+=-.21f*recoil+.40f*curl;
  q.bank+=.15f*recoil+.115f*curl;
  q.twist-=.14f*recoil;
  q.sink+=.055f*curl;
  q.sink+=.061f*check-.041f*late+.022f*spent;
  q.pitch+=.44f*check-.12f*late+.16f*spent;
  q.bank+=.14f*check+.081f*late;
  q.twist+=.23f*check-.14f*spent;
  q.edge-=.39f*check+.125f*give;
  q.tilt-=.50f*check+.04f*give-.073f*late;
  q.lower-=.072f*check+.062f*spent;
  break;}
 case 1: // Over-rotate on the passing step, then shield the ribs.
  q.twist+=.19f*hold-.23f*late;
  q.sink+=.08f*late+.18f*spent;
  q.pitch+=.18f*spent;q.edge-=.21f*late;q.wrist-=.16f*spent;
  break;
 case 2: // Catch the seated landing and rock forward against the guard.
  q.pitch+=.31f*late+.14f*spent;
  q.bank-=.16f*spent;q.lower+=.088f*late;q.tilt-=.24f*spent;
  break;
 case 3: // The outside leg arrests a slip while the inside shoulder dips.
  q.bank+=.166f*hold-.177f*late;q.twist-=.14f*spent;
  q.pitch+=.17f*spent;q.sink+=.071f*spent;q.edge+=.29f*late;
  break;
 case 4: // Resist the blow with both hands, then sag onto the sword.
  q.sink+=.059f*hold+.101f*spent;
  q.bank+=.18f*late;q.pitch+=.097f*spent;
  q.lower-=.11f*spent;q.tilt-=.047f*late;
  break;
 case 5: // Fail the attempt to stand and turn away once more.
  q.pitch-=.13f*late-.17f*spent;
  q.sink+=.026f*spent-.043f*late;
  q.tilt-=.18f*pulse(u,26,44,62);
  q.twist-=.23f*spent;q.edge-=.37f*late;
  // He catches his balance for an instant and loses the strength
  // to hold the point up. The shoulder goes before the forearm.
  q.bank+=.156f*ease(u,55,79);
  q.pitch+=.089f*ease(u,60,84);
  q.lower+=.076f*ease(u,62,84);
  q.wrist+=.144f*ease(u,61,84);
  q.tilt-=.32f*ease(u,67,90);
  // First a breath to rally. The ribs buckle on the drop, then a
  // last attempt to lift his head before the weight gives way.
  {
   float rally=pulse(u,20,39,54),buck=pulse(u,43,54,68);
   float bow=ease(u,75,91);
   q.pitch+=-.39f*rally+.05f*buck+.14f*bow;
   q.bank+=.10f*rally-.03f*buck;
   q.twist-=.22f*rally;
   q.lower+=.025f*rally+.01f*buck;
   q.tilt+=.15f*rally;
  }
  break;
 case 6: // Stay defiant a beat before the weight sinks through both knees.
  q.pitch+=.16f*spent-.189f*late;q.bank-=.14f*spent;
  q.twist+=.21f*late;q.tilt-=.155f*spent;q.lower-=.065f*spent;
  break;
 }
 // A change of balance accelerates the shoulders before the sword
 // catches up. The catch runs through the planted side and then unwinds.
 static const float loss[7][4]={
   {.21,-.08,-.14,.18},{-.17,.22,.24,-.16},{-.15,-.15,.23,-.28},
   {.025,.009,-.15,.21},{-.018,.034,-.16,-.11},{.125,-.185,.21,.16},
   {-.21,.10,-.17,.23}};
 const float *d=loss[cut];
 float first=cut==3?0.f:pulse(u,0,r->catchAt-1,r->release+8);
 float catch=pulse(u,r->release-2,r->land-8,r->land+10);
 float check=pulse(u,r->release,r->land-4,r->land+18);
 q.pitch+=d[0]*(first-.54f*catch);
 q.bank+=d[1]*(first-.67f*catch);
 q.twist+=d[2]*catch;
 q.tilt+=d[3]*check;
 q.wrist-=d[1]*check;
 q.lower-=.071f*check;
 return q;
}
static V yieldSpine(YieldPose q,V fw,V rt){
 return mul(along(rise(mul(fw,sinf(q.pitch)),cosf(q.pitch)),rt,tanf(q.bank)),.60f*cosf(q.bank));
}
#include "pairmark.h"
// Compress each shared one-second capture around the first crossing.
// Let the planted choreography keep its marks at the next contact.
static Shift3 takeAt(int rival,float t){
 return pairedTake(cut,rival,t/(2.f*firstBind()));
}
static V stagePoint(float x,float z,float height){return v(x,height,-z);}
// An early step loads the front foot for the bind. The rear leg drives
// through the opening. Carry the hips over the landing foot, then arrest
// the shoulders a few frames later. World roots remain on the floor.
static V cuePosition(int rival,float t){
 float h=cuts[cut].hit,u=t-h;
 float press=pulse(t,6,17,31);
 float step=ease(u,-22,2),brake=ease(u,5,28);
 // An angled approach gives each duel its own line of attack. A
 // shorter initial gap lets the heavier opponents wait on the back leg.
 float sideStep=((float[]){.06f,-.36f,.22f,-.27f,.04f,.39f,-.14f,0})[cut];
 float travel=((float[]){.34f,.18f,.25f,.24f,.105f,.16f,.32f,.29f})[cut];
 float lead=((float[]){-4,0,-2,-1,3,-1,-3,-3})[cut];
 float entry=ease(t,lead+(rival?0:-2),14);
 float x=sideStep*(rival?-.55f:1.f)*(1-entry);
 float z=(rival?1:-1)*(1.02f+travel*(1-entry));
 if(rival){
  float recoil=ease(u,-1,14),stumble=ease(u,9,33);
  float distance=((float[]){.48,.31,.88,.31,.97,.46,.57,.32})[cut];
  float across=((float[]){-.14,-.26,.33,-.44,.04,.28,-.31,.06})[cut];
  if(cut==0){
   // An uneven two-step retreat. Transfer the weight from the back
   // instep to the other side, then catch the final drop on one knee.
   recoil=ease(u,0,16);stumble=ease(u,14,35);distance=.724f;
   x+=.111f*pulse(u,0,10,23)-.076f*pulse(u,14,26,44);
   z-=.047f*pulse(u,27,44,62);
  }
  if(cut==2){recoil=ease(u,0,17);stumble=ease(u,15,37);}
  if(cut==4){recoil=ease(u,0,15);stumble=ease(u,13,35);}
  z-=.19f*press;
  z+=distance*(.61f*recoil+.39f*stumble);
  x+=across*(.52f*recoil+.48f*stumble);
  if(cut==3||cut==6)z+=.107f*pulse(t,32,44,57);
  if(cut==6)z-=.094f*pulse(t,52,64,80);
 }else{
  z+=.092f*press+.32f*step+.068f*brake;
  switch(cut){
  case 0:
   x=.123f*step-.064f*brake+.083f*pulse(u,4,14,25)-.15f*ease(u,24,54);
   z+=.12f*pulse(u,4,13,28)-.274f*ease(u,14,43)-.134f*pulse(u,-31,-17,-3);
   break;
  case 1:x=.93f*ease(t,19,47)-.16f*ease(u,38,72);z+=2.39f*ease(u,-16,37);break;
  case 2:x=-.43f*pulse(t,16,47,81);z+=.115f*step;break;
  case 3:x=.35f*pulse(t,20,38,65)-.23f*brake;z+=.10f*pulse(t,28,42,55);break;
  case 4:z+=.16f*step-.20f*brake;break;
  case 5:x=-.97f*ease(t,20,56)+.099f*ease(u,22,46);z+=2.94f*ease(u,-28,40)-.17f*ease(u,14,37);break;
  case 6:x=.303f*pulse(t,31,49,72)-.155f*step;z+=.077f*step;break;
  }
 }
 if(!rival&&cut<7){
  // Carry the sidestep into the release and out of the opponent's line.
  x+=sideStep*.57f*pulse(t,8,18,31);
 }
 // Seven different attack lines. Weight commits before the blade.
 // Only the initiator closes the longer distance. A defender opens
 // sideways, rolls the bind off its line, then tracks the next threat.
 if(cut<7){
  float beat=firstBind();
  int adv=(cut==1||cut==4||cut==6)?!rival:rival;
  float entry=1-ease(t,adv?-3.f:1.f,beat+1);
  float lane=((float[]){.246,-.211,.181,-.274,.184,.261,-.20})[cut];
  float turn=pulse(t,beat+1,beat+11,min((float)h-6,beat+25));
  float away=adv?1.f:-1.f;
  x+=lane*(away*entry+.65f*turn);
  z+=(rival?1.f:-1.f)*((adv?.229f:-.094f)*entry+.121f*away*turn);
  if(cut==3||cut==6)x+=(rival?.198f:-.22f)*pulse(t,24,33,42);
  if(cut==6)x+=(rival?-.178f:.16f)*pulse(t,43,53,64);
 }
 Cue mark=exchangeAt(rival,t);
 PairMark recorded=pairedMotion(rival,t);
 Shift3 step3=takeAt(rival,t);
 float scale=(rival?-1.f:1.f)*(.97f-.71f*pulse(t,firstBind()-6,firstBind(),firstBind()+7));
 return stagePoint(x+mark.across+step3.across*scale,z+mark.advance+.0001f*recorded.travel+step3.forward*scale,0);
}
// Absolute angles are continuous through a turning cut. The hand, blade,
// forearms and sparks all sample the same choreography clock.
static V meetAt(float t){
 float high=t>31?((cut==3||cut==6)?.31f:0):((float[]){.07,.035,-.08,.23,-.109,-.083,.167,0})[cut];
 // Bashir meets the edge outside Zayd’s shoulder. This keeps the
 // approaching steel and the four locked samples on the same side.
 float off=((float[]){0,-.25,.24,.18,.266,.22,-.16,0})[cut];
 if(t>31)off=t>53?-.23:.26;
 // The same short slide is used by both blades. On the second
 // clash the high guard reverses the direction of pressure.
 float beat=t<=31?firstBind():t<=53?41:63;
 float slide=ease(t-beat,0,3)*(1-ease(t-beat,3,9));
 float direction=beat==41?-1.f:1.f;
 return stagePoint(off+.054f*direction*slide,.025f-.04f*slide,
  1.42f+high+(cut==0?.22f:cut==2?-.25f:0)-.031f*slide);
}
static V impactAt(void){
 V point=cuePosition(1,cuts[cut].hit);
 // Strike the tangent of the armour. An aim point in the middle of a
 // body makes the clearance solver switch between two escape planes.
 point.x+=((float[]){.36,.36,.36,-.32,.36,-.36,-.36,.36})[cut];
 point.z+=((float[]){.04,0,.08,.13,.16,.08,.32,.24})[cut];
 return rise(point,((float[]){1.33,1.18,.96,1.27,1.10,1.16,1.29,1.12})[cut]);
}
// Each pair turns the guard back into a distinct stance after the blow.
// The pelvis catches the weight first, and the wrists come back last.
// Marks are relative to impact, in metres and radians in each root frame.
typedef struct {
 float start,catchAt,recover;
 float sink,lean,turn,bank;
 float gripLift,gripYaw,reach,roll,edge,pitch;
} ReturnMark;
static const ReturnMark returns[7]={
 // Harith. Peel the edge up into a compact hanging guard before withdrawing.
 {4,21,48, -.044,-.088,.23,-.13, .172,.235,-.071,-.35,-.39,.32},
 // Zahra. Let the passing step lead before looking back over the sword.
 {9,34,60, .043,.012,-.26,.094, -.107,-.32,.049,.51,.42,-.23},
 // Nadir. Let the upward parry rise past the eyebrow, then cast the point down.
 {1,15,40, -.049,-.087,.25,-.06, .132,.244,-.088,.53,.42,.36},
 // Safiya. Fold toward the escaping leg, roll under the wrist and return.
 {21,35,57, .043,.034,.21,-.07, -.077,.193,.051,.46,-.18,.09},
 // Bashir. Retract in a narrow line, lower into a second threat.
 {3,17,39, -.039,-.079,.29,.055, .089,-.113,-.119,-.34,.18,.31},
 // Khalid. Finish the turn and catch high on the new outside shoulder.
 {13,38,65, .066,-.091,-.21,.086, .253,-.346,-.056,.41,-.37,.32},
 // Zahir. Open the blade to the side then draw a slow salute to the chest.
 {19,52,92, -.024,-.045,.31,-.06, .227,.30,-.094,.55,.33,.52}
};
#include "touche.h"
#include "partner.h"
static Acting scenePose(int rival,float t){
 float h=cuts[cut].hit,u=t-h;
 V pos=cuePosition(rival,t);
 float knee=((float[]){38,42,39,40,36,46,48,28})[cut];
 float collapse=.28f*ease(u,5,knee*.61f)+.72f*ease(u,knee*.44f,knee);
 float drop=rival?collapse:0;
 float ready=ease(t,0,firstBind()),load=ease(u,-28,-10),slash=ease(u,-10,10);
 // Compress screen time around the edge without ever freezing the pose.
 slash=.48f*ease(u,-12,0)+.52f*ease(u,-2,13);
 float settle=ease(u,13,54),drive=pulse(u,-16,3,35);
 float side=(cut==1||cut==3||cut==5)?-1:1;
 float yaw0=0,az=.42f,pitch=.32f,handHeight=1.21f,reach=.49f,twist=.05f,lean=.056f,bend=.02f;
 float handYaw=.18f,roll=.16f;
 if(rival){
 yaw0=PI;
 float prep=pulse(t,0,10,19),reel=pulse(u,0,15,44);
 az=-.78*prep+.19+.86*reel+.46*drop;pitch=.45+.45*prep-.82*reel-.88*drop;
 handYaw=.22*prep+.34*reel;handHeight=1.21+.22*prep-.11*reel-.08*drop;
 twist=-.3*prep-.52*side*reel+.26*drop;
 lean=.10-.19*reel;reach=.44-.09*reel;
 if(cut==5)yaw0-=1.81*ease(u,1,39);
 float knocked=ease(u,-9,2);az+=side*1.08*knocked;pitch+=.5*knocked*(1-drop);handYaw+=side*.38*knocked;
 if(cut==1)yaw0+=1.08*ease(u,4,40);
 // A painful flinch, delayed collapse, then a small compression on the
 // kneeling leg. Reaction travels from the contact to the far shoulder.
 float shock=pulse(u,-1,5,19),brace=pulse(u,7,18,35);
 float ground=pulse(u,knee-7,knee+1,knee+12);
 float flinch=((float[]){.43,-.61,-.48,.69,.19,.61,-.67,.32})[cut];
 yaw0+=flinch*(.51f*ease(u,0,13)+.25f*ease(u,17,42));
 twist+=flinch*(.50f*shock+.30f*brace);
 handHeight+=.096f*shock-.081f*brace;
 lean+=((cut==0||cut==4)?.118f:-.103f)*shock+.074f*ground;
 bend+=(cut==0?.116f:.049f)*shock+.044f*ground-.016f*pulse(u,knee+1,knee+10,knee+22);
 roll+=flinch*brace;
 if(cut<7&&u>0){
  const Response *r=answers+cut;
  YieldPose q=yieldAt(u);
  float hit=ease(u,0,r->catchAt),wrist=ease(u,2,r->catchAt+6);
  float pivot=ease(u,1,cut==5?39:cut==1?36:27);
  yaw0=PI+r->turn*pivot+flinch*.20f*pulse(u,0,8,22);
  drop=cut==0?ease(u,30,49):cut==5?ease(u,30,53):cut==6?ease(u,22,42):0;
  bend=.02f*(1-hit)+q.sink-.43f*drop;
  twist+=(q.twist-twist)*hit;
  if(cut==0){
   float shockWave=pulse(u,0,4,12);
   lean-=.068f*shockWave;
   bend+=.024f*shockWave;
   twist-=.17f*shockWave;
  }
  V spine=yieldSpine(q,dir(yaw0),dir(yaw0+PI*.5f));
  V grip=along(spine,dir(yaw0+q.wrist),.435f);
  grip.y+=.91f-q.sink-q.lower;
  float turn=wrap(yaw(grip)-yaw0-handYaw);
  handYaw+=turn*wrist;
  reach+=(hypotf(grip.x,grip.z)-reach)*wrist;
  handHeight+=(grip.y+bend-handHeight)*wrist;
  az+=(q.edge-az)*wrist;
  pitch+=(q.tilt-pitch)*wrist;
  roll+=(.57f*flinch-roll)*wrist-.46f*flinch*pulse(u,r->land-3,r->land+7,r->land+21);
 }
 }else{
 bend=.05*ready+.11*drive;lean+=.15*drive;reach+=.095*drive;
 switch(cut){
 case 0: // Two-handed overhead cut
 az=.32-.23*load+.37*settle;pitch=.45+.91*load-2.10*slash+.48*settle;
 handHeight+=.46*load-.70*slash+.18*settle;twist=.29*load-.49*slash;
 // Lead with the guard-side shoulder. Carry the pommel away from the
 // sternum through the strike so the rear wrist can follow the elbow.
 float thrust=pulse(u,-16,-1,20);
 // Send the head of the hilt outside the line of the elbow, with
 // the rear hand drawing low. Let the high wrist unfold after contact.
 float edgeTurn=pulse(u,-14,-1,13);
 handYaw+=.092f*edgeTurn;
 handHeight-=.177f*edgeTurn;
 roll+=.93f*edgeTurn;
 bend-=.092f*pulse(u,-13,3,15);
 twist-=.26f*thrust;
 reach+=.168f*thrust;
 lean+=.037f*thrust;
 break;
 case 1: // Slip outside the guard and draw a horizontal cut
 az=-.4-1.05*load+2.86*slash-.64*settle;pitch=.31-.41*load+.13*slash;
 handYaw=.43*az;twist=.58*az;yaw0=-2.45*ease(u,8,48);bend+=.12*drive;break;
 case 2: // Crouched rising diagonal
 az=.33+.58*load-1.68*slash+.48*settle;pitch=.24-1.04*load+1.61*slash-.68*settle;
 handHeight+=-.29*load+.66*slash-.33*settle;handYaw=.5*az;
 bend+=.27*pulse(u,-31,-12,6);twist=.58*az;break;
 case 3: // Reverse the mirrored wave with a counter-rotating sweep
 az=-.26-1.24*load+2.95*slash-1.31*settle;pitch=.18+.66*load-1.29*slash+.23*settle;
 handHeight+=.21*load-.35*slash;twist=.6*az;handYaw=.52*az;roll-=1.14*load;break;
 case 4: // Coil and drive the point through the guard, then withdraw
 az=.42*(1-load)+.64*settle;pitch=.25-.22*load-.71*settle;
 reach=.46-.17*load+.34*ease(u,-11,1)-.19*settle;
 handYaw=.33*(1-load);twist=.52*load-.89*ease(u,-11,2)+.43*settle;lean+=.066*drive;break;
 case 5: // Turn past the double at hip height
 // The turn starts at the ankle and winds up outside the rival.
 // Use one continuous unwrapped yaw so the blade never flips sides.
 yaw0=-.79f*ease(u,-34,-17)+3.82f*ease(u,-19,31)+.207f*ease(u,12,39);
 // Catch the stop with the back knee, then return weight to the
 // forward boot without lifting the heel a second time.
 bend+=.067f*pulse(u,19,35,62);
 // Press upward through the trailing leg before opening the stance.
 bend-=.108f*pulse(u,14,29,46);
 lean+=.042f*pulse(u,22,39,65);
 handHeight-=.186f*pulse(u,22,39,68);
 az=.16f-.25f*load+.44f*slash-.21f*settle;
 handYaw=-.12f+.23f*slash;
 pitch=.39-.62*load+.43*slash-.57*settle;
 twist=-.41*drive+.35*pulse(u,3,19,40);break;
 case 6: // Feint to the shoulder then descend on the opposite diagonal
 {float feint=pulse(t,39,56,70);
 az=.22-1.4*feint+1.01*load-2.51*slash+.91*settle;
 pitch=.27-.39*feint+.69*load-1.54*slash+.28*settle;
 handHeight+=.31*load-.5*slash+.09*settle;twist=.58*az;handYaw=.42*az;break;}
 default:az=1.04-2.1*slash;pitch=.54-.97*slash;handYaw=.38*az;twist=.36*az;
 }
 }
 // The hips brake early. The hands and steel travel farther, followed
 // by a slow reset of the grip, chest and supporting leg.
 if(!rival){
  float brake=pulse(u,1,14,31),rest=ease(u,26,cut==7?36:68);
  float exhale=pulse(u,17,31,59),regrip=pulse(u,31,50,76);
  float plant=pulse(u,-5,5,19);
  float turn=((float[]){.19,-.37,.46,-.55,-.19,.12,-.27,.21})[cut];
  yaw0+=turn*(.51f*plant+.44f*brake);
  twist+=.18f*turn*brake-.085f*side*rest;
  bend+=.052f*plant-.04f*rest;
  lean+=.052f*plant-.044f*rest;
  reach-=.056f*rest;
  handHeight+=.047f*brake-.065f*exhale-.056f*rest;
  roll+=.43f*side*brake-.24f*side*regrip;
  handYaw+=side*.051f*regrip;
  pitch+=((float[]){-.084,.048,.12,-.084,-.092,-.08,.064,0})[cut]*brake+.093f*regrip;
  // Withdraw under the other blade, shift to the rear heel, let
  // the point settle after the forearms have stopped. Offset this
  // beat per encounter so the final pose responds to the other actor.
  if(cut<7){
   const ReturnMark *m=returns+cut;
   float brace=pulse(u,m->start-3,m->catchAt-5,m->recover-6);
   float collect=pulse(u,m->start,m->catchAt,m->recover);
   float steel=pulse(u,m->start+2,m->catchAt+4,m->recover+8);
   bend+=m->sink*brace;
   lean+=m->lean*brace;
   twist+=m->turn*collect;
   reach+=m->reach*collect;
   handYaw+=m->gripYaw*collect;
   handHeight+=m->gripLift*collect;
   roll+=m->roll*steel;
   az+=m->edge*steel;
   pitch+=m->pitch*steel;
   float landing=answers[cut].land;
   float watch=pulse(u,landing-6,landing+6,landing+27);
   float restAt=ease(u,landing+3,cuts[cut].end-h);
   float lower=((float[]){.36f,.50f,.21f,.42f,.24f,.32f,.31f})[cut];
   pitch-=lower*restAt;roll-=side*.28f*restAt;
   handHeight-=.094f*restAt;handYaw-=.11f*side*watch;
   reach+=.044f*watch-.023f*restAt;twist+=side*.12f*watch;
  }
  if(cut==0){
   float check=pulse(u,8,25,48),turnAway=ease(u,14,44);
   yaw0-=.35f*turnAway;
   twist+=.38f*check+.18f*turnAway;
   bend+=.092f*check+.073f*pulse(u,34,43,56);
   lean+=.063f*check;
   pitch+=.12f*rest+.29f*pulse(u,25,44,67);
   az+=.31f*rest-.36f*check;
   roll-=.51f*check;
   handHeight+=.122f*check;
   handYaw-=.21f*check;
  }
  if(cut==1){
   // Turn the steel out of the line of the retreating fighter.
   float release=ease(u,22,56);
   az+=.974f*release;
   handYaw+=.37f*release;
   pitch-=.186f*release;
  }
  if(cut==2){az-=.51f*rest;pitch-=.30f*rest;}
  if(cut==3){az+=.61f*rest;pitch+=.45f*rest;}
  if(cut==4){az+=.42f*rest;pitch+=.25f*rest;}
  if(cut==6){yaw0-=.38f*rest;az+=.51f*rest;pitch+=.27f*rest;}
 }
 // The captured guard arcs share one phase with the pelvis. Allow the
 // scripted alignment and pommel constraints to own the final approach.
 if(!rival&&cut<7){
  StageStroke s=stageDuel(cut,u);
  float arc=(1-ease(u,-13,-3))+ease(u,5,17);
  // Keep the straight thrust linear and avoid adding a second spin.
  if(cut==4||cut==5)arc*=.27f;
  if(cut==0)arc*=.70f;
  stageGrip(s,arc,1,&handYaw,&handHeight,&reach,&roll,&pitch,&az);
 }
 // Cross the blades in a shared plane before breaking the guard.
 // Timing is shared with cutBeat. Approach, compress for four
 // presentations, unload through the arms, then lose blade contact.
 int pass=t<=31?0:t<=53?1:2;
 int active=cut!=7&&(!pass||(pass==1&&(cut==3||cut==6))||(pass==2&&cut==6));
 float beat=pass==0?firstBind():pass==1?41:63,elapsed=t-beat;
 float sign=pass==1?-side:side;
 float lead=pass==0?((float[]){-13,-9,-11,-15,-8,-12,-10,-14})[cut]:-9.f;
 float leave=pass==0?((float[]){13,10,14,12,16,11,15,15})[cut]:pass==1?10.f:9.f;
 float engage=active?ease(elapsed,lead,0):0;
 float lock=engage*(1-ease(elapsed,3,leave));
 float sink=active?pulse(elapsed,-4,3,leave):0;
 float press=active?pulse(elapsed,0,3,leave):0;
 float castOff=active?pulse(elapsed,3,6,leave):0;
 float pullBack=active?pulse(elapsed,lead,lead*.51f,0):0;
 // Distinct opening guards. Meet in the same place, then release.
 float open=1-ease(t,0,firstBind());
 az+=open*((float[]){-.56,1.08,-.86,.54,-.67,.81,-.95,0})[cut]*(rival?-.8:1);
 pitch+=open*((float[]){.62,-.57,-.74,.42,.88,-.53,.76,0})[cut];
 bend+=open*((cut==2||cut==5)?.17:.04);
 // Wind through the shoulder before accelerating the sword. On
 // the second beat the defender takes the initiative.
 int leads=(pass==1||(!pass&&(cut==1||cut==4||cut==6)))?!rival:rival;
 if(!pass&&cut<7){
  // Harith descends, Zahra slips, Nadir scoops, Soraya switches
  // shoulders, Bashir braces, Khalid crosses low, Zahir feints.
  float prepare=1-ease(t,3,firstBind());
  float turn=((float[]){.14,-.49,.33,-.38,.044,.58,-.29})[cut];
  float height=((float[]){.27,-.16,-.22,.24,-.091,-.19,.21})[cut];
  float attack=leads?1.f:-.57f;
  handHeight+=height*attack*prepare;
  twist+=turn*prepare*attack;
  handYaw+=turn*prepare*.61f*attack;
  roll+=turn*prepare;
  reach-=.086f*prepare;
  // Torso starts first. The blade stays back, turns the corner, then
  // extends as the planted foot accepts the load.
  float gather=pulse(elapsed,-14,-8,-2),drive=pulse(elapsed,-8,-2,3);
  float sideWind=turn*(leads?1.f:-.42f);
  twist+=sideWind*(.41f*gather-.23f*drive);
  lean+=attack*(.066f*drive-.035f*gather);
  pitch+=height*(leads?1.1f:-.73f)*pulse(elapsed,-11,-5,0);
  az+=sideWind*(.48f*pulse(elapsed,-10,-5,0)-.22f*castOff);
  reach+=attack*(.038f*drive-.061f*gather);
 }
 float force=leads?1.f:-1.f;
 float lift=pass?.26f:((float[]){.192,.022,-.172,.153,-.15,-.094,.089,0})[cut];
 az+=sign*force*.49f*pullBack;
 roll+=sign*(rival?-.46f:.46f)*lock-.23f*castOff;
 handYaw+=sign*force*.24f*pullBack;
 pitch+=.21f*pullBack*(leads?1.f:-1.f);
 lean-=.062f*pullBack;
 bend+=.057f*pullBack;
 // Compose the two actors' intentions before either contact is pinned.
 Cue move=exchangeAt(rival,t);
 bend+=move.dip;
 twist+=move.turn*.68f;lean+=move.extend*.55f;
 handYaw+=move.grip;handHeight+=move.lift;reach+=move.extend;
 az+=move.edge;pitch+=move.tilt;roll+=move.roll;
 // The left wrist follows the ribs through the passing cut in the veil duel.
 if(!rival&&cut==1){
  float draw=pulse(t,59,71,83);
  handYaw+=.36f*wrap(twist-handYaw)*draw;
  reach-=.042f*draw;
  az+=.102f*wrap(twist-az)*draw;
 }
 // Parry into a particular line. Move from the trailing waist,
 // across the outside shoulder and into extension. Recover the point
 // after the hips have stopped. Keep the contact windows solver-owned.
 if(cut<7&&t<h-2){
  static const struct Chamber {float turn, height, cutAngle,blade,low;} bank[]={
   {-.57,.32,.63,-.74,.085},{.42,-.22,-.48,.59,.129},
   {-.44,.33,.51,-.86,.072},{.61,.21,.38,.67,.123},
   {-.41,-.13,.12,-.44,.148},{.65,.19,.40,.52,.16},
   {-.62,.32,.64,-.71,.126}};
  struct Chamber a=bank[cut];
  float chamber=1-ease(t,1,firstBind()-1);
  // Each crossing owns its unwind. The lookup of the next captured
  // prop pair advances at ticks 32 and 54, well before the previous
  // parry has finished turning. Keep the old shoulder motion alive.
  int beat0=firstBind(),second=cut==3||cut==6;
  int prev=cut==6&&t>=66?2:second&&t>=44?1:0;
  float offset=t-(prev==0?beat0:prev==1?41:63);
  float unwind=pulse(offset,3,10,prev?17:20)*(1-ease(u,-14,-4));
  if(prev==0&&second)unwind*=1-ease(t,30,40);
  if(prev==1&&cut==6)unwind*=1-ease(t,52,62);
  // Safiya is already reversing into the final sweep as she
  // disengages. Another full wind here doubles the counter-turn.
  if(cut==3&&prev==1)unwind*=.12f;
  int winding=toucheRivalLeads[toucheIndex(prev)]==rival;
  float guard=winding?1.f:-.72f;
  float torque=guard*(chamber-.77f*unwind);
  twist+=a.turn*torque;
  yaw0+=.32f*a.turn*torque;
  handYaw+=a.turn*.69f*torque;
  handHeight+=a.height*torque;
  pitch+=a.cutAngle*torque;
  az+=a.blade*torque;
  bend+=a.low*(winding?.5f:1.f)*(chamber+.59f*unwind);
  lean+=.061f*unwind-.043f*chamber;
  roll-=a.turn*.81f*torque;
 }
 // Clear a path for the blade by leading the release through the other
 // actor. Without this preparation the blade can snag on an elbow or
 // shoulder, forcing a sharp change of direction under the clearance solve.
 if(rival&&u>-11&&u<17){
  float release=pulse(u,-11,3,17);
  if(cut==2)handHeight-=.14f*release; // Nadir tucks under the rising edge.
  if(cut==4)handYaw-=.32f*release;    // Bashir parries wide of the point.
  if(cut==5){                        // Khalid tries to slip the turning cut.
   bend+=.09f*release;
   lean-=.23f*release;
   twist-=.22f*release;
  }
 }
 // Preserve the line won in this particular exchange. A common neutral
 // guard at the end erased the difference between a pass, a stop thrust
 // and a salute. Carry the successful line into the cut instead. These
 // poses take over AFTER the contact window and the captured strike.
 if(cut<7&&!rival&&u>12){
  // Times relative to impact. Euler angles in the pelvis frame. The
  // bend is the loaded knee, gripY is measured before subtracting bend.
  static const struct Release {
   int take,arrive;
   float bend,lean,shoulder,handYaw,gripY,reach,az,pitch,roll;
  } finish[7]={
   // Harith: shelter below an elevated strong, with a hanging point.
   {27,63, .102,.106,.19, .18,1.39,.523, .66,-.31,.22},
   // Zahra: recover the guard on the outside of the passing shoulder.
   {35,71, .045,.051,.33, .26,1.263,.417, .11,.498,.51},
   // Nadir: follow the seated fighter to a low, extended line.
   {28,64, .211,.173,-.26,-.37,1.22,.494,-.976,-.17,-.26},
   // Safiya: keep the returning cut above the drowned line.
   {24,62, .096,.065,-.41,-.49,1.39,.484,-.32,.38,-.38},
   // Bashir: pull the elbow home before setting the point a second time.
   {18,62, .123,.123,.09, .13,1.33,.469, .80,-.224,.11},
   // Khalid: brake low and bring the blade back to a high diagonal guard.
   {31,71, .049,.094,.30, -.21,1.24,.46,-.39,.32,.65},
   // Zahir: draw the hilt towards the chest and give a final salute.
   {40,83, .027,.013,.14,.353,1.19,.363,.011,.86,.21}
  };
  const struct Release *f=finish+cut;
  float legs=ease(u,f->take-5,f->arrive-8);
  float ribs=ease(u,f->take-3,f->arrive-5);
  float wrists=ease(u,f->take,f->arrive);
  float tip=ease(u,f->take+2,f->arrive+5);
  // An exhalation after the arrest keeps the arms connected to the ribs.
  float breath=ease(u,f->arrive-4,cuts[cut].end-h);
  bend+=(f->bend-bend)*legs+.013f*breath;
  lean+=(f->lean-lean)*ribs+.027f*breath;
  twist+=(f->shoulder-twist)*ribs;
  handYaw+=(f->handYaw-handYaw)*wrists;
  reach+=(f->reach-reach)*wrists+.014f*breath;
  handHeight+=(f->gripY-handHeight)*wrists-.022f*breath;
  roll+=(f->roll-roll)*tip;
  az+=(f->az-az)*tip;
  pitch+=(f->pitch-pitch)*tip-.054f*breath;
  if(cut==5){
   // Hold a half breath as the other fighter tries to stand.
   // Let the torso finish the turn before the elbows come home.
   float catch=pulse(u,29,48,74),lower=ease(u,61,90);
   lean+=.057f*catch+.037f*lower;
   bend+=.009f*catch+.003f*lower;
   twist-=.131f*catch+.079f*lower;
   handYaw-=.087f*pulse(u,34,54,80);
   reach+=.038f*catch+.015f*lower;
   handHeight-=.04f*lower;
   // As Khalid catches his weight, Zayd tucks the elbows against the
   // ribs. Let the point describe a low arc before coming up to guard.
   float draw=pulse(u,23,43,65),carry=pulse(u,28,45,65);
   // Let the lead shoulder reverse first, then soften the high
   // guard once the opponent's last effort subsides.
   float arrest=pulse(u,33,44,62),rest=ease(u,70,93);
   lean+=.041f*arrest-.029f*rest;
   twist+=.107f*draw-.064f*rest;
   handHeight+=.024f*pulse(u,61,72,90)-.031f*rest;
   reach-=.027f*rest;
   handYaw+=.165f*draw;
   reach-=.113f*draw;
   handHeight-=.040f*draw;
   roll-=.32f*carry;
   az+=.528f*carry;
   pitch+=.221f*pulse(u,23,33,46)-.272f*pulse(u,34,47,70);
   pitch-=.205f*ease(u,67,94);
  }
 }
 // The sword rolls outward around the grip as the leading elbow gives.
 if(cut==0&&rival&&u>0){
  float fall=pulse(u,1,11,28);
  float drag=pulse(u,0,7,21);
  pitch-=.24f*fall;
  az+=-.16f*fall;
  handHeight-=.105f*drag;
  handYaw+=.06f*drag;
  roll+=.04f*fall;
 }
 // Keep the first draw on the same side of the arm solver's reach limit.
 if(cut==0&&!rival&&t<10)handHeight+=.21f*(1-ease(t,0,10));
 PairMark recorded=pairedMotion(rival,t);
 Shift3 take=takeAt(rival,t);
 bend+=take.sink;lean+=take.lean;twist+=take.turn;
 handHeight+=take.lift;handYaw+=take.sweep;reach+=take.reach;
 roll+=take.roll;
 // After the pressure breaks, one fighter opens the line while the
 // other recovers. Neither sampled window reaches the next contact.
 if(cut<7){
  float begin=firstBind()+3,end=(cut==3||cut==6)?39:cuts[cut].hit-5;
  Shift3 q=partingTake(cut,rival,(t-begin)/(end-begin));
  lean+=q.lean;twist+=q.turn;
  handHeight+=q.lift;handYaw+=q.sweep;reach+=q.reach;
  roll+=q.roll;
 }
 // Rain Court. Nadir folds the hilt back by his ear, point lagging,
 // then commits down the vacated line. Zayd reads the shoulder,
 // ducks inside the descending cut and uncoils through the riposte.
 if(cut==2){
  if(rival){
   float chamber=pulse(t,19,31,43),drive=pulse(t,31,41,52);
   handHeight+=.260f*chamber-.061f*drive;
   reach-=.087f*chamber-.059f*drive;
   pitch+=.28f*pulse(t,23,33,41)-.19f*pulse(t,35,43,51);
   lean-=.064f*chamber-.068f*drive;
   twist+=.21f*chamber-.13f*drive;
  }else{
   float slip=pulse(t,26,37,49),turn=pulse(t,34,46,56);
   handYaw-=.232f*slip-.124f*turn;
   twist-=.17f*slip-.08f*turn;
   lean+=.045f*slip;
   pitch-=.117f*slip;
  }
 }
 bend+=.0001f*recorded.load;
 lean+=.0001f*recorded.lead;
 handHeight+=.000037f*recorded.pitch;
 V hand=rise(along(pos,dir(yaw0+handYaw),reach),handHeight-bend);
 V axis=add(mul(dir(yaw0+az),cosf(pitch)),mul(up,sinf(pitch)));
 // Khalid projects the hilt through the pivot before drawing back.
 // Keep the near wrist out of the folded elbow's swivel singularity.
 if(cut==5&&rival)hand=along(hand,v(.055f,0,.105f),pulse(t,29,40,53));
 if(lock>0){
  V target=meetAt(t);
  float facing=rival?-1.f:1.f;
  float extension=.48f+force*(.045f*press-.063f*castOff);
  float level=1.177f+lift+(rival?.042f:-.044f)-.041f*press;
  V base=rise(along(pos,dir(rival?PI:0),extension),level);
  base.x-=facing*sign*(.18f+.043f*press);
  base.x+=.038f*sign*castOff;
  hand=between(hand,base,lock);
  V toward=unit(sub(target,base));
  axis=bindArc(axis,toward,dir(PI*.5f),lock);
  float brace=-sign*(.202f+.087f*force*press);
  twist+=(brace-twist)*lock;
  twist+=sign*.236f*castOff*force;
  bend+=(.073f-bend)*lock+.071f*sink;
  lean+=(.091f-lean)*lock+.060f*force*press-.073f*force*castOff;
  // Peel away from the opposite blade before winding back up.
  axis=unit(rise(along(axis,v(1,0,0),facing*sign*.33f*castOff),force*-.23f*castOff));
 }
 // Curve compensation keeps the edge on the shared contact point.
 float pin=rival?0:pulse(u,-10,0,11);
 V target=pin>0?impactAt():meetAt(t);
 int kind=weaponFor(rival?fallen:0);const Temper*steel=steels+kind;float align=max(pin,lock);
 if(active)touchePose(rival,pass,elapsed,pos,&hand,&axis,&twist,&bend,&lean,&align);
 if(active){
  StageStroke strike=partnerStroke(rival,t);
  // Share chest rotation with the thoracic solve in phrasing.h.
  // Wrist roll is free about the grip axis even at blade contact.
  twist+=strike.amount*(.53f*strike.chest-.40f*twist);
  roll+=strike.amount*.57f*strike.roll;
 }
 if(align>0){
 V delta=sub(target,hand);
 float gap=len(delta);
 if(pin>0&&gap>steel->length+.13f)hand=along(hand,unit(delta),min(.13f,gap-steel->length-.13f)*pin);
 V chord=unit(sub(target,hand));
 float w=clamp((len(sub(target,hand))-.143)/steel->length,0,1);
 V side0=unit(cross(chord,up)),n=add(mul(cross(side0,chord),cosf(roll)),mul(side0,-sinf(roll)));
 axis=bindArc(axis,unit(along(chord,n,-steel->curve*w*w/max(.01,gap))),dir(PI*.5f),align);
 }
 // After the pass, carry the guard down past the trailing hip
 // before turning out. Keep both hands clear as the ribs unwind.
 if(cut==1&&!rival){
  float passHip=pulse(t,52,66,83);
  hand=rise(along(hand,dir(yaw0+twist+PI/2),.15f*passHip),-.16f*passHip);
  axis=unit(rise(axis,.315f*passHip));
  twist-=.26f*passHip;
 }
 V sideV=unit(cross(axis,up));sideV=add(mul(sideV,cosf(roll)),mul(cross(sideV,axis),sinf(roll)));
 // Harith steadies the tip just above the floor after the knee touches.
 // Move both wrists around that mark, preserving the sword length.
 if(cut==0&&rival&&u>36){
  V toe=stagePoint(-1.288f,.173f,.060f);
  V d=unit(sub(toe,hand));
  float a=steel->length+.143f,b=steel->curve;
  float w=ease(u,36,51);
  V swing=unit(between(axis,d,w));
  sideV=unit(along(sideV,swing,-dot(sideV,swing)));
  V n=unit(cross(sideV,swing));
  axis=unit(along(mul(swing,a),n,-b*w));
  hand=between(hand,along(toe,d,-hypotf(a,b)),w);
 }
 // Keep the hilt outside the bent knee as the shoulder rolls forward.
 if(cut==2&&rival&&u>32){
  float settle=ease(u,32,59);
  V rest=v(-.160f,.270f,-1.498f);
  V toe=add(rest,v(-.985f,.074f-rest.y,.58f));
  V swing=unit(between(axis,unit(sub(toe,rest)),settle));
  sideV=unit(along(sideV,swing,-dot(sideV,swing)));
  V n=unit(cross(sideV,swing));
  axis=unit(along(mul(swing,steel->length+.143f),n,-steel->curve*settle));
  hand=between(hand,rest,settle);
 }
 Pose p={hand,axis,sideV,cross(sideV,axis),twist,bend,lean,kind};
 return (Acting){pos,yaw0,drop,p};
}
// Screen direction stays fixed as the pass changes sides. Use the rose
// as the centre of the overheads, then cut to the planted foot on release.
static void directShot(V *look,float *az,float *rad,float *el){
 const LastCut *s=cuts+cut;
 float u=age-s->hit,t=ease(age,0,s->end),pull=ease(u,10,s->end-s->hit);
 V a=cuePosition(0,age),b=cuePosition(1,age);
 float lock=pulse(age,-1,16,35),close=pulse(u,-25,1,35);
 float pass=yaw(sub(b,a)),release=ease(u,4,48);
 *look=rise(between(a,b,.50f),.95f);
 *az=s->orbit+s->arc*t;
 *rad=3.01f-.62f*lock-.57f*close+.21f*pull;
 *el=s->tilt-.12f*t;
 switch(cut){
 case 0: // Hold the horizon and let the descending arm lead the tilt.
  // Recover the side view before the guard sweeps down. Otherwise
  // the other blade projects through the head several ticks after impact.
  *az=-1.57f-.10f*t+.27f*close*(1.f-.92f*ease(u,6.f,21.f));
  *el=.16f-.135f*close;
  *rad=3.14f+.18f*pulse(u,-30,-11,8);
  look->y+=.20f*(1-ease(age,0,13))+.33f*pulse(u,-30,-11,13)+.16f*pulse(u,-6,4,14)-.32f*ease(u,8,28);
  break;
 case 1: // A low travelling two-shot. Pan around the passing foot.
  *az=-1.28f+pass-.39f*release;
  *el=.13f+.35f*ease(u,-18,17)-.075f*pull;
  *rad=3.09f+.39f*pulse(u,-6,17,71);
  break;
 case 2: { // Rise with Zayd's blade. Hold Nadir on the left during his fall.
  float lift=ease(u,-9,32);
  *az=1.72f-.405f*lift+.065f*pull;
  *el=-.14f+.669f*lift-.29f*ease(u,33,80);
  *rad=3.07f+.64f*lift;
  look->y+=.17f*pulse(u,-19,0,25);
  break;
 }
 case 3: // Follow the mirror high, reverse the sweep at the second bind.
  *az=-1.85f+.67f*ease(age,25,62)-.36f*release;
  *el=.48f+.42f*ease(age,15,55)-.83f*release;
  *rad=3.29f+.69f*pulse(u,-32,-7,40)+.31f*pulse(u,-26,-13,1);
  break;
 case 4: { // Drift along the retreat, arriving at sword height with the point.
  float retreat=ease(u,-12,40);
  *az=1.97f-.22f*lock-.46f*retreat-.25f*pull;
  *el=.10f-.16f*retreat+.18f*pull;
  *rad=3.44f-.12f*retreat+.28f*pull;
  look->y+=.13f*(1-release)+.10f*pulse(u,-7,4,18);
  break;
 }
 case 5: { // Keep both torsos in view throughout the passing turn.
  float orbit=ease(u,12,59);
  *az=-1.93f+.95f*ease(u,-23,14)+orbit*(1.197f-.107f*pull);
  float high=.29f-.154f*ease(u,-29,-6)+.25f*ease(u,2,20);
  *el=high+orbit*(.203f-.128f*pull-high);
  *rad=3.25f+.11f*close-.04f*orbit;
  *look=along(*look,dir(*az),-.12f*ease(u,-6,9)*(1-orbit));
  break;
 }
 case 6: { // Descend through the final parry and settle before contact.
  float rise=ease(age,8,46),fall=ease(u,-41,1);
  *el=.09f+.44f*rise-.575f*fall+.21f*pull;
  *az=1.13f+.736f*rise-.39f*fall+.32f*pull;
  *rad=3.51f-.29f*fall+.11f*pull;
  look->y+=.21f*pulse(u,-19,0,20);
  break;
 }
 default:look->y=1.17f-.13f*pull;break;
 }
 // Frame the raised blade before the first advance and allow room
 // for the recoiling point above the rival's shoulder at contact.
 float headroom=((float[]){.303f,0,0,.186f,.215f,0,.306f,0})[cut];
 look->y+=headroom*(1-ease(age,4,16));
 if(cut==0||cut==2||cut==6)look->y+=.076f*pulse(u,-8,3,13);
 if(cut==0||cut==3||cut==6)*rad+=.213f*pulse(u,-26,-15,-4);
 if(cut==1)*rad+=.24f*pulse(u,27,42,63);
 // Follow the low returns with a restrained tilt. Keep the tips clear
 // of the letterbox and captions even on the two overhead passes.
 if(cut==0)look->y-=.223f*pulse(u,17,35,61);
 if(cut==1)*rad+=.23f*pulse(u,-3,10,26);
 if(cut==3)look->y-=.266f*pulse(u,1,20,46);
 if(cut==4)look->y+=.091f*pulse(u,-9,3,16);
 if(cut==5)*rad+=.40f*pulse(u,-6,15,33);
 // Motivate each camera move with the opponent's attack line.
 // Come out of the exchange on the same side of the crossing axis.
 if(!calm&&!assist&&cut<7){
  float open=ease(age,0,firstBind()+12);
  float move=1-ease(age,firstBind()+3,firstBind()+29);
  float angle=((float[]){-1.92f,-1.62f,1.415f,-1.16f,.74f,-1.13f,2.14f})[cut];
  float height=((float[]){.186f,.64f,-.16f,.22f,.76f,.22f,0.f})[cut];
  float pan=((float[]){.49f,.26f,.24f,-.48f,.88f,-.31f,-.57f})[cut];
  // Let the high view over the bell keeper descend through the retreat.
  float turn=cut==4?1-ease(age,firstBind()+3,firstBind()+39):move;
  *az+=wrap(angle+pan*open-*az)*turn;
  *el+=(height-*el)*turn;
  // The lens already pushes in for the bind. Reserve headroom for
  // the rising tips and avoid a second dolly in the opposite direction.
  float span=((float[]){4.04f,3.23f,2.93f,3.46f,3.12f,3.29f,3.69f})[cut];
  *rad+=(span-*rad)*move;
  look->y+=(1.055f+.106f*open+headroom-look->y)*move;
  // Lift just above the near shoulder at contact. Retain the low
  // horizontal sword crossing and the high reverse on the fall.
  if(cut==2){
   float lead=pulse(age,0,16,40);
   *az+=.145f*lead;*el+=.154f*lead;
   look->y+=.045f*lead;
  }
  // Leave the second bind high. Descend for the actual shoulder cut.
  if(cut==3){
   float show=ease(u,-18,-3)*(1-ease(u,5,28));
   *el-=.44f*show;*az+=.19f*show;*rad-=.52f*show;
  }
  // Let the prince clear the near hand before the passing strike.
  if(cut==5){
   *az+=.40f*ease(u,-32,0)*(1-ease(u,9,57));
   *el+=-.30f*pulse(u,-20,0,26);
  }
  // Compose for the longest line of each stroke. Anticipate high
  // extensions with the lens, then settle at the lower guard.
  switch(cut){
  case 0:
   look->y+=.25f*(1-ease(age,0,14))+.19f*pulse(u,-28,-10,7);
   break;
  case 1:
   *rad+=.45f*pulse(u,-10,16,44);
   look->y+=.14f*pulse(u,8,22,44);
   break;
  case 2: {
   float arc=pulse(u,-12,19,47);
   look->y+=.41f*arc-.18f*ease(u,35,64);
   *rad+=.61f*arc;
   break;
  }
  case 5:
   look->y+=.26f*pulse(u,-16,0,14);
   *rad+=.45f*ease(u,26,55);
   break;
  case 6:
   *rad+=.34f*pulse(u,-44,-10,35);
   look->y+=.19f*pulse(u,-33,-14,-1)-.24f*pulse(u,2,16,40);
   break;
  }
  // Keep the action large as the characters separate.
  *rad-=.32f*(1-move)*pulse(u,-22,12,73);
  *rad-=.19f*ease(u,34,74);
 }
 // Brief mechanical recoil follows the cut normal. It decays before
 // the wider aftermath. Assist retains the framing without the kick.
 float jolt=(calm?0.f:assist?.14f:.61f)*(pulse(u,-1,2,9)-.37f*pulse(u,3,8,15));
 *rad+=.092f*jolt;look->y-=.034f*jolt;
}
static void cutBeat(void){
 int u=age-cuts[cut].hit;
 if(cut!=7&&(age==firstBind()||((cut==3||cut==6)&&age==41)||(cut==6&&age==63))){
 fx(2);cueSteel(FINISH_STOP,cut+age/11);bindSpray(meetAt(age),dir(0));}
 if(u==-10){cueAir(AIR_HEAVY);fx(cut==4?8:9);}
 if(!u){cueAir(BREAKER);thump(2);fx(10);glintBegin=slot;glintFrame=frame;
 contactOrigin=impactAt();scatter(contactOrigin,cuts[cut].col,43);}
 if(u==3&&(cut==4||cut==6))fx(3);
 if(u==31)fx(11);
}

// Localized finishing effects, tied to impact time and the moving edge.
static void finishingLight(){
 int t=age-cuts[cut].hit,c=cuts[cut].col;
 
 // The first contact is deliberately clean. Shorten only the
 // cosmetic spray. Keep the simulation RNG and slot order identical.
 if(t==0&&glintFrame==frame){
  contactOrigin=finishContact();
  loop(k,43){
   Spark *s=sparks+(glintBegin+k)%350;
   s->p=contactOrigin;s->life=k%3?0:min(s->life,12);
   s->vel=mul(s->vel,.57f);
  }
 }
 // A short fan of hot filings follows the point of contact.
 if(!calm&&t>=0&&t<18&&glintFrame==frame-t){
  float u=t/18.f;
  loop(i,17){
   V d=unit(rise(dir(i*2.39996f),.24f+.86f*sinf(i*7.79f)));
   V a=rise(along(contactOrigin,d,(1-(1-u)*(1-u))*(.41f+.157f*(i%5))),-.53f*u*u);
   V b=along(a,d,-.13f*(1-u)),w=mul(top,.013f*(1-u));
   plane(a,add(b,w),along(b,d,-.09f),sub(b,w),zero,i%3?c:WHITE,222*(1-u));
  }
 }
 if(cut==1||cut==5){
 for(int j=1;j<=8;j++){
  float moment=age-j*2;
  if(moment<cuts[cut].hit-10||moment>cuts[cut].hit+24)continue;
  V a=cuePosition(0,moment),b=cuePosition(0,moment+2);
  plane(rise(a,.14),rise(b,.14),rise(b,1.34),rise(a,1.34),zero,c,36-j*4);}}
}

// Weight travels into a crossing, then away from it. This runs before
// the ankle solver and leaves the two world-space hilts and marks alone.
// Coordinates are the duel floor axes. A few cuts pivot across the line,
// so using the chest direction here would push the wrong knee sideways.
static void crossingLoad(int rival,int tick,V *hip,V *neck){
 int pass=tick<=31?0:tick<=53?1:2,clip=toucheIndex(pass);
 if(clip<0)return;
 int t=tick-(pass==0?firstBind():pass==1?41:63);
 float out=pass?10:13;
 if(t< -7||t>=out)return;
 // Long lunges need a firmer brake, low cross-cuts a smaller dip.
 static const float travel[]={.089,.073,.052,.082,.046,.067,.063,.052,.044,.050};
 static const float flex[]={.072,.064,.060,.074,.049,.054,.067,.049,.052,.039};
 static const float lane[]={-.023,.020,-.031,.034,-.014,.027,-.030,.014,-.017,.024};
 int strike=toucheRivalLeads[clip]==rival;
 float charge=pulse(t,-7,2,out);
 float give=pulse(t,0,pass?4:5,out);
 float meet=pulse(t,-6,0,6);
 float transfer=strike?charge:.30f*meet-give;
 float fore=travel[clip]*transfer;
 float dip=strike?(.018f*meet-(clip==0||clip==4?0:.015f)*give):flex[clip]*give-.016f*meet;
 float side=lane[clip]*(strike?charge:-give);
 // Transfer lateral momentum along the incoming edge, independent
 // of the grip constraint. The defender catches it in the shoulders,
 // the attacker checks back, and only then does the pelvis settle.
 int attacker=toucheRivalLeads[clip];
 V incoming=sub(toucheVector(clip,0,8),toucheVector(clip,0,2));
 incoming=along(incoming,sub(toucheVector(clip,3,8),toucheVector(clip,3,2)),.62f);
 incoming=toucheWorld(attacker,incoming);
 float carry=clamp(incoming.x,-.45f,.45f);
 float catchBeat=pulse(t,-1,3,out-2),recoil=pulse(t,3,7,out);
 neck->x+=carry*(strike?-.054f:.075f)*(catchBeat-.41f*recoil);
 side+=carry*(strike?-.026f:.041f)*give;
 float z=rival?1:-1;
 *hip=add(*hip,v(side,-dip,z*fore));
 // The defender's pelvis moves back first. Keep the sternum over
 // the guard while the back knee accepts the load.
 *neck=add(*neck,v(.42f*side,-.91f*dip,z*fore*(strike?.25f:.20f)));
}
