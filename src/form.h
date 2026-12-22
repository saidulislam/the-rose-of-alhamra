// Sculpt offsets in mm at the hip, lower ribs, sternum, blade,
// shoulder joint, clavicle and neck. Columns are lateral radius,
// front depth, back depth, shift of centre, outer shoulder slope.
// Each section is evaluated once per garment ring before skinning.
typedef struct {float side,front,rear,shift,slope;} SectionFit;
static SectionFit sectionFit(int actor,float h){
 static const signed char forms[9][7][5]={
  {{2,0,1,0,0},{-6,-4,2,-2,0},{1,5,4,-3,0},{10,9,6,-2,1},{12,4,5,1,-5},{7,1,2,1,-7},{0}}, // Zayd
  {{1,1,3,1,0},{-2,2,1,2,1},{2,3,5,1,-1},{1,3,5,0,-4},{4,0,4,-1,-7},{1,0,0,0,-5},{0}}, // Layla
  {{7,5,4,0,0},{10,12,6,1,2},{14,10,7,3,2},{12,7,14,6,-1},{9,6,14,7,-7},{6,3,8,3,-8},{0}}, // Harith
  {{0,2,0,0,0},{-4,-2,3,0,0},{-1,1,1,0,0},{1,0,2,-1,0},{5,1,1,0,-2},{-2,1,0,0,-6},{0}}, // Zahra
  {{0,0,1,0,0},{-5,-2,2,1,2},{-1,-2,7,1,-1},{7,2,11,0,-4},{13,0,6,-2,-6},{4,1,5,-1,-8},{0}}, // Nadir
  {{3,2,2,1,0},{4,1,4,1,0},{2,3,5,-1,2},{2,2,1,-3,1},{-1,2,1,-2,-9},{1,0,0,0,-5},{0}}, // Safiya
  {{9,5,8,0,0},{15,14,9,3,3},{16,9,13,4,2},{13,11,14,5,0},{13,8,14,4,2},{10,6,10,2,-3},{0}}, // Bashir
  {{-1,0,1,0,0},{-6,-4,-1,1,0},{-5,1,0,4,-1},{-2,1,6,7,-2},{4,-1,8,4,-8},{0,1,3,3,-6},{0}}, // Khalid
  {{1,2,4,0,0},{0,3,6,-1,0},{6,3,6,-3,1},{9,6,8,-4,4},{10,2,7,-3,0},{6,3,3,-1,-4},{0}} // Zahir
 };
 static const float guide[]={.18f,.36f,.53f,.69f,.81f,.90f,1.0f};
 int j=0;while(j<5&&guide[j+1]<h)j++;
 float t=ease(h,guide[j],guide[j+1]);
 const signed char *a=forms[actor][j],*b=forms[actor][j+1];
 float w=.001f*ease(h,.11f,.21f);
 #define FIT(i) (w*(a[i]+t*(b[i]-a[i])))
 return (SectionFit){FIT(0),FIT(1),FIT(2),FIT(3),FIT(4)};
 #undef FIT
}
static V sculptCoat(V p,SectionFit f,float x,float z,float load,float twist){
 // Pin the placket while the lower ribs compress. At the other side
 // of the turn expand the latissimus and shift the shoulder blade.
 float side=x*x;
 float c=clamp(load,-1.f,1.f);
 float bias=clamp(twist*x,-1.f,1.f);
 p.x+=x*(f.side+side*(.28f*c*f.rear-.18f*bias*f.front));
 p.y+=side*(f.slope-.26f*bias*f.side)+c*f.slope*x*.38f;
 p.z+=f.shift+z*(z>0?f.front*(1+.47f*side):f.rear*(1+.51f*side));
 return p;
}
