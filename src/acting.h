// The inner brow can rise against a knit. Pressure rolls the lower lip
// in during a pause. Side is signed and independent of the eyebrow lead.
typedef struct {float inner,pressure,side,cheek,breath;} Inflection;
static float heldBeat(float t,float in,float on,float off,float out){
 return ease(t,in,on)*(1-ease(t,off,out));
}
// These accents travel with the recorded syllable even if playback
// runs a little behind the head turn. The listener stays on scene time.
static void spokenAccent(int line,int tick,float *smile,float *raise,float *bias,
                         float *wide,float *open,float *round,Inflection *face){
 float t=tick;
 if(line==1){
  // He checks the sign with a knitted brow. One side releases on
  // "I knew" and the cheek leads the corner of the smile on "alive".
  float count=heldBeat(t,0,9,26,43);
  float knew=heldBeat(t,61,72,82,96);
  float alive=heldBeat(t,95,112,122,139);
  *raise+=.36f*count+.27f*knew+.16f*alive;
  *bias+=.38f*count-.27f*knew+.31f*alive;
  *wide+=.28f*count+.31f*knew;
  face->inner+=.38f*count+.47f*alive;
  face->side+=.36f*alive;
  face->cheek+=.21f*alive;
  // The pause between "turns" and "I" starts as a held breath.
  // Hold the corners down through "knew" and release into "alive".
  float hold=heldBeat(t,41,50,58,67);
  face->pressure+=.22f*hold*(1-face->pressure);
  *smile+=.095f*alive-.09f*count-.15f*knew+.18f*hold;
  face->cheek*=1-.39f*knew;
  *round+=.11f*heldBeat(t,0,6,12,18);
 }else if(line==2){
  // She catches her breath, lets the initial smile slip away on
  // "you'd", then lets it come back on the second m of "remember".
  float first=heldBeat(t,0,8,14,22);
  float doubt=heldBeat(t,22,32,42,54);
  float reply=heldBeat(t,49,63,78,102);
  // Keep the doubt through the first contact and let the
  // second syllable carry the smile, one cheek arriving first.
  float hesitate=heldBeat(t,24,34,49,60);
  *smile+=.04f*first-.31f*doubt+.12f*reply-.32f*hesitate;
  face->cheek*=1-.64f*hesitate;
  face->pressure+=.18f*hesitate;
  face->side-=.36f*doubt+.32f*reply;
  face->inner+=.47f*doubt+.35f*reply;
  *raise+=.32f*first+.22f*doubt;
  *bias+=.34f*doubt-.36f*reply;
  *wide+=.18f*doubt+.21f*reply;
  *open*=1-.18f*doubt;
 }
}
// Key the performance independently of the recorded vowel track. The
// changing head angle steers the eyes back to the partner in headModel.
// Each row is a pose, with jaw pressure and breath independent of opening.
enum { RAISE,INNER,UNEVEN,WIDE,KNIT,CHEEK,SMILE,LEAD,PRESS,BREATH,CHANNELS };
typedef struct { int tick; short v[CHANNELS]; } ReunionKey;
static const ReunionKey zaydLine[]={
 // Face only. Percent, independent of the neck and the vowel track.
 // Count on the hand. Keep the brow furrowed through the blink.
 {95, {  0, 0, 0, 0, 0, 0, 0,  0, 0, 0}},
 {115,{ 46,40,31,57,17, 0,-8, 20,47,53}},
 {125,{ 37,57,10,31,33, 0,-9, 34,15,61}},
 {143,{ -8,14,-29,-29,91, 7,-27,-30, 0,0}},
 {156,{  8,23,-27,-15,79, 2,-33,-36,10,0}},
 // He catches her looking at him. He holds the next word for a breath.
 {166,{ 50,58,-13,61,34, 0,-32,-23,79,5}},
 {174,{ 69,113, 5,80,17,0,-26,2,90,12}},
 {185,{ 72,108,38,72,14,15,-6,47,23,51}},
 {195,{ 39,79,39,45,21,24, 7,52,0,30}},
 {207,{ 11,61,-8,19,13,22,4, 4,12,6}},
 {217,{ 25,78,-34,56,17,18,-6,-5,4,0}},
 // Anticipate the vowel in the cheek. Settle the chin after "alive".
 {226,{ 48,54,-41,53, 4,60,25,-46, 3,6}},
 {235,{ 15,21,-7,29, 0,104,71,-41,0,0}},
 {244,{ 16,12, 9,43,-8,118,87,-23,14,3}},
 {255,{ 18,26,17,42,-13,91,63,-27,54,22}},
 {293,{ 11,21,19,42,2,18,8,4,27,22}},
 // Silent reply. Let her finish before he nods.
 {339,{-18,-22,14,24,14, 3,-11,-33,76, 1}},
 {348,{ 28,37,15,57, 8,17,-4,-24,82, 3}},
 {354,{ 59,78,-27,70, 3,55,23,-16,45,10}},
 {363,{  0,15,-8,33,-4,94,71,38,20,24}},
 {371,{-18,10,18,28, 0,108,81,32,17,19}},
 {382,{ 22,27,11,53, 0,84,63,5,22,47}},
 {398,{ 11,17,2,41, 0,61,47,-17,37,16}},
 {461,{0,0,0,0,0,41,29,0,0,0}}
};
static const ReunionKey laylaLine[]={
 // Tension in the bell hand, then attention on his arrival.
 {0,  {0,0,0,0,0,0,0,0,0,0}},
 {38, {0,27,0,0,94,0,-32,0,0,0}},
 {53, {6,22,0,0,83,0,-30,0,0,0}},
 {86, {58,48,0,80,0,37,-14,-36,55,61}},
 {108,{58,51,2,80,0,37,-14,-36,0,59}},
 {135,{40,40,29,56,0,30,28,-21,0,0}},
 {205,{0,0,0,0,0,0,0,0,0,0}},
 // See the hand. Eyes return to him before the head does.
 {248,{21,56,-18,32, 8,28,5,-32,73,79}},
 {260,{-3,45,-23,15,38,11,-12,-31,31,63}},
 {269,{13,61,-14,14,28,9,-19,-18,4,16}},
 {277,{67,93,38,40,42, 5,-18, 9,0,6}},
 {285,{59,89,16,52,16,15, 7,18,0,0}},
 // She briefly smiles at the memory. Then the brow drops and the
 // lips meet twice for "remember". No head bounce on the consonants.
 {293,{11,32,9,12,0,72,30,-41,0,0}},
 {300,{-16,7,-13,6,0,101,61,-38,5,0}},
 {307,{-19,8,-16,9, 0,76,39,-11,18,0}},
 {314,{17,29,14,18,-7,43,31,23,10,0}},
 {321,{53,58,27,65,-8,64,47,38,0,8}},
 {331,{19,23, 6,39,-18,99,79,14,13,7}},
 {340,{-3,14,-6,14,-16,108,80,-13,7,8}},
 // Listen for the gesture back, then answer him before following the lights.
 {351,{21,38,-24,63, 0,55,32,-24,49,0}},
 {360,{13,41,-18,37, 8,57,38,-9,52,13}},
 {371,{-7, 7, 8,28,-14,99,78,31,13,32}},
 {383,{ 9,37,22,56, 0,93,66,14,18,41}},
 {402,{45,44,0,66,0,0,23,0,0,68}},
 {459,{45,0,0,66,0,0,23,0,0,0}},
 {510,{45,0,0,66,0,32,23,0,0,0}}
};
static float keyVelocity(float a,float b){
 // A held face has a zero incoming tangent. Use a monotone harmonic
 // mean between moving keys so blinks and consonants never overshoot.
 return a*b>0?2*a*b/(a+b):0;
}
static void reunionLine(int girl,float t,float *v){
 const ReunionKey *k=girl?laylaLine:zaydLine;
 int last=(girl?sizeof laylaLine:sizeof zaydLine)/sizeof(*k)-1;
 int i=0;
 while(i<last-1&&t>k[i+1].tick)i++;
 float span=k[i+1].tick-k[i].tick;
 float f=clamp((t-k[i].tick)/span,0,1);
 loop(j,CHANNELS){
  float a=k[i].v[j],b=k[i+1].v[j],s=(b-a)/span;
  float left=i?keyVelocity(s,(a-k[i-1].v[j])/(k[i].tick-k[i-1].tick)):0;
  float right=i+1<last?keyVelocity(s,(k[i+2].v[j]-b)/(k[i+2].tick-k[i+1].tick)):0;
  v[j]=(.01f)*(a+(b-a)*smooth(f)+f*(1-f)*span*((1-f)*left-f*right));
 }
}
static Inflection portraitBeat(int cell){
 // Responses written in atlas order. The transition progresses through
 // attention, posture, then settleHands even when A is released early.
 static const Inflection reaction[9]={
  {-.43f,.43f,-.4f,.11f,.55f},{.15f,.29f,.9f,.36f,.15f},
  {.69f,.08f,.27f,.1f,.73f},{.73f,.28f,-.69f,.79f,.28f},
  {-.56f,.87f,-.46f,.19f,.55f},{.18f,.39f,.31f,.25f,.42f},
  {-.29f,.45f,-.87f,.32f,.14f},{.52f,.38f,.41f,.23f,.78f},
  {.64f,.26f,-.75f,.97f,.34f}};
 Inflection a=reaction[cell];
 float lead=max(0.f,attention-posture),late=max(0.f,posture-settleHands);
 a.inner=a.inner*posture+lead;
 a.pressure*=settleHands;
 a.side*=1.82f*late+.49f*posture;
 a.cheek*=settleHands;
 a.breath*=2.4f*lead;
 return a;
}

// One gesture per thought, in the collar frame. Eyes and jaw have their
// own faster cues. Nothing here translates the head away from the neck.
typedef struct {float pitch,turn,cant;} NeckCue;
static NeckCue reunionNeck(int girl,float t){
 if(girl){
  float brake=heldBeat(t,0,35,47,91);
  float hand=heldBeat(t,228,264,271,301);
  float meet=ease(t,53,110)*(1-ease(t,383,436));
  float city=ease(t,389,456);
  return (NeckCue){-.128f*brake+.092f*meet-.185f*hand+.120f*city,
      .30f*heldBeat(t,0,34,75,140)+.097f*hand+.154f*pulse(t,376,402,439),
      -.033f*heldBeat(t,276,311,347,395)};
 }
 float count=heldBeat(t,101,142,150,182);
 float meet=ease(t,86,125)*(1-ease(t,389,447));
 float reply=heldBeat(t,348,367,371,393);
 return (NeckCue){-.093f*meet-.117f*count-.084f*reply+.105f*ease(t,393,464),
     -.126f*count-.032f*meet,
     .023f*count-.030f*heldBeat(t,158,193,224,274)};
}
