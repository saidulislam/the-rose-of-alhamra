// Primary bind meshes. Rows describe the outer garment before strain,
// joint transport and the small surface relief sampled from each scan.
// Rows 0..5 use thousandths of the local hem drop; rows 6..25 use
// thousandths of spine length. All other columns in mm. Corner controls
// material left outside the ellipse along the diagonal of the section.
// Corresponding rows across the cast give trim, straps and hems fixed
// attachment indices even though their line, cut and positions differ.
typedef struct {short level,halfWidth,front,back,shift,corner;} CourtSection;
static const CourtSection courtBlocks[8][26]={
 // Zayd. Swept rear vents, low folded belt, curved rib plates narrowing
 // at the lower edge. The leading shoulder sits high on the placket.
 {
 {-1000,222,161,201,-16,9},
 {-971,220,157,197,-15,10},
 {-840,215,157,191,-12,10},
 {-615,207,146,179,-6,5},
 {-312,200,142,156,-5,4},
 {-115,185,136,146,-3,3},
 {2,176,132,146,0,2},
 {44,182,139,147,1,5},
 {61,174,132,140,2,5},
 {116,168,126,136,2,5},
 {141,169,127,139,2,4},
 {166,174,129,139,1,5},
 {191,161,118,129,0,3},
 {244,152,113,126,-2,3},
 {309,157,116,127,-4,6},
 {397,168,123,133,-4,8},
 {510,183,135,142,-5,11},
 {608,192,139,149,-5,13},
 {696,204,143,151,-4,13},
 {773,206,137,147,-3,11},
 {835,199,124,133,0,9},
 {901,178,111,118,1,6},
 {944,138,92,98,1,4},
 {985,94,85,89,0,1},
 {1015,87,81,82,0,0},
 {1041,82,78,79,0,0}},
 // Harith. Short flat tabs, forward mass low in the coat, blunt yoke.
 {
 {-1000,272,195,188,5,21},{-965,270,191,187,5,20},{-831,262,186,185,5,19},
 {-614,245,176,177,3,14},{-352,228,164,171,2,9},{-156,218,160,165,2,8},
 {9,215,157,160,1,8},{63,221,165,166,0,9},{84,214,158,160,0,8},
 {142,210,155,157,-1,7},{160,209,155,156,-1,7},{191,214,160,160,-1,7},
 {229,198,151,149,-2,6},{288,197,152,148,-1,5},{354,208,163,156,1,5},
 {438,217,169,165,4,7},{521,225,171,175,6,9},{584,232,173,181,7,12},
 {654,236,172,184,7,13},{746,241,164,177,6,12},{826,237,149,162,4,10},
 {894,219,120,139,1,9},{940,165,102,115,0,6},{983,102,89,95,0,3},
 {1011,95,84,89,0,1},{1035,90,81,86,0,0}},
 // Zahra. Broad off-centre skirt turning sharply into a high sash.
 // Rounded shoulder line under an angled crossing layer.
 {
 {-1000,317,222,281,24,-6},{-973,314,218,277,23,-6},{-878,299,209,268,19,-5},
 {-636,262,194,232,10,-3},{-364,222,164,192,3,0},{-121,197,147,165,-1,3},
 {6,191,142,157,-2,4},{73,194,144,155,-3,4},{96,185,138,149,-4,4},
 {151,178,132,143,-5,3},{173,176,130,141,-5,3},{211,180,135,143,-5,3},
 {257,166,125,133,-4,0},{300,165,124,132,-3,0},{367,169,128,135,-1,0},
 {434,174,132,140,2,2},{512,179,137,145,5,4},{593,183,141,148,7,6},
 {685,190,143,151,7,9},{785,199,138,147,6,6},{857,197,125,138,4,2},
 {906,179,110,118,2,2},{948,137,94,99,0,1},{981,88,83,82,0,0},
 {1013,81,77,77,0,0},{1048,79,75,75,0,0}},
 // Nadir. Narrow vent at the front, long rear riding tails. The planes
 // over the lower back widen rapidly into a single raised sword shoulder.
 {
 {-1000,253,178,267,-17,8},
 {-953,245,171,247,-15,9},
 {-792,232,162,229,-11,8},
 {-573,215,156,205,-7,5},
 {-292,193,149,164,-3,4},
 {-106,181,138,149,-3,5},
 {0,175,136,141,-2,4},
 {54,184,139,146,-1,5},
 {76,175,132,139,0,4},
 {119,174,129,139,1,4},
 {147,176,131,140,1,4},
 {176,180,130,142,1,4},
 {216,165,126,133,2,2},
 {258,163,120,131,4,2},
 {346,170,120,133,6,5},
 {421,182,126,142,8,9},
 {509,192,135,148,10,11},
 {596,203,143,157,10,16},
 {667,209,144,159,9,19},
 {753,214,141,155,7,24},
 {839,204,134,141,5,20},
 {886,189,111,116,1,12},
 {953,142,97,103,0,4},
 {985,91,81,90,0,0},
 {1024,85,77,84,0,0},
 {1056,82,75,80,0,0}},
 // Safiya. Deep silk gores gathered over a straight, gently sloping
 // hauberk. Full skirt displaced away from the leading leg.
 {
 {-1000,347,252,303,-15,12},{-981,344,249,299,-14,12},{-900,334,238,284,-12,12},
 {-649,285,205,243,-6,10},{-367,241,175,204,0,9},{-162,216,161,176,4,7},
 {5,205,153,165,5,6},{79,211,155,166,5,6},{102,202,147,156,5,5},
 {163,194,143,151,4,4},{180,193,142,151,3,4},{206,197,146,154,3,4},
 {248,187,140,149,2,4},{307,183,139,147,1,4},{384,185,143,149,-1,4},
 {455,189,147,153,-3,3},{542,196,152,158,-5,2},{633,202,157,162,-7,1},
 {708,206,159,163,-7,-1},{787,208,150,152,-5,-2},{849,201,135,137,-3,-2},
 {901,181,110,115,-1,0},{947,134,95,97,0,1},{984,89,85,84,0,0},
 {1027,85,81,78,0,0},{1059,81,79,76,0,0}},
 // Bashir. Broad undercoat with a low convex front. Stepped skirts,
 // a deep rounded back and a broad shield-side shoulder.
 {
 {-1000,299,212,234,8,22},{-962,296,210,230,8,21},{-811,284,201,219,6,19},
 {-575,259,190,203,3,15},{-316,242,180,188,1,11},{-142,233,171,179,-1,8},
 {3,230,169,176,-2,7},{46,237,174,182,-2,8},{67,229,169,175,-3,7},
 {123,224,169,171,-4,7},{142,223,170,170,-5,7},{169,230,176,175,-5,8},
 {208,218,172,166,-5,4},{256,219,179,167,-5,3},{317,226,187,172,-6,2},
 {387,234,192,177,-7,2},{478,241,189,182,-8,3},{582,248,185,189,-10,8},
 {669,252,183,195,-10,12},{761,255,173,189,-9,14},{836,247,152,170,-6,13},
 {899,226,126,147,-3,10},{942,175,106,122,-1,5},{978,107,93,99,0,2},
 {1006,100,90,93,0,0},{1035,95,87,91,0,0}},
 // Khalid. Cut away at the sword hip. Long line from belt to shoulder,
 // vaulted upper back, open narrow neck.
 {
 {-1000,216,144,186,14,-2},{-957,213,142,182,14,-2},{-787,206,138,174,11,-1},
 {-559,193,134,158,7,1},{-327,184,131,147,4,2},{-149,177,128,139,1,2},
 {5,173,126,135,-1,2},{43,179,130,138,-3,4},{62,171,123,131,-4,3},
 {106,166,118,128,-5,3},{124,164,117,126,-5,3},{149,168,121,130,-5,4},
 {189,152,110,121,-5,0},{230,147,107,118,-4,-2},{297,151,111,122,-1,-2},
 {384,158,113,129,2,0},{467,162,117,136,6,1},{552,171,124,144,10,3},
 {659,181,132,155,12,4},{765,199,132,149,10,6},{842,198,119,137,6,6},
 {890,184,104,115,2,4},{937,126,89,98,0,2},{979,86,79,82,0,0},
 {1008,80,75,77,0,0},{1031,78,73,75,0,0}},
 // Zahir. Straight-sided ceremonial skirts, tight double wrap,
 // high square shoulder line and a nearly vertical collar.
 {
 {-1000,276,207,249,0,29},{-969,274,204,246,0,29},{-851,268,199,237,0,27},
 {-617,249,178,216,1,23},{-336,224,161,186,2,17},{-123,210,151,166,2,11},
 {8,205,146,157,3,8},{68,212,151,161,3,10},{88,201,143,151,3,8},
 {141,195,139,147,3,8},{163,194,138,146,2,8},{196,200,142,150,2,9},
 {237,181,132,139,1,5},{282,177,130,138,0,5},{346,185,137,144,-2,8},
 {418,196,145,152,-3,13},{514,205,154,162,-4,17},{612,214,161,172,-4,22},
 {704,224,164,177,-4,24},{794,239,154,169,-3,25},{862,236,137,155,-2,23},
 {912,222,119,135,-1,17},{951,165,101,114,0,6},{989,99,87,94,0,1},
 {1029,96,84,90,0,0},{1061,94,82,88,0,0}}
};

// Arrises, openings and panel seams are part of the actual surface.
// Each is specified in garment coordinates so a moving shoulder can
// tension the matching side without mirroring the deformation.
static inline float courtHem(int m,float x,float z){
 float s=fabsf(x);
 switch(m){
  case 0:return .044f*relief(s-.53f,.32f)-.023f*relief(s-.87f,.2f);
  case 1:return .033f*relief(s-.62f,.28f)-.016f*relief(s-.93f,.11f);
  case 2:return .088f*relief(x+.59f,.52f)-.052f*x*z;
  case 3:return .096f*relief(s-.49f,.43f)*max(0.f,-z)-.048f*s*s;
  case 4:return .042f*relief(x-.61f,.46f)+.049f*relief(x+.76f,.35f);
  case 5:return .056f*relief(s-.84f,.3f)+.023f*relief(s-.29f,.26f);
  case 6:return .058f*relief(x+.48f,.41f)-.024f*x;
  default:return .064f*relief(s-.38f,.32f)-.047f*relief(s-.89f,.2f);
 }
}
static inline V courtShell(V p,int m,float x,float z,float h,float twist,float reach){
 float front=max(z,0.f),back=max(-z,0.f),s=fabsf(x);
 float ribs=relief(h-.63f,.41f),high=relief(h-.822f,.162f);
 float waist=relief(h-.36f,.23f),press=x*twist;
 float dr=0,dy=0;
 switch(m){
  case 0: // A vaulted ridge and shield-side rise over the rib plates.
   dr=.018f*front*relief(s,.32f)*ribs-.009f*high*relief(x-.78f,.29f);
   dy=-.021f*high*x+.017f*ribs*s;
   break;
  case 1: // Crossed leather, seam continuing behind the left shoulder.
   dr=.018f*relief(x+.94f-1.85f*h,.24f)*ribs+.009f*waist*front;
   dy=.018f*(x+.34f)*waist-.017f*high*s;
   break;
  case 2: // Bias pleats carried up from a high wrap.
   dr=.013f*ribs*relief(x-.79f+1.94f*(h-.27f),.21f)-.009f*back*waist;
   dy=-.024f*x*waist+.012f*high*(1-s);
   break;
  case 3: // Shield arm left free, diagonal band over the sword shoulder.
   dr=.020f*relief(x-.71f,.28f)*high+.013f*relief(s-.53f,.3f)*back*ribs;
   dy=.021f*x*high+.016f*ribs*(s-front);
   break;
  case 4: // Soft, opposed pleats suspended from the two shoulder clasps.
   dr=.014f*relief(s-.57f*h-.12f,.185f)*ribs-.007f*relief(s-.71f,.23f)*waist;
   dy=-.018f*s*high-.014f*x*waist;
   break;
  case 5: // Arched shield side over a deeply quilted waist.
   dr=.017f*relief(x+.74f,.37f)*high+.012f*front*waist;
   dy=-.023f*x*high-.012f*front*waist;
   break;
  case 6: // Sharp rear seam and a binding drawn toward the upper right.
   dr=.012f*relief(x,.21f)*back*ribs+.016f*relief(x+.96f-1.91f*h,.26f)*ribs;
   dy=.024f*x*ribs-.018f*front*high;
   break;
  default: // Paired raised borders and a steep V at the chest.
   dr=.018f*ribs*relief(s-.31f-.27f*h,.19f)+.009f*high*back;
   dy=.021f*(s-front)*ribs+.007f*high;
 }
 // Lead with the reaching clavicle. Let compression move into the
 // opposite flank instead of dragging the sash around with the chest.
 p.y+=dy+high*(.013f*reach*s-.005f*press);
 p.x+=x*(dr+.008f*waist*press);
 p.z+=z*dr+back*high*.015f*reach*s;
 return p;
}
