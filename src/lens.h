// Compose the nearest exchange using the occupied width, rather than the
// full arena diameter. Keep the input basis independent of lens travel.
static void ringside(V*look,float*az,float*rad,float*elevation){
 if(calm||assist||!alive||state!=PLAY)return;
 static float lane,arm,boom;
 static V focus;
 static int last;
 int id=0;
 float near=100;
 loop(k,count)if(mob[k+1].hp){
  float d=len(sub(mob[k+1].p,hero.p));
  if(d<near){near=d;id=k+1;}
 }
 if(!id)return;
 V other=mob[id].p;
 V d=sub(other,hero.p);
 int reset=age<2||frame-last>3||last>frame;
 if(reset){arm=0;boom=*rad;lane=0;focus=*look;}
 float strength=(1-ease(near,2.25f,5.8f))*(1-ease(altitude,.05f,.82f));
 if(curse)strength*=.22f;
 if(alive>=4)strength*=.68f;
 if(frame!=last){
  // An oblique shoulder view preserves the opponent's hands on a head-on approach.
  // Test possible sight lines on both shoulders. Losing the player
  // behind a rival is much worse than seeing two enemies overlap.
  float best=100,want=lane;
  // Aim between the approaching wrist and the predicted crossing.
  // A stable target avoids chasing the tip as the blade sweeps past.
  int attacker=alive>1?threatId():0;
  V bindTarget=zero;
  float bindWeight=0;
  if(attacker){
   V gap=sub(mob[attacker].p,hero.p);
   bindTarget=along(mul(gap,.61f),unit(cross(gap,up)),mob[attacker].type==1?-.09f:.09f);
   bindWeight=1.65f*strikeLoad(attacker)*(1-ease(len(gap),2.25f,3.5f));
  }
  for(int k=-6;k<=6;k++){
   float sample=k*.112f;
   V across=dir(*az+sample+PI*.5f),depth=dir(*az+sample);
   float cost=.52f*sample*sample+.43f*fabsf(lane-sample);
   loop(i,count)if(mob[i+1].hp){
    V step=sub(mob[i+1].p,hero.p);
    float span=fabsf(dot(across,step));
    float risk=1.f-ease(span,.15f,.96f);
    cost+=risk*risk*(dot(depth,step)<0?2.8f:1.7f)*(1-ease(len(step),2.55f,4.8f));
    // Keep the leading arm readable against the other fighter's torso.
    // Score broadside separation before the hands meet. Fade the bias
    // during distant approaches and while the fighter is airborne.
    if(i+1==(attacker?attacker:id)){
     float length=len(step);
     float facing=span/max(.2f,length);
     float crowd=1-ease(length,1.9f,3.1f);
     cost+=crowd*(1-ease(facing,.29f,.86f))*(alive==1?.83f:.48f);
    }
    if(bindWeight>0&&i+1!=attacker){
     V mask=sub(bindTarget,step);
     float front=ease(dot(depth,mask),.04f,.52f);
     cost+=bindWeight*front*(1-ease(fabsf(dot(across,mask)),.13f,.67f));
    }
   }
   if(cost<best){best=cost;want=sample;}
  }
  lane+=clamp((want-lane)*.156f,-.038f,.038f);
  arm+=(strength-arm)*(strength>arm?.098f:.165f);
  // Keep focus on the contested space even if an escort briefly
  // becomes nearest. The two-stage follow damps target changes.
  float contest=clamp(bindWeight*.45f,0.f,.73f);
  V meeting=between(mul(d,.406f),bindTarget,contest);
  V mark=rise(add(hero.p,meeting),.89f+altitude*.31f);
  focus=between(focus,mark,.16f);
 }
 float weight=arm*ease(age,0,18);
 // Keep the shoulder bearing continuous through a spell warning.
 // Distance and height can still change immediately to show the rune.
 static float bearing;
 if(reset)bearing=0;
 if(frame!=last){
  float target=lane*weight;
  float k=fabsf(target)>fabsf(bearing)?.49f:.176f;
  bearing+=clamp((target-bearing)*k,-.021f,.021f);
 }
 *az+=bearing;
 *look=between(*look,focus,.87f*weight);
 // At sword reach a foreground opponent can hide the low return
 // even if both faces remain visible. Drift toward a three-quarter
 // profile. Hold the same shoulder through a direct crossing.
 static float easeWide, shoulder;
 if(reset)shoulder=easeWide=0;
 if(frame!=last){
  float x=dot(d,dir(*az+PI*.5f))/max(.1f,near);
  float depth=-dot(d,dir(*az))/max(.1f,near);
  float pressure=(alive==1&&!curse)*ease(depth,.27f,.77f)*(1-ease(near,2.12f,3.44f));
  float wanted=.342f*clamp(x/.49f,-1.f,1.f)*pressure*weight;
  shoulder+=clamp((wanted-shoulder)*.113f,-.032f,.032f);
  easeWide+=clamp((shoulder-easeWide)*.157f,-.014f,.014f);
 }
 *az+=easeWide;
 float blind=0;
 loop(i,count)if(mob[i+1].hp){
  V rel=sub(mob[i+1].p,hero.p);
  if(dot(rel,dir(*az))<0)blind=max(blind,1-ease(fabsf(dot(rel,dir(*az+PI*.5f))),.21f,.85f));
 }
 static float crane;
 if(reset)crane=0;
 if(frame!=last)crane+=.185f*(blind-crane);
 float tilt=.12f+.125f*fabsf(easeWide)+.051f*(alive-1)+.31f*crane+.05f*(1-arm);
 *elevation+=weight*(tilt-*elevation);
 V forward=dir(*az),xaxis=dir(*az+PI*.5f);
 float distance=2.34f;
 // Bound head, feet and the sword shoulder. Pull back to include a third
 // fighter as it closes. Relax the constraint continuously outside reach.
 loop(i,count+1)if(!i||mob[i].hp){
  V delta=sub(mob[i].p,*look);
  float z=dot(delta,forward),lateral=fabsf(dot(delta,xaxis));
  float margin=i?(i==id?1.f:1-ease(len(sub(mob[i].p,hero.p)),2.1f,4.65f)):1.f;
  float wide=(lateral+.62f)*1.22f-z;
  float height=(i?2.44f:2.54f)+.45f*altitude-z;
  distance=max(distance,2.34f+margin*(max(wide,height)-2.34f));
 }
 // Follow the returning sword into high guard. Ease out of the close
 // shot as the pivot begins and hold through a queued opening cut.
 static float room, travel, sweep, bias;
 if(reset)room=travel=sweep=bias=0;
 if(frame!=last){
  float intent=alive==1&&hero.atk&&combo==2&&turnChecked?1.f:0.f;
  float speed=intent>travel?.100f:.064f;
  travel+=speed*(intent-travel);
  room+=speed*(travel-room);
  float depth=-dot(d,forward)/max(.1f,near);
  float flank=clamp(dot(d,xaxis)/.78f,-1.f,1.f);
  float aim=.28f*flank*ease(depth,.20f,.69f)*intent;
  bias+=speed*(aim-bias);
  sweep+=speed*(bias-sweep);
  boom+=(distance-boom)*(distance>boom?.32f:.10f);
  last=frame;
 }
 float desired=max(boom,distance-.29f);
 *rad+=weight*(min(desired,*rad+.50f)-*rad);
 float space=weight*(1-ease(*rad,3.19f,4.96f));
 *az+=sweep*space;
 *rad+=.527f*room*space;
 look->y+=.34f*room*space;
 *elevation+=.02f*room*space;
}
