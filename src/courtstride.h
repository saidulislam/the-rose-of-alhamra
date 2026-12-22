// Leg control cages in the straight-leg bind pose. Along runs from
// hip (0) to kneecap (1000) to ankle (2000) in local bone coordinates.
// Half breadth, sagittal radius and the two offsets are mm. Moving the
// centreline describes the bow of the outer thigh and Achilles tendon
// independently of the cross-sectional shape at that station.
typedef struct {short along,breadth,radius,forward,lateral;} StrideSection;
static const StrideSection strides[8][16]={
 // Zayd. High outside quadriceps fall into a narrow knee and tapered boot.
 {{-29,90,95,-3,0},{202,106,111,-3,6},{477,98,102,5,9},{685,85,94,7,4},
  {823,78,85,4,-2},{923,74,79,7,-3},{1000,70,78,9,0},{1088,65,70,3,2},
  {1131,69,73,1,3},{1158,69,74,-1,3},{1335,67,79,-13,5},{1538,55,63,-12,4},
  {1719,43,49,-9,1},{1794,41,46,-9,0},{1883,44,51,-6,-1},{1970,43,53,-4,0}},
 // Harith. Straight, stout thigh and low calf belly, heavy rolled cuff.
 {{-42,98,100,-6,0},{256,110,114,-3,4},{554,105,108,3,6},{745,96,101,2,3},
  {865,86,91,-2,-2},{947,81,85,3,-3},{1000,78,84,7,-1},{1110,72,76,0,2},
  {1161,80,80,-4,5},{1198,81,82,-6,5},{1401,71,83,-16,3},{1579,63,73,-13,2},
  {1732,49,56,-10,0},{1816,47,53,-8,-1},{1902,49,58,-5,-1},{1970,48,57,-4,0}},
 // Zahra. Long tapered thigh, tall boot, receding heel cord.
 {{-30,89,95,-1,0},{170,99,106,2,3},{430,88,97,4,8},{654,79,84,5,7},
  {788,69,77,2,2},{911,66,72,4,-2},{1000,64,71,8,-2},{1074,61,66,4,-1},
  {1102,64,68,1,1},{1128,63,68,0,2},{1303,65,76,-12,3},{1502,52,60,-14,3},
  {1690,42,47,-11,2},{1806,38,44,-8,0},{1882,41,50,-5,-1},{1970,39,51,-4,0}},
 // Nadir. Full trousers bloused above the joint, narrow inset at the knee.
 {{-35,93,98,-4,0},{229,104,110,-2,4},{519,106,107,1,7},{725,101,103,3,3},
  {849,92,91,2,-4},{936,73,76,5,-4},{1000,68,75,10,-1},{1112,62,67,3,1},
  {1164,70,72,0,3},{1190,70,72,-3,4},{1357,67,78,-16,6},{1517,57,66,-16,5},
  {1715,42,49,-11,1},{1810,40,46,-10,0},{1895,45,51,-7,-1},{1970,43,54,-4,0}},
 // Safiya. A fitted long-legged boot pulled over a softly curved calf.
 {{-39,91,96,-3,0},{194,101,109,-1,5},{499,95,104,1,8},{718,85,93,3,5},
  {833,76,82,0,0},{918,70,75,5,-2},{1000,69,75,7,-2},{1062,65,69,5,-1},
  {1096,70,73,3,0},{1121,70,74,1,1},{1318,67,79,-10,3},{1542,54,65,-13,3},
  {1743,42,50,-10,1},{1825,39,47,-9,-1},{1900,43,53,-5,-2},{1970,41,52,-4,0}},
 // Bashir. Curved axial line, short broad gaiter and deep instep.
 {{-47,99,104,-4,0},{242,111,114,-2,3},{524,107,109,3,6},{698,100,103,4,5},
  {842,91,96,3,0},{929,84,89,4,-3},{1000,81,87,8,-3},{1129,74,80,1,0},
  {1190,78,84,-2,4},{1225,80,85,-6,5},{1398,72,83,-15,5},{1581,65,76,-16,3},
  {1739,54,62,-12,2},{1810,49,55,-9,1},{1894,52,59,-6,-1},{1970,51,61,-4,0}},
 // Khalid. Close-wrapped hose, a small knee and sharply cut ankle.
 {{-28,84,88,-3,0},{163,94,101,-1,4},{415,85,94,5,9},{633,73,85,5,6},
  {785,67,74,2,1},{892,65,71,6,-3},{1000,63,70,8,-3},{1115,59,63,3,0},
  {1182,62,66,-1,4},{1209,63,67,-4,4},{1345,61,74,-15,5},{1496,49,60,-15,4},
  {1675,40,48,-10,2},{1787,37,43,-8,0},{1875,40,49,-5,-2},{1970,39,52,-4,0}},
 // Zahir. High-cut forward greave and a long straight shin line.
 {{-37,96,99,-4,0},{218,105,110,-1,4},{498,97,105,5,7},{702,90,97,3,4},
  {831,80,87,2,0},{924,76,80,4,-3},{1000,73,80,9,-1},{1097,67,73,4,2},
  {1138,74,77,0,2},{1176,74,78,-3,3},{1373,69,80,-12,4},{1560,60,68,-11,3},
  {1750,46,53,-9,1},{1825,44,51,-7,-1},{1897,47,56,-6,-1},{1970,45,56,-4,0}}
};

// Footwear. Walk the outline from the toe tip round to the heel,
// giving length forward of ankle, half-width, sole height, vamp height,
// and medial drift in mm. Keep the load-bearing point at (139,-92).
// The drift displaces the whole section, so the left and right shoes
// are anatomical mirrors, including the asymmetry of the great toe.
typedef struct {short length,radius,sole,vamp,inset;} CourtLast;
static const CourtLast courtLasts[8][11]={
 // Zayd. Chiselled toe with a raised welt, high arch and tight heel.
 {{228,0,-64,-43,10},{219,14,-73,-49,9},{198,31,-84,-46,6},{170,44,-90,-37,4},
  {139,51,-92,-32,1},{94,46,-85,-22,-1},{49,39,-73,-11,-2},{18,42,-71,-9,-1},
  {-31,42,-71,-10,0},{-62,32,-71,-13,0},{-75,0,-69,-16,0}},
 // Harith. Wide, nearly flat forefoot and squared-off heel.
 {{211,0,-81,-49,5},{208,25,-84,-48,4},{197,44,-88,-42,3},{172,53,-91,-36,2},
  {139,56,-92,-31,0},{100,52,-89,-19,-1},{50,48,-80,-9,-2},{21,49,-77,-8,-1},
  {-40,48,-76,-9,0},{-67,39,-76,-11,0},{-78,0,-75,-12,0}},
 // Zahra. Swept, tapered toe with a high throat.
 {{221,0,-55,-36,14},{211,11,-68,-46,12},{190,28,-81,-47,8},{165,40,-89,-43,4},
  {139,46,-92,-39,1},{89,41,-85,-27,-2},{43,35,-69,-13,-3},{13,37,-67,-10,-2},
  {-30,37,-67,-11,-1},{-58,27,-66,-15,0},{-69,0,-65,-18,0}},
 // Nadir. Long almond toe and low flat instep.
 {{223,0,-74,-51,9},{216,16,-80,-53,8},{199,34,-86,-50,6},{170,45,-91,-45,3},
  {139,50,-92,-39,1},{92,45,-87,-29,-1},{47,40,-78,-15,-3},{17,43,-76,-12,-1},
  {-35,43,-76,-13,0},{-64,31,-75,-16,0},{-74,0,-74,-18,0}},
 // Safiya. Round soft toe and slightly raised, inset heel.
 {{209,0,-76,-50,8},{204,17,-82,-50,7},{192,32,-87,-46,5},{169,42,-91,-40,3},
  {139,48,-92,-36,1},{91,42,-84,-26,-1},{45,36,-69,-14,-2},{14,39,-65,-9,-1},
  {-32,40,-65,-10,0},{-62,28,-65,-13,0},{-70,0,-64,-16,0}},
 // Bashir. Box toe, heavy platform, broad flat heel.
 {{218,0,-79,-44,4},{215,30,-82,-43,4},{202,50,-87,-39,3},{177,57,-90,-33,1},
  {139,60,-92,-28,0},{97,57,-88,-17,-1},{51,51,-81,-8,-3},{23,52,-77,-5,-1},
  {-42,52,-77,-7,0},{-72,42,-76,-10,0},{-83,0,-76,-12,0}},
 // Khalid. Narrow turned slipper with low sides and almost no heel.
 {{230,0,-61,-43,16},{218,12,-72,-51,13},{195,27,-84,-53,9},{167,41,-91,-49,4},
  {139,46,-92,-43,1},{85,39,-87,-33,-2},{42,34,-82,-17,-2},{13,38,-81,-14,-1},
  {-30,39,-81,-14,0},{-57,28,-80,-17,0},{-68,0,-79,-19,0}},
 // Zahir. Pronounced returning point and deep heel counter.
 {{238,0,-53,-32,11},{225,15,-67,-44,10},{202,33,-80,-45,7},{174,47,-89,-39,4},
  {139,53,-92,-33,1},{95,48,-84,-21,-2},{50,42,-71,-11,-3},{19,44,-68,-9,-1},
  {-36,44,-68,-10,0},{-65,34,-68,-12,0},{-77,0,-67,-14,0}}
};

// Top edge, central ridge and back seam are patterned individually.
// Make the calf panel follow the bend instead of rigidly rotating a
// knee cap. All dimensions are in mm, positive rise points up the shin.
typedef struct{float rise,bevel,gather;} GreaveCut;
static inline GreaveCut greaveAt(int m,float x,float z){
 float fore=max(z,0.f),behind=max(-z,0.f),s=fabsf(x);
 float ridge=fore*fore*fore*fore;
 switch(m){
  case 0:return (GreaveCut){49*ridge+14*x-16*behind,9*ridge-4*s,4*x};
  case 1:return (GreaveCut){16*fore+6*x-9*behind,7*fore+6*s*s,13*z};
  case 2:return (GreaveCut){22*x+15*ridge-10*behind,5*relief(x-.47f,.34f)*fore,-13*x};
  case 3:return (GreaveCut){22*fore-25*x-8*behind,9*relief(s-.43f,.3f)*fore,16*x};
  case 4:return (GreaveCut){13*ridge-6*x-23*behind,3*fore+3*s,-6*z};
  case 5:return (GreaveCut){35*fore+11*x-14*behind,9*ridge+8*s*s,11*x};
  case 6:return (GreaveCut){29*x-14*behind,4*fore-3*s,-17*x};
  default:return (GreaveCut){43*ridge+16*s-18*behind,11*ridge+4*relief(s-.74f,.25f),7*z};
 }
}

// Split each fastening into a raised lip and a wider facing. The two
// ends of a span are evaluated separately on the moving calf mesh.
// The left and right fastenings wind in opposite directions.
static inline float greaveSeam(int model,float x,float z,int low){
 float direction=low?-1.f:1.f;
 switch(model){
  case 0:return .43f+.32f*max(z,0.f)*direction;
  case 1:return .41f+.08f*z+.08f*x;
  case 2:return .48f+.29f*x+.08f*z;
  case 3:return .40f+.29f*direction*z;
  case 4:return .48f-.18f*x+.10f*x*z;
  case 5:return .46f+.19f*fabsf(x)*direction;
  case 6:return .46f+.35f*x*direction;
  default:return .45f+.19f*(1.f-8.f*x*x*z*z);
 }
}
static void greaveFacing(int model,float u,float left,float right,
 V a,V b,V c,V d,V na,V nb,V nc,V nd){
 static const int border[]={0xd49a47,0xbb7748,0xe4a078,0xc8c7a1,0x74b9a7,0xe7ad48,0x956f63,0xe1b058};
 static const int facing[]={0x233455,0x713522,0x742c50,0x405768,0x175956,0x704019,0x453552,0x7a2028};
 static const float band[]={.12f,.23f,.10f,.15f,.18f,.28f,.13f,.18f};
 float width=band[model];
 RobePoint l,r;
 for(int i=0;i<3;i++){
  float t=i==0?0:i==1?.28f*width:width;
  float lift=i==0?.002f:i==1?.006f:.003f;
  V nl=unit(between(na,nd,left+t)),nr=unit(between(nb,nc,right+t));
  RobePoint ll={along(between(a,d,left+t),nl,lift),nl,u,t};
  RobePoint rr={along(between(b,c,right+t),nr,lift),nr,u+.05f,t};
  if(i)robePatch(l,r,rr,ll,i==1?border[model]:facing[model],i==1?255:241);
  l=ll;r=rr;
 }
}
