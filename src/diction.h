// Dialogue tracks, in 400-sample intervals at 24 kHz, relative to the
// recorded line rather than wall time. Adjacent poses share a tangent
// at closure. The raw level still drives small changes inside a vowel.
typedef struct {int tick; float drop,round,wide,seal;} MouthMark;
static void articulate(int line,int count){
 static const MouthMark braid[]={
  {0,0,0,0,0},{5,.23,.02,.23,0},{10,.01,0,0,1},{13,0,0,0,1},
  {17,.29,.59,0,0},{25,.69,-.26,.74,0},{39,.34,-.19,.55,0},
  {49,.14,0,.3,0},{56,0,0,0,0},{69,.06,0,.06,0},{75,.45,.04,.11,0},
  {84,.85,-.04,.16,0},{97,.61,.58,0,0},{110,.17,.43,0,0},{117,0,0,0,0}};
 static const MouthMark turns[]={
  {0,0,0,0,0},{4,.1,.15,.1,0},{10,.34,.93,0,0},{16,.08,.42,0,0},
  {20,.13,.02,.09,0},{26,.48,.21,.08,0},{36,.31,.14,.13,0},
  {43,.09,-.17,.51,0},{51,0,0,0,0},{61,0,0,0,0},{70,.58,-.14,.26,0},
  {76,.23,-.31,.56,0},{84,.26,.77,0,0},{91,.33,.95,0,0},
  {100,.22,.52,0,0},{105,.37,.08,0,0},{109,.22,-.16,.36,0},
  {116,.59,-.16,.19,0},{121,.36,-.32,.54,0},{126,.09,.05,.26,.26},{128,0,0,0,0}};
 static const MouthMark answer[]={
  {0,.04,0,0,0},{6,.56,-.25,.36,0},{12,.24,-.22,.48,0},
  {19,.34,.52,0,0},{27,.26,.88,0,0},{35,.37,.68,0,0},{40,.13,.12,.14,0},
  {46,.26,.42,.02,0},{49,.25,-.28,.51,0},{53,.015,0,0,.99},
  {59,.46,-.18,.48,0},{61,.49,-.28,.46,0},{68,0,0,0,1},{71,0,0,0,1},
  {76,.32,.14,.12,0},{82,.18,.12,.11,0},{89,.02,0,0,0},{110,0,0,0,0}};
 static const MouthMark lamps[]={
  {0,0,0,0,0},{6,.25,.28,.09,0},{12,.4,.65,0,0},{21,.2,.32,0,0},
  {26,0,0,0,0},{58,0,0,0,0},{65,.32,-.18,.52,0},{74,.53,.08,.31,0},
  {82,.24,-.36,.68,0},{91,.19,-.22,.46,0},{97,.36,.02,.12,0},
  {102,.19,-.05,.2,0},{110,.57,-.13,.39,0},{122,.66,-.1,.4,0},
  {131,0,0,0,1},{136,0,0,0,1},{142,.076,-.11,.47,0},{149,0,0,0,0}};
 const MouthMark *m=line==0?braid:line==1?turns:line==2?answer:line==5?lamps:NULL;
 if(!m)return;
 int end=line==0?117:line==1?128:line==2?110:149;
 for(int i=0;i<count;i++){
  SpeechShape *s=shapes[line]+i;
  if(i>=end){*s=(SpeechShape){0};continue;}
  while(m[1].tick<i)m++;
  float u=(float)(i-m->tick)/(m[1].tick-m->tick);u=u*u*(3-2*u);
  #define SAYPOSE(field) (m->field+u*(m[1].field-m->field))
  float accent=s->open;
  s->stretch=SAYPOSE(wide);
  s->seal=SAYPOSE(seal);
  s->round=.9f*SAYPOSE(round)+.1f*s->round;
  // The jaw and the inner lip seam each contribute to closure.
  // Keep weight moving in the chin as the lips finish the consonant.
  // The seam still reaches the original timed marks at both m sounds.
  float settle=line==2?1.f-.18f*s->seal:1.f-s->seal;
  s->open=(.79f*SAYPOSE(drop)+.21f*accent)*settle;
  if(line==2)s->seal*=s->seal;
  #undef SAYPOSE
 }
}
