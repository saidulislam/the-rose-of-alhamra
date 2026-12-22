// A single definition for the grip frame, contact sweep, parry and mesh.
// Radius is measured from the centerline, camber from the tangent at the guard.
typedef struct {const char* title; float length,curve,width,bell,tip;int metal,groove;} Temper;
static const Temper steels[]={
 {"Dawn",1.04f,.153f,.025f,.005f,.774f,0xc7d6df,0x414c59},
 {"Gate of Fire",1.055f,.012f,.025f,.001f,.815f,0xaf9f8f,0x483832},
 {"Ash Rose",1.01f,.114f,.024f,.003f,.726f,0xafa6bc,0x423342},
 {"River Reed",1.05f,.181f,.023f,.002f,.804f,0xc5dddd,0x364f57},
 {"Silver Tide",1.015f,.139f,.023f,.005f,.735f,0xc2d3e6,0x405168},
 {"Bell Metal",1.06f,.038f,.025f,.006f,.81f,0xb5a594,0x4c4339},
 {"Night Wind",1.02f,.096f,.024f,.002f,.79f,0x8991a4,0x313045},
 {"Red Eclipse",1.075f,0,.025f,0,.825f,0x9295a2,0x6a2223},
 {"Palace Guard",1.01f,.081f,.023f,0,.745f,0x9ca5b0,0x424450}};
static int weaponFor(int id){return !id?0:id>1?8:1+min(6,ch);}
static float halfEdge(int w,float t){
 const Temper*d=steels+w;
 float curve=ease(t,.44f,d->tip);
 float tip=max(0,(t-d->tip)/(1-d->tip));
 return (d->width*(1-.22f*t)+curve*d->bell)*(1-tip*(.28f+.72f*tip));
}
