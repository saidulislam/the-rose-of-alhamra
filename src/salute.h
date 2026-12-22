// Two light beats of the flat. Bring the blade planes into contact on
// the last part of each cut. The teacher yields just after the sound.
static void answerBlade(Pose*p,int foe){
 float t=age;
 float ask=pulse(t,8,22,34)+pulse(t,37,50,65);
 float give=pulse(t,22,27,38)+pulse(t,50,55,68);
 float lower=foe?ease(t,156,216):ease(t,177,238);
 float listen=foe?pulse(t,51,104,163):pulse(t,137,205,255);
 float bow=foe?pulse(t,181,220,259):pulse(t,246,271,311);
 float breath=sinf(t*.039f+foe)*.011f;
 V f=dir(mob[foe].ang),r=cross(f,up);
 float height=1.175f-.216f*lower-.045f*bow+breath;
 float lift=foe?.032f*give:.046f*(1-ask)*(1-lower);
 float forward=.515f-.113f*lower+(foe?-.025f*give:.063f*ask);
 float outside=.0052f+.182f*lower+(foe?.035f*give:.106f*(1-ask)*(1-lower));
 p->hand=along(along(rise(mob[foe].p,height+lift),f,forward),r,outside);
 float ready=foe?.843f+.115f*give:1.326f-.607f*ask;
 float angle=ready+(-.59f-ready)*lower+.016f*bow;
 V line=unit(along(f,r,.91f*lower));
 p->axis=rise(mul(line,cosf(angle)),sinf(angle));
 p->side=unit(cross(line,up));
 p->normal=unit(cross(p->side,p->axis));
 p->lean=.043f+.074f*bow-.034f*listen+(foe?-.023f*give:.054f*ask);
 p->torso=(foe?-.12f-.09f*give:.16f-.17f*ask)*(1-lower)+.13f*lower+.054f*bow;
 p->bend=.028f*(1-lower)+.043f*bow+(foe?.015f*give:.023f*ask);
}
static void saluteCamera(V*look,float*az,float*rad,float*elev){
 if(age<66){
  *look=v(0,1.575f,0);*az=1.365f;*elev=-.176f;*rad=2.18f-.19f*ease(age,0,66);
 }else if(age<164){
  *look=v(0,1.64f,-.909f);*az=.942f+.05f*ease(age,66,164);*elev=.026f;
  *rad=.607f-.101f*ease(age,66,164);
 }else if(age<240){
  float q=ease(age,164,240);
  *look=v(0,1.50f-.26f*q,0);*az=1.52f+.184f*q;*elev=-.08f+.14f*q;
  *rad=2.32f+.42f*q;
 }else{
  float q=ease(age,240,334);
  *look=v(0,1.58f,.925f);*az=2.31f+.14f*q;*elev=.02f;
  *rad=.72f-.10f*q;
 }
}
