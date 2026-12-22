// Nasim. Pose-dependent secondary controls for the continuous limb meshes.
// Inputs come from the final IK pose, after blade clearance and foot planting.
// No persistent state, so posing on a stop frame or in the gallery is stable.
typedef struct {
 // Peak shifts in mm. Position is the biceps insertion as % upper arm.
 float cap, biceps, position, elbow, tendon;
 // Proximal and distal roll fractions, right side bias (+ favours lead).
 float radialHead, wristRoll, bias;
 // Vastus, patella travel and calf in mm. Fraction of tibial rotation.
 float quad, patella, calf, shinRoll;
} NasimFit;
static const NasimFit nasimFit[]={
 // Shoulder  Flex  Peak  Tuck  Grip   Radius  Cuff   Bias     Quad  Knee  Calf  Shin
 {  10,       13,   48,   6,    8,     .28f,  .89f,   .12f,    9,   13,   9,   .46f}, // Zayd
 {  14,       17,   54,   9,   11,     .16f,  .62f,   .04f,   11,   10,  13,   .32f}, // Harith
 {   7,        8,   43,  12,    5,     .39f,  .96f,  -.09f,    7,   14,   8,   .64f}, // Zahra
 {  12,       12,   55,   5,    9,     .17f,  .68f,   .19f,   10,   12,  11,   .52f}, // Nadir
 {   8,        7,   51,  14,    6,     .32f,  .82f,  -.06f,    6,   11,   7,   .43f}, // Safiya
 {  16,       18,   50,   8,   12,     .12f,  .57f,  -.14f,   12,   10,  14,   .27f}, // Bashir
 {   9,       11,   45,   5,    7,     .43f, 1.00f,   .14f,    9,   16,  10,   .73f}, // Khalid
 {  13,       14,   52,   8,   10,     .21f,  .74f,   .02f,   10,   13,  12,   .40f}  // Zahir
};
static const NasimFit *nasimFor(const TirazForm *form){
#ifdef NASIM_CHECK
 static const NasimFit neutral={0};
 if(nasimDisable)return &neutral;
#endif
 return nasimFit+(form-courtForms);
}

// A radial displacement and its axial derivative. Use the same compact
// smooth weight for the vertex and its normal so highlights travel with it.
typedef struct { float r, slope; } NasimLift;
static inline NasimLift nasimLift(float f,float peak,float span,float mm,float bone){
 float u=(f-peak)/span;
 float w=max(0.f,1.f-u*u);
 float m=.001f*mm*w;
 return (NasimLift){m*w,-4.f*m*u/(span*max(.1f,bone))};
}
static inline void nasimPress(NasimLift lift,float weight,float *r,float *slope){
 *r+=lift.r*weight;
 *slope+=lift.slope*weight;
}

// Collinear helper bones can share a pivot. Blend rotations in the
// transverse plane, then normalize to preserve the radius of the sleeve.
// No angle extraction near the pole, no per-vertex trigonometry.
typedef struct { float c,s; } NasimRoll;
static inline NasimRoll nasimRoll(float angle){
 return (NasimRoll){cosf(angle),sinf(angle)};
}
static inline NasimRoll nasimBlend(NasimRoll a,NasimRoll b,float w){
 float x=a.c+(b.c-a.c)*w,y=a.s+(b.s-a.s)*w;
 float scale=1.f/sqrtf(x*x+y*y);
 return (NasimRoll){scale*x,scale*y};
}
static inline V nasimRotate(V p,V axis,NasimRoll r){
 V q=along(mul(p,r.c),axis,dot(p,axis)*(1-r.c));
 return along(q,cross(axis,p),r.s);
}
typedef struct {
 NasimLift cap,flex,extend,tuck,grip;
 NasimRoll twist;
} NasimSleeve;
static NasimSleeve nasimSleeve(const NasimFit *fit,float f,float sign,float curl,
 float lift,float pressure,float upper,float fore,NasimRoll head,NasimRoll wrist){
 float bias=1.f+sign*fit->bias;
 float flexion=curl*(.74f+.26f*pressure);
 float taut=(1.f-curl)*(.30f+.70f*pressure);
 // The belly shortens toward the shoulder. On a straight thrust the
 // posterior contour takes over. The bracer stays clear of the cuff seam.
 NasimRoll neutral={1,0},turn=neutral;
 if(f>1.f&&f<1.97f){
  if(f<1.32f)turn=nasimBlend(neutral,head,ease(f,1,1.32f));
  else if(f<1.78f)turn=nasimBlend(head,wrist,ease(f,1.32f,1.78f));
  else turn=nasimBlend(wrist,neutral,ease(f,1.78f,1.97f));
 }
 return (NasimSleeve){
  nasimLift(f,.29f,.27f,fit->cap*lift*bias,upper),
  nasimLift(f,fit->position*.01f-.065f*curl,.30f,fit->biceps*flexion*bias,upper),
  nasimLift(f,.53f,.34f,.68f*fit->biceps*taut*bias,upper),
  nasimLift(f,.97f,.245f,fit->elbow*curl,f<1?upper:fore),
  nasimLift(f,1.41f-.09f*pressure,.35f,fit->tendon*pressure*bias,fore),turn
 };
}

typedef struct {
 NasimLift inner,outer,back,calf;
 NasimRoll twist;
 float track;
} NasimLeg;
static NasimLeg nasimLeg(const NasimFit *fit,float f,float sign,float flex,
 float support,float push,float thigh,float shin,NasimRoll tibia){
 float load=flex*(.4f+.6f*support);
 float bias=1.f-sign*.52f*fit->bias;
 float peak=fit->quad*load*bias;
 // Tibial turn is strongest under the knee and zero at the ankle.
 NasimRoll r=nasimBlend((NasimRoll){1,0},tibia,pulse(f,.82f,1.25f,1.81f));
 return (NasimLeg){
  nasimLift(f,.81f-.075f*load,.255f,peak,thigh),
  nasimLift(f,.58f-.04f*load,.315f,.79f*peak,thigh),
  nasimLift(f,1,.21f,fit->patella*.48f*flex,shin),
  nasimLift(f,1.41f-.092f*push,.31f,fit->calf*bias*(.35f*load+.82f*push),shin),
  r, .001f*fit->patella*flex*reliefArm(f-.99f,.27f)
 };
}
