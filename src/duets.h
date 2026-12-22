// Paired stage directions. Each row is a transfer between actors, starting
// on the first tick, with peak hip load at the second and release at the
// third. The hands and blade crest later but reach each boundary in time.
// Both actors use the same stage X. Advance is positive toward the other
// actor. Distances in centimetres, angles in degrees relative to the base
// performance. Zeroes at binds and strikes leave the steel solver in charge.
typedef struct {
 float across,advance,dip,turn,bank;
 float extend,lift,grip,edge,tilt,roll;
} Cue;
typedef struct {int enter,load,leave;Cue zayd,opponent;} Duet;
static const Duet sunBeats[]={
 // Harith drops his shoulder for a descending blow. Zayd yields to the
 // outside and lifts the forte. Harith tries to bar the overhead reply.
 {0,6,15, {-9,-6, 7, 14,-10,-6,  7, 14, 24,-19, 24}, { 3, 8, 2,-13,-6, 6,  8,-12,-23,-17,-18}},
 {18,25,39,{ 7,-7, 6,-18,  8,-8, -8,-21,-41,-19,-23}, {-9, 7, 9, 21, 9, 9,-19, 24, 49,-33, 35}},
 {28,37,47,{-6, 2, 1, 13, -7, 3, 11, 10, 16,  0, 18}, { 6,-7, 4,-14,-8, 4, 25,-17,-40, 27,-24}},
 // Arrest the follow-through at the knee, then circle out of reach.
 {48,59,77,{ 8, 4, 7,-14,  7, 4, -7,-13,-18, -8, 13}, {-3, 1, 0, -7, 3,-3, -4,  5, 11,  6,  8}},
 {69,86,109,{-10,-6,3, 17,-6,-4, 8, 18, 33, 18,-26},{ 0, 0, 0, 6,-3, 0, 0,0,0,0,0}},
 {90,107,128,{0,-3,0,-9,3,4,-6,-12,-16,-13,13},{0}}
};
static const Duet veilBeats[]={
 // Zahra opens the gate then pursues the apparent retreat. Zayd goes
 // below the return sweep, passing her sword shoulder on the draw cut.
 {0,6,15,{ 5, 7, 4,-12,  7, 8,-7,-16,-31,-15,-26},{-8,-7, 3, 18,  6,-6, 11, 19, 38, 21, 23}},
 {18,25,36,{-6,-9, 3, 19, -6,-6,14, 24, 46, 29, 27},{-6,-2, 6,-22, -9,-8, 17,-30,-57, 17,-38}},
 {28,39,51,{ 9, 1,12,-11, 12,-4,-5,-10,-15,-10,-18},{ 9,13, 2, 26, 11,13, 11, 31, 51,-23, 31}},
 {52,67,84,{ 8, 0, 5, 17,  8, 4, 5, 17, 25,-11, 30},{-5, 5, 0,-10, -5,-3, 10,-12,-18, 17,-14}},
 {72,92,115,{-5,0,6,-16,-9,-6,17,-22,-50,24,-34},{ 0,0,0,-6,6,0,-5,7,11,-7,10}},
 {100,117,135,{0,-5,2,11,4,6,-8,13,26,-17,15},{0}}
};
static const Duet wolfBeats[]={
 // The low opening traps the point. Nadir pulls the hilt to his ear
 // for a chop. Zayd folds under it and drives up through the near side.
 {0,7,15,{-5,-6,  5,-13, -6,-4,  9,-13,-25, 13,-18},{ 9, 7, 6, 12,  9, 6, -8, 11, 27,-14, 17}},
 {18,27,39,{ 7,-7,  2, 17,  6,-6,  4, 15, 27, 22, 29},{-8,-3, 2,-22, -6,-6, 29,-25,-41, 37,-32}},
 {31,40,52,{-9, 1,  7,-12,-11, 1,  4, -8, 11,-13,-22},{ 8,11,12, 18, 10,11,-18, 24, 39,-43, 32}},
 {53,66,85,{-8, 5,  1,-13, -8, 3, 10,-14,-23, 17, 22},{ 0, 0, 0, -7,  4, 1,  8, -6,-12, 11,  8}},
 {73,90,113,{8,-6,8,19,9,-6,-10,22,41,-27,-27},{0,0,0,6,4,-2,-2,4,7,2,7}},
 {98,116,132,{0,0,0,-10,-3,2,7,-14,-23,12,17},{0}}
};
static const Duet floodBeats[]={
 // Press high, reverse the bind at 41, then slip under the riposte.
 // The two actors exchange high and low lines a beat apart.
 {0,6,15,{ 6,-4,6,-16, 7,-4, -6,-13,-37,-18, 16},{-8, 6, 3, 11,-5, 5,  8, 17, 24,-15, 29}},
 {18,25,36,{ 7,-6,8, 19, 8,-4,-11, 23, 42,-31, 33},{-7, 6, 5,-17, 8, 8, 12,-25,-45, 21,-26}},
 {27,34,41,{-6, 8,1,-12,-7, 7,  9,-14,-27, 14,-24},{ 6,-4, 3, 14,-5,-4, -6, 13, 21,-15, 12}},
 {44,52,64,{-9,-4,10,-9,-11,-5,-5,-12,-21,-12,-17},{ 9, 9, 8, 24,10,12,  8, 34, 61,-31, 37}},
 {65,77,96,{-7,4,5,14,-6,4,-9,14,27,-8,18},{6,0,0,-9,-4,-4,6,-9,-14,7,-9}},
 {87,106,131,{10,-6,4,-21,8,-7,17,-27,-49,24,-37},{0,0,0,7,4,2,-4,5,9,-5,5}},
 {115,134,152,{0,-4,1,10,-3,6,-9,17,24,-16,18},{0}}
};
static const Duet bellBeats[]={
 // Bashir jams the approach and reaches for a second check. Draw his
 // point away from centre, tuck the elbow, drive straight off the heel.
 {0,6,15,{ 5, 7, 2, 12, 5, 6, 7, 15, 26,-14, 21},{-5,-5, 8,-13,-6,-5,-11,-16,-32,-18,-21}},
 {18,29,42,{-9,-8, 8,-20,-8,-6,-9,-22,-42,-25,-34},{ 7, 8, 7, 15, 6,10,-13, 19, 41,-42, 25}},
 {32,44,56,{ 7,-7, 4, 13, 7,-3, 6, 14, 19, 18, 17},{-8, 4, 2,-20,-8,-6, 23,-27,-54, 29,-32}},
 {44,52,60,{ 0, 4, 3, -6,-3, 3, 0, -6, -9, -4, -8},{ 4,-3, 7, 13, 7,10, -7, 16, 27,-24, 18}},
 {61,74,92,{-6,4,8,-10,-5,5,-6,-7,-14,-7,-13},{0,0,0,8,5,-3,4,8,14,9,6}},
 {82,102,127,{8,-9,4,19,8,-8,11,23,47,24,28},{0,0,0,-6,3,0,0,0,0,0,0}},
 {113,132,148,{0,1,1,-11,-4,4,-7,-9,-23,-16,-21},{0}}
};
static const Duet hollowBeats[]={
 // Show the point on the right, duck the answering sweep, let the
 // outside foot lead the passing turn. Gather on the opposite shoulder.
 {0,6,15,{-6, 1,5, 15,-7,-5, 13, 15, 32, 23, 18},{ 6, 7, 5,-15, 8, 5,-11,-14,-31,-18,-21}},
 {18,28,41,{ 8, 6,3, 18, 9,10,  9, 24, 48, 27, 28},{ 7,-9, 6,-22,-8,-6, 13,-29,-51, 25,-33}},
 {32,43,56,{-7,-2,13,-12,-12,-8,-8,-11,-21,-21,-29},{-9,10, 3, 27,11,12, 14, 36, 63,-24, 39}},
 {44,53,61,{ 0, 3,5, -8,-6,-4, -3,-10,-10,-10,-15},{ 4, 5,10,  7, 9, 3,-10, 12, 22,-17, 15}},
 {62,77,98,{-5,0,6,13,-8,4,9,17,31,12,24},{6,0,0,-11,4,-3,4,-7,-17,7,-11}},
 {85,108,132,{7,0,4,-19,8,-7,-8,-24,-46,-24,-36},{0,0,0,6,-3,1,5,5,12,7,5}},
 {119,138,156,{0,4,2,11,-5,4,13,12,21,17,18},{0}}
};
static const Duet regentBeats[]={
 // Zahir answers each offer with a smaller motion. Wind into the second
 // bind, disengage low, forbid the high line at 63. Only the final
 // shoulder change opens his guard. Keep the point until he kneels.
 {0,6,15,{ 5, 7, 4,-12, 6, 6, -7,-14,-28,-17,-24},{-6,-4, 2, 11,-5,-4, 11, 12, 24, 13, 17}},
 {18,25,37,{-7,-7,8, 16,-9,-6, -9, 21, 43,-24, 35},{ 8, 8, 6,-19,-8, 9,-10,-24,-48,-29,-31}},
 {27,34,41,{ 8, 7, 3,-11, 8, 6, 12,-13,-21, 21,-18},{-4,-3, 2, 10, 6,-4,  6, 13, 19, 21, 18}},
 {44,51,63,{-8, 3, 7,-14,-9, 4,-11,-16,-29,-17,-27},{ 7,-6, 4, 16, 8,-5, 13, 18, 37, 18, 23}},
 {66,76,88,{ 9,-5, 9, 16, 9,-5,  6, 18, 29, 11, 22},{-7, 8, 7,-19,-9,11, -7,-24,-46,-28,-30}},
 {89,103,121,{-8,4,5,-13,-6,5,-7,-14,-27,-8,-17},{4,0,0,9,4,-2,6,7,14,9,8}},
 {111,132,157,{6,-6,3,12,6,-3,5,11,19,16,21},{0,0,0,-6,2,-2,-3,-6,-9,-4,-7}},
 {142,163,193,{0,-7,5,-19,-8,-7,16,-25,-47,27,-36},{0}}
};
#define BEATS(a) {a, sizeof(a)/sizeof(*(a))}
static const struct {const Duet *beats;int count;} direction[]={
 BEATS(sunBeats),BEATS(veilBeats),BEATS(wolfBeats),BEATS(floodBeats),
 BEATS(bellBeats),BEATS(hollowBeats),BEATS(regentBeats)
};
#undef BEATS

static Cue exchangeAt(int rival,float t){
 Cue q={0};
 if(cut>=7)return q;
 // Map the authored preparation and recoil into the actual first
 // bind. Leave the next attack and all later contacts on their cues.
 float first=firstBind();
 if(t<=first)t=15.f*(t/first);
 else if(t<=first+3)t=15.f+(t-first);
 else if(t<31)t=18.f+13.f*((t-first-3)/(28.f-first));
 const float rad=PI/180.f;
 loop(i,direction[cut].count){
  const Duet *b=direction[cut].beats+i;
  if(t<=b->enter||t>=b->leave)continue;
  Cue c=rival?b->opponent:b->zayd;
  float root=pulse(t,b->enter,b->load,b->leave);
  float lag=min(3.f,(b->leave-b->load)*.28f);
  float ribs=pulse(t,b->enter,b->load+lag*.41f,b->leave);
  float wrist=pulse(t,b->enter,b->load+lag*.72f,b->leave);
  float point=pulse(t,b->enter,b->load+lag,b->leave);
  q.across+=.01f*c.across*root;
  q.advance+=.01f*c.advance*root*(rival?-1.f:1.f);
  q.dip+=.01f*c.dip*root;
  q.turn+=rad*c.turn*ribs;q.bank+=rad*c.bank*ribs;
  q.extend+=.01f*c.extend*wrist;q.lift+=.01f*c.lift*wrist;
  q.grip+=rad*c.grip*wrist;q.edge+=rad*c.edge*point;
  q.tilt+=rad*c.tilt*point;q.roll+=rad*c.roll*wrist;
 }
 return q;
}
