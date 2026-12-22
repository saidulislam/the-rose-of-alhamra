// Retarget the artist-modelled MakeHuman HM08 hand and default rig.
// Skin in local millimetres. A single reflection in the final transform
// gives the other hand, without mirroring the thumb's opposition twice.
#include "hmhand.h"
typedef struct {V p,n;int c;} SkinPoint;
typedef struct {V x,y,z,origin;} HandMap;
static V hmRead(const short *p){return v(p[0]/64.f,p[1]/64.f,p[2]/64.f);}
static V hmRotate(HandMap m,V p){
 return add(add(mul(m.x,p.x),mul(m.y,p.y)),mul(m.z,p.z));
}
// Carry dorsal and radial axes with the segment to avoid twisting a
// fingertip when a flexed joint passes ninety degrees.
static HandMap hmBend(HandMap parent,V root,V oldDir,V aim){
 V a=unit(hmRotate(parent,oldDir)),b=unit(aim);
 V axis=cross(a,b);
 float d=1.f/max(.001f,1.f+dot(a,b));
 #define HMAIM(t) add(add(t,cross(axis,t)),mul(cross(axis,cross(axis,t)),d))
 HandMap m={HMAIM(parent.x),HMAIM(parent.y),HMAIM(parent.z),zero};
 #undef HMAIM
 m.origin=add(parent.origin,sub(hmRotate(parent,root),hmRotate(m,root)));
 return m;
}
// Rest-space details are shared between hands. Build each of the two
// surface finishes once, then skin the relief with the posed normal.
typedef struct {float relief,web,grain;int colour; float pressure,shade,crease,warmth;} TrimHand;
static TrimHand handFinish[2][sizeof skinRest/sizeof *skinRest];
// Mix dye in display space at bind time. The renderer infers metal from
// high green minus blue, so bare skin and hide use low-chroma midtones.
static int hmBlendDye(int c,int d,float t){
 t=clamp(t,0,1);
 int result=0;
 for(int j=0;j<=16;j+=8){
  int a=(c>>j)&255, b=(d>>j)&255;
  result|=(int)(a+t*(b-a)+.5f)<<j;
 }
 return result;
}
static void finishHand(int glove){
 static int ready[2];
 if(ready[glove])return;
 loop(i,(int)(sizeof skinRest/sizeof *skinRest)){
   const SkinDatum *s=skinRest+i;
   V p=hmRead(s->p),n=v(s->n[0],s->n[1],s->n[2]);
   // Fitted leather over the palm and the knuckle pads. The finger
   // sections narrow either side of the interphalangeal joints.
   int bone=s->bone[0];
   float dorsal=clamp(n.z/127.f,0,1),palmar=clamp(-n.z/127.f,0,1);
   // Raised tendon, warm metacarpal and softer palm form a continuous
   // palette across the MCP boundary.
   int colour=glove?hmBlendDye(0x754739,0xbd7a61,palmar):
                    hmBlendDye(0xb87860,0xda9981,palmar);
   float relief=glove?.32f:0.f;
   float tint=1;
   if(bone&&bone<=15){
    int segment=(bone-1)%3,digit=(bone-1)/3;
    V a=hmRead(restDigit[bone-1][0]),b=hmRead(restDigit[bone-1][1]);
    V axis=unit(sub(b,a));
    float x=dot(sub(p,a),axis),remain=dot(sub(b,p),axis);
    float joint=min(fabsf(x),fabsf(remain));
    float ridge=1.f-ease(joint,2.f,8.f);
    float terminal=segment==2?1.f-ease(remain,4.f,16.f):0;
    float pad=ease(x,1.f,11.f)*(1-terminal);
    float tip=segment==2?ease(x,3.f,13.f):0.f;
    float narrow=digit==3?.36f:digit==2?.19f:0.f;
    relief-=narrow+.66f+.46f*tip;
    // Preserve the narrow nail rim on the middle finger.
    if(segment==2&&digit==1)relief*=1.f-.95f*tip*ease(dorsal,.22f,.48f);
    relief+=ridge*(.44f+.89f*dorsal-.52f*palmar)+.87f*pad*palmar;
    // Taper the sides of the proximal and middle phalanges while
    // leaving both opposed finger pads and the signet seat unchanged.
    float side=max(0,1-fabsf(n.z/127.f));
    float waist=pulse(x,.5f,9.f,19.f);
    if(digit<4&&segment!=2&&digit!=1&&!(digit==2&&segment==0))
     relief-=(.47f+.56f*side)*waist;
    // Side shadows collect where two rays leave their web. Reduce
    // the contrast at the articulation to keep the silhouette coherent.
    float cavity=digit<4&&segment==0?(1-ease(x,3.f,25.f))*side:0;
    float flex=palmar*(1-ease(joint,.9f,4.f));
    float seam=1-ease(fabsf(fabsf(n.z/127.f)-.285f),.01f,.215f);
    float mottle=.025f*sinf(4.13f*p.x-.71f*p.y+1.27f*p.z);
    tint=1.f-.26f*cavity-.25f*flex+.066f*pad*palmar+mottle;
    if(glove){
     // Buffed grain over the seam, russet leather in the recesses
     // and a slightly darker cap around the end of each digit.
     colour=hmBlendDye(colour,0x6f4534,terminal*.72f);
     colour=hmBlendDye(colour,0xd19a6b,.71f*seam*(1-terminal));
     tint*=.96f+.062f*dorsal+.094f*ridge*dorsal-.08f*ridge;
    }else{
     colour=hmBlendDye(colour,0xaf5743,.28f*ridge+.22f*terminal);
     colour=hmBlendDye(colour,0xd9917b,.64f*pad);
     if(s->nail)colour=hmBlendDye(0xb97769,0xf6c5a0,tip);
     if(!s->nail)tint*=1.f-.105f*ridge-.136f*palmar;
     relief+=.31f*pad*palmar-.11f*ridge;
     tint*=1+.08f*dorsal*ridge+.094f*terminal;
    }
   }else{
    // Model the extensor cords over the metacarpals and paired pads
    // on the heel of the hand. Use rest-space to keep folds bound.
    float sweep=ease(p.x,9.f,86.f);
    float cord=0;
    loop(j,4){
     float d=p.y-(1.f+sweep)*.5f*hmRead(restDigit[j*3][0]).y;
     cord=max(cord,1.f-ease(fabsf(d),1.7f,6.f));
    }
    float line=cord*dorsal*pulse(p.x,12.f,74.f,108.f);
    float thenar=palmar*pulse(p.x,5.f,36.f,77.f)*ease(fabsf(p.y),7.f,20.f);
    relief+=1.45f*line+1.23f*thenar;
    float fold=1-ease(fabsf(p.x+.28f*p.y-70.f),.5f,6.f);
    float arch=1-ease(fabsf(p.y-3.f-.012f*(p.x-40)*(p.x-40)),1.f,7.f);
    float hollow=pulse(p.x,7,48,92)*pulse(p.y,-30,-4,24);
    float knuckle=pulse(p.x,71,95,108)*dorsal;
    tint+=.23f*line+.13f*thenar-.11f*hollow-.14f*palmar*max(fold,arch);
    if(glove){
     float binding=1-ease(fabsf(p.x+.28f*p.y-76.f),1.4f,6.f);
     colour=hmBlendDye(colour,0xdc946f,binding*.95f);
     colour=hmBlendDye(colour,0x603224,knuckle*.4f);
     tint*=1-.27f*fold;
    }else{
     colour=hmBlendDye(colour,0xaa5d45,.32f*knuckle+.21f*thenar);
     colour=hmBlendDye(colour,0xe1a296,.46f*line);
    }
   }
   // A narrow fold at the thumb web carries little padding.
   float web=pulse(p.x,49,68,85)*pulse(p.y,17,34,51)*pulse(p.z,-37,-19,-2);
   relief*=1.f-web;
   // The broad thenar pad gains volume as the thumb flexes. Compute
   // the shape offsets once and drive them with palm flexion.
   float underside=ease(-n.z,0,100);
   float pad=pulse(p.x,2,30,69)*pulse(p.y,-9,22,42)*underside;
   float side=pulse(p.x,3,55,77)*pulse(p.y,-46,-26,-9)*underside;
   float hollow=pulse(p.x,36,62,85)*pulse(p.y,-27,-2,21)*underside;
   handFinish[glove][i]=(TrimHand){relief,web,clamp(.145f+.0021f*n.z,.035f,.37f),dye(colour,min(tint,255.f/(colour>>16))),
      2.f*hollow-4.1f*pad-2.6f*side,.19f*(pad+side-hollow),.25f*pad-.24f*side,.32f*underside};
 }
 ready[glove]=1;
}
static void gestureHand(V wrist,V fore,V direction,V thumbHint,float sign,float spread,float count,int glove,int fine,float heart){
 finishHand(glove);
 // Lead the lamps gesture with the wrist. Keep a loose fist at the
 // waist, then let the index emerge before the other fingers.
 float lamps=!glove&&sign>0&&state==FREE?ease(age,382,404)*(1-ease(age,478,532)):0.f;
 float showPalm=lamps*ease(age,405,428);
 float tuck=!glove&&sign<0&&state==FREE?ease(age,380,405)*(1-ease(age,467,534)):0.f;
 float uncurl=tuck*pulse(age,404,433,493);
 float soften=lamps*pulse(age,404,420,441);
 float scale=glove?.00102f:.00092f;
 V axis=unit(direction);
 V radial=unit(along(thumbHint,axis,-dot(thumbHint,axis)));
 V back=unit(mul(cross(axis,radial),sign));
 if(!glove&&sign>0&&state==FREE){
   float tilt=.19f*pulse(age,56,86,117)+.088f*heart+.42f*lamps-.13f*showPalm-.068f*soften;
   radial=along(mul(radial,cosf(tilt)),back,sinf(tilt));
   back=unit(mul(cross(axis,radial),sign));
 }
 if(glove&&sign>0&&state==FREE){
   float tilt=.014f*pulse(age,119,140,170)+.64f*pulse(age,155,193,238);
   radial=along(mul(radial,cosf(tilt)),back,sinf(tilt));
   back=unit(mul(cross(axis,radial),sign));
 }
 // The leading hand catches the thread between the index and thumb,
 // folds in toward the sash, then relaxes on the second release.
 float catchThread=!glove&&sign>0&&state==FREE?pulse(age,35,53,77):0;
 float offer=!glove&&sign>0&&state==FREE?pulse(age,382,440,528):0;
 float extend=!glove&&sign>0&&state==FREE?pulse(age,3,31,55)+pulse(age,60,83,116):0;
 float hold=glove&&sign>0&&state==FREE?ease(age,126,137)*(1-ease(age,165,183)):0;
 float palmCup=glove?.52f*max(hold,count)+.28f*(1-spread):
                 .36f*(1-spread)+.61f*catchThread+.13f*heart;
 palmCup+=.31f*tuck-.23f*uncurl;
 palmCup+=(.45f*lamps-.12f*showPalm);
 HandMap world={axis,radial,back,wrist};
 HandMap map[17]={ {v(1,0,0),v(0,1,0),v(0,0,1),zero} };
 V arm=v(dot(fore,axis),dot(fore,radial),dot(fore,back));
 map[16]=hmBend(map[0],zero,v(1,0,0),arm);
 loop(i,5){
  float breath=sinf(frame*.051f-.57f*i);
  V aim[3];
  if(i==4){
   // CMC abduction opens the web first. The thumb then opposes,
   // with the pad rolling toward the first finger after the wrist stops.
   // Let the thumb clear the pads before the little fingers uncurl.
   float release=glove&&sign>0?pulse(age,165,181,207):0.f;
   float thumbLoad=max(hold,count)*(1.f-.69f*release)*(1.f-.41f*pulse(age,122,129,136));
   float oppose=glove?.14f+.86f*thumbLoad:.27f*heart+.88f*catchThread;
   float rest=glove&&sign>0?.38f*pulse(age,171,192,224):0;
   float open=clamp(.31f+.5f*spread+.44f*extend+.25f*offer-.58f*release-.34f*pulse(age,179,204,231),0.f,1.f);
   float bend=glove?thumbLoad:catchThread;
   if(!glove&&state==STUDY){open=sign>0?.09f:.24f;oppose=.23f;bend=.15f;}
   aim[0]=between(v(.84f-.31f*open,.49f+.53f*open,-.28f),
                  glove?v(.32f,.29f,-1.f):v(.73f,.45f,-.57f),oppose);
   aim[1]=between(v(.92f-.27f*open,.35f+.51f*open,-.38f+.21f*open),
                  glove?v(.66f,-.71f,-.43f):v(.95f,.09f,-.29f),oppose);
   aim[2]=between(v(.97f,.06f+.44f*open,-.46f+.27f*open-.065f*breath),
                  glove?v(.39f,-.96f,.13f):v(.94f,-.19f,.31f),bend);
   // Adduct the thumb as the glove descends. A visible but narrow
   // web keeps this an invitation rather than a splay.
   aim[0]=between(aim[0],v(.87f,.43f,-.36f),rest);
   aim[1]=between(aim[1],v(.96f,.25f,-.15f),rest);
   aim[2]=between(aim[2],v(.99f,.11f,-.15f),rest);
   if(!glove&&sign>0&&state==FREE){
    // Settle thumb into the thenar plane as the hand reaches out.
    // The first web opens at the base rather than the distal joint.
    float settle=.68f*pulse(age,60,85,117)+.52f*heart;
    aim[0]=between(aim[0],v(.85f,.35f,-.42f),settle);
    aim[1]=between(aim[1],v(.89f,.24f,-.21f),settle);
    aim[2]=between(aim[2],v(.97f,.07f,-.09f),settle);
   }
   if(glove&&sign>0){
     // Bring the knuckle of the thumb inboard as it flexes over the
     // ring finger, keeping the pad fixed relative to that finger.
     float turn=max(count,hold);
     aim[0]=between(aim[0],v(.33f,.17f,-1.f),.33f*turn);
     aim[1]=between(aim[1],v(.66f,-.61f,-.47f),.33f*turn);
   }
   if(lamps>0){
    // Initiate rotation at the thumb base. Let the tip uncurl after
    // the palm opens, and settle the pad back towards the index.
    float turn=ease(age,410,422);
    float arch=pulse(age,412,427,453);
    aim[0]=between(aim[0],v(.66f,.438f+.085f*turn,-.54f+.17f*turn),lamps);
    aim[1]=between(aim[1],v(.87f,.084f+.093f*turn,-.46f+.24f*turn),lamps);
    aim[2]=between(aim[2],v(.94f,-.139f-.125f*arch,.045f-.282f*turn),lamps);
   }
   if(tuck>0){
    aim[0]=between(aim[0],v(.74f,.51f,-.47f),tuck);
    aim[1]=between(aim[1],v(.91f,.15f+.23f*uncurl,-.34f),tuck);
    aim[2]=between(aim[2],v(.96f,-.15f+.12f*uncurl,-.17f),tuck);
   }
  }else{
   float relaxed=1-.84f*spread;
   float settle=heart*ease(age,265+3*i,292+3*i);
   // The middle finger rises after the index. The last two fold one
   // after the other, starting proximally before the tip catches up.
   float clock=age-(i==1?4:i==2?2:i==3?-1:0);
   float lift=glove&&sign>0?ease(clock,i==1?119:111,i==1?135:129)*(1-ease(clock,158,179)):0;
   float squeeze=glove&&i>=2&&sign>0?ease(clock,104,132)*(1-ease(clock,i==2?164:166,i==2?185:190)):0;
   float fan=((float[]){.138f,.009f,-.049f,-.198f})[i]*(.27f+spread);
   // The index leads release. Delayed distal extension avoids
   // the mechanical look of all four fingers straightening together.
   float release=glove?0:pulse(age,389+4*i,407+4*i,437+4*i);
   fan+=release*(1.f-i)*.018f;
   fan+=lift*(i==0?.015f:i==1?-.024f:0);
   if(glove&&i>=2)fan-=.017f*squeeze;
   float mcp=((float[]){.166f,.23f,.28f,.34f})[i]*relaxed+.034f*breath;
   float pip=((float[]){.248f,.34f,.41f,.52f})[i]*relaxed;
   mcp+=release*(.036f*i-.05f);
   pip+=release*.036f*i;
   float dip=pip*.56f;
   if(!glove){
    // A loose cascade toward the little finger. Keep the thumb-index
    // web open, with a softer extension as the arm reaches out.
    float cup=clamp(1-spread,0.f,1.f);
    mcp+=cup*((float[]){-.047f,.024f,.09f,.143f})[i];
    pip+=cup*((float[]){.01f,.111f,.172f,.211f})[i];
    dip+=cup*((float[]){-.022f,.015f,.052f,.072f})[i];
    fan*=.76f;
   }
   if(heart>0){
    mcp+=heart*((float[]){-.129f,-.05f,.012f,.098f})[i];
    pip+=heart*((float[]){.129f,.121f,.112f,.158f})[i];
    dip-=.084f*settle;
   }
   if(glove){
    if(i<2){
     float bent=i==1&&sign>0?.62f*pulse(age,106,121,135):0;
     mcp+=.09f-.162f*lift+.97f*bent;
     pip+=.272f-.12f*lift+1.12f*bent;
     dip+=.124f-.072f*lift+.65f*bent;
    }
    else {mcp+=(i==2?1.137f:1.23f)*squeeze;
     pip+=1.31f*squeeze;dip+=.79f*squeeze;}
   }
   // The terminal joint follows the knuckle on release.
   if(glove&&sign>0)dip+=.102f*pulse(age,162+i,179+i,201+i);
   if(!glove&&sign>0&&state==FREE){
    // The index starts the catch. The other fingers fold in succession.
    // Release at the wrist and MCP before the two smaller joints.
    float t=age-3.1f*i;
    float close=pulse(t,34,51,72);
    float trailing=pulse(t,39,55,77);
    float lead=pulse(t,6,27,51)+pulse(t,60,82,106);
    float lift=pulse(t,394,435,501);
    fan+=.026f*(1-i)*(lead+lift)-.072f*close;
    mcp+=close*(.57f-.068f*i)-lead*(.19f-.058f*i)-lift*(.24f-.088f*i);
    pip+=trailing*(.46f-.075f*i)+.22f*i*pulse(t,397,415,437);
    dip+=.22f*pulse(t,43,57,79);
    // The palm lies against a comparatively flat surface at the heart.
    mcp*=1-.73f*heart;pip*=1-.68f*heart;dip*=1-.68f*heart;
    fan+=.048f*heart*(1-i);
   }
   if(glove&&sign>0){
    // Two separate beats. Straighten the lifted finger at the middle
    // joint, leaving a slight, relaxed flexion at the tip.
    float straight=lift*(i<2);
    mcp-=.21f*straight;pip-=.105f*straight;dip-=.044f*straight;
    if(i>=2){
     float relax=pulse(age,167+4*i,183+4*i,219+4*i);
     mcp-=.073f*relax;pip-=.142f*relax;
    }
   }
   // Ease back from hyperextension at the count. The two raised
   // fingers keep a soft tip, with the others flexed into the palm.
   if(glove&&sign>0&&i<2){
    mcp+=lift*(i?.109f:.115f);
    pip+=lift*(i?.078f:.041f);
    // The middle straightens after the first finger. Let the pad
    // follow the moving knuckle instead of moving the whole ray.
    float release=pulse(age,132,143,158);
    float relax=ease(age,148,164);
    pip+=lift*(i?.128f:.063f)+release*(i?.17f:.018f);
    dip=max((i?.063f:.035f)*lift,dip);
    mcp+=lift*(i?.05f:.009f)*relax;
    float follow=pulse(age,158+i,178+i,202+i);
    pip+=follow*(i?.172f:.055f);
    mcp+=follow*(i?.172f:.11f);
   }
   if(!glove&&heart>0){
    fan-=heart*((float[]){.065f,.014f,-.016f,-.054f})[i];
    // Let fingertips settle in sequence on the woven panel.
    fan*=1-.54f*heart;
    fan-=heart*((float[]){.081f,.008f,-.032f,-.062f})[i];
    // The heel lands first. Keep the palm open for the response,
    // then bring the fingers gradually to rest against the cloth.
    float land=ease(age,247+3*i,283+3*i);
    pip+=heart*((float[]){.125f,.11f,.097f,.076f})[i]*(1.f-land);
    mcp+=heart*((float[]){.03f,.024f,-.046f,-.087f})[i];
    mcp+=heart*(.021f+.023f*i);
    dip+=settle*(.033f+.009f*i);
   }
   if(!glove&&sign>0&&state==FREE){
    float reach=pulse(age,58,79+i*3,115);
    mcp+=reach*((float[]){.04f,.12f,.24f,.29f})[i];
    pip+=reach*((float[]){.04f,.17f,.25f,.35f})[i];
    dip-=reach*.1f;
    fan*=1-.72f*reach;
    // A descending arc at the fingertips keeps the extended index
    // clear of the folded ring and little fingers in profile.
    mcp+=reach*((float[]){-.051f,.056f,.10f,.16f})[i];
    pip+=reach*((float[]){.069f,.106f,.124f,.117f})[i];
    dip+=reach*((float[]){.086f,.069f,.11f,.111f})[i];
   }
   if(glove&&sign>0&&state==FREE){
    // On "alive" the two lifted fingers draw together, the last
    // two uncurl and a more open palm follows the gaze.
    float yield=ease(age,151+i*2,173+i*2)*(1-ease(age,204,238));
    float unfurl=pulse(age,156+3*i,178+3*i,206+3*i);
    if(i<2){
     mcp+=yield*(i?.085f:.01f)-.14f*unfurl;
     pip*=1-.78f*yield;
     dip*=1-.63f*yield;
    }else{
     mcp+=.08f*yield;
     pip+=yield*(i==2?.17f:.23f);
    }
    fan*=1-.95f*yield;
    if(i<2){
      float emphasis=pulse(age,137,150,165);
      mcp+=emphasis*(i?-.14f:-.066f);
      pip+=emphasis*(i?.19f:.085f);
      dip+=emphasis*(i?.07f:.02f);
    }
    float soft=ease(age,171+i,186+i)*(1-ease(age,208,235));
    float edge=ease(age,104,117)*(1-ease(age,127,136));
    mcp=mcp*(1-soft)+soft*((float[]){.11f,.17f,.235f,.285f})[i];
    pip=pip*(1-soft)+soft*((float[]){.18f,.23f,.276f,.32f})[i];
    dip=dip*(1-soft)+soft*((float[]){.09f,.11f,.14f,.16f})[i];
    fan-=soft*((float[]){.09f,.02f,-.008f,-.032f})[i];
    if(i==0)pip+=edge*.18f;
    // Keep the counting fingers close together and relaxed at the
    // tips. Maintain the thumb/ring contact throughout this beat.
    if(i<2){
     float count=ease(age,124,139)*(1-ease(age,154,170));
     fan+=count*(i?.084f:-.093f);
     // Flexion of the long finger settles behind the index.
     // Keep the profile soft without breaking the two-tap silhouette.
     pip-=count*(i?.134f:.086f);
     dip-=count*(i?.07f:.034f);
     mcp+=count*(i?.055f:.043f);
     pip+=count*(i?.064f:.03f);
     dip+=count*(i?.065f:.045f);
    }
   }
   if(state==FREE&&!glove&&sign>0){
    // On the quiet reply the heel lands before the four pads.
    // Release the index first while the ulnar side stays gathered.
    float trail=pulse(age-3.4f*i,225,252,285);
    float departure=pulse(age-3.9f*i,328,359,387);
    mcp+=trail*(.02f+.042f*i)+departure*(.057f*i-.059f);
    pip+=trail*(.036f+.039f*i)+departure*(.052f*i-.029f);
    dip+=departure*(.019f+.014f*i);
   }
   if(lamps>0){
    // The ulnar side stays cupped as the radius turns. Proximal
    // release precedes the middle joint and finally the fingertip.
    float t=age+2.64f-((float[]){-.21f,1.23f,1.63f,.76f})[i];
    float lead=ease(t,404,420),follow=ease(t,407,422),tip=ease(t,409,423);
    float a=((float[]){.736f,.78f,.83f,.88f})[i];
    float b=((float[]){.874f,.971f,1.10f,1.185f})[i];
    float c=((float[]){.27f,.39f,.49f,.52f})[i];
    float lift=pulse(t,416,428,452);
    float soft=pulse(t,424,444,479);
    float x=((float[]){-.093f,.024f,.087f,.145f})[i]-.126f*lift+.074f*soft;
    float y=((float[]){.313f,.38f,.425f,.47f})[i]-.04f*lift+.107f*soft;
    float z=((float[]){.164f,.191f,.209f,.222f})[i]-.054f*lift;
    mcp+=lamps*(a+lead*(x-a)-mcp);
    pip+=lamps*(b+follow*(y-b)-pip);
    dip+=lamps*(c+tip*(z-c)-dip);
    fan+=lamps*(((float[]){-.078f,.045f,.122f,.173f})[i]-fan);
   }
   if(tuck>0){
    // Relax each finger into a soft curl, then open the upper
    // knuckles while keeping a slight hook in the little finger.
    float e=pulse(age-2*i,405,431,488);
    mcp+=tuck*(((float[]){.89f,.84f,.98f,1.02f})[i]-.61f*e-mcp);
    pip+=tuck*(1.09f+.107f*i-.82f*e-pip);
    dip+=tuck*(.36f+.05f*i-.20f*e-dip);
    fan+=tuck*(((float[]){-.067f,.038f,.09f,.133f})[i]-fan);
   }
   if(!glove&&state==STUDY){
    // The raised hand rests lightly on the sash. Below it the ring
    // and little fingers settle first, keeping a loose hollow palm.
    float lower=sign<0,soft=.018f*breath;
    mcp=((float[]){.105f,.208f,.299f,.387f})[i]+lower*.102f+soft;
    pip=((float[]){.333f,.474f,.653f,.761f})[i]+lower*.29f+soft;
    dip=.42f*pip;
    fan=((float[]){-.062f,.014f,.105f,.192f})[i];
   }
   float angles[]={mcp,mcp+pip,mcp+pip+dip};
   // A small distal convergence naturally overlaps in projection. Preserve
   // spacing of the knuckles from the artist's actual bind pose.
   fan+=((float[]){.046f,-.012f,-.066f,-.114f})[i];
   V ray=unit(v(1,fan,0));
   loop(j,3)aim[j]=along(mul(ray,cosf(angles[j])),v(0,0,1),-sinf(angles[j]));
  }
  // Hinge the fourth and fifth metacarpals in the palm. Their
  // proximal joints move with the pad, independent of finger curl.
  HandMap base=map[0];
  if(i==2||i==3){
   float a=(i==2?.139f:.303f)*palmCup;
   base=hmBend(base,v(32,-9,0),v(1,0,0),v(cosf(a),.28f*a,-sinf(a)));
  }
  loop(j,3){
   int id=3*i+j;
   V from=hmRead(restDigit[id][0]),to=hmRead(restDigit[id][1]);
   map[id+1]=hmBend(j?map[id]:base,from,sub(to,from),aim[j]);
  }
 }
 SkinPoint live[sizeof skinRest/sizeof *skinRest];
 loop(i,(int)(sizeof skinRest/sizeof *skinRest)){
  const SkinDatum *s=skinRest+i;
  V p=hmRead(s->p),n=v(s->n[0],s->n[1],s->n[2]);
  V pos=zero,normal=zero;
  loop(j,3){
   if(!s->w[j])break;
   float t=s->w[j]*(1.f/255);
   HandMap m=map[s->bone[j]];
   V q=add(m.origin,hmRotate(m,p));
   if(!s->bone[j]){
    float edge=ease(-p.y,3,39)*ease(p.x,28,88);
    q.z-=edge*14.f*palmCup;
    q.y+=edge*4.f*palmCup;
   }
   pos=along(pos,q,t);
   normal=along(normal,hmRotate(m,n),t);
  }
  V norm=unit(normal);
  const TrimHand *surface=&handFinish[glove][i];
  float relief=surface->relief,web=surface->web;
  int colour=surface->colour;
  pos=along(pos,norm,relief);
  if(glove&&sign>0&&web>0){
   // At full opposition flatten the fold over the head of the thumb
   // metacarpal. The liner shares the motion of the two adjacent bones.
   V crease=between(p,add(map[14].origin,hmRotate(map[14],p)),.54f);
   pos=between(pos,crease,.78f*web*max(hold,count));
  }
  if(lamps+tuck>0.f){
    float cup=palmCup*(lamps+tuck);
    pos.z+=cup*surface->pressure;
    norm=unit(rise(norm,cup*surface->crease));
    colour=dye(colour,1.f+cup*surface->shade);
    colour=hmBlendDye(colour,0xe6835a,lamps*surface->warmth);
  }
  live[i]=(SkinPoint){along(wrist,hmRotate(world,pos),scale),hmRotate(world,norm),colour};
 }
 // Compress the two pads against their common tangent plane. The six
 // landmarks sample the HM08 distal thumb and the folded ring finger.
 // A tenth of a millimetre clearance keeps their shading unambiguous.
 if(glove&&sign>0&&state==FREE&&age>=133&&age<168){
   float pressure=ease(age,133,136)*(1-ease(age,165,168));
   V c=between(live[380].p,live[196].p,.5f);
   V outward=add(live[380].n,add(live[346].n,live[376].n));
   V inward=add(live[196].n,add(live[225].n,live[432].n));
   V n=unit(sub(outward,inward));
   loop(j,(int)(sizeof skinRest/sizeof *skinRest)){
    int b=skinRest[j].bone[0];
    if(b!=15&&b!=9&&b!=8)continue;
    SkinPoint *s=live+j;
    V d=sub(s->p,c);
    float dist=dot(d,d);
    if(dist>=.00030f)continue;
    float w=pressure*(1-ease(dist,.000064f,.00030f));
    float side=b==15?-1.f:1.f;
    float move=clamp(.00005f-side*dot(n,d),-.0026f,.001f);
    s->p=along(s->p,n,w*side*move);
    s->n=unit(between(s->n,mul(n,-side),.41f*w));
    s->c=dye(s->c,1.f-.24f*w);
   }
 }
 // Linear skinning rotates the normals around the joints but cannot
 // describe the compressed web or the flexor crease. Recover the
 // moving knuckle surface from incident triangles in the close views.
 if(fine&&state==FREE&&sign>0&&age<380){
  V bent[sizeof skinRest/sizeof *skinRest]={0};
  loop(i,(int)(sizeof skinFaces/sizeof *skinFaces)){
   const unsigned short *tri=skinFaces[i];
   V a=live[tri[0]].p,b=live[tri[1]].p,c=live[tri[2]].p;
   V face=unit(cross(sub(b,a),sub(c,a)));
   if(dot(face,add(add(live[tri[0]].n,live[tri[1]].n),live[tri[2]].n))<0)
    face=mul(face,-1);
   loop(k,3)bent[tri[k]]=add(bent[tri[k]],face);
  }
  loop(i,(int)(sizeof skinRest/sizeof *skinRest)){
   float weight=(skinRest[i].bone[0]==16?.14f:glove?.37f:.19f)*(1.f-ease(age,354,380));
   live[i].n=unit(between(live[i].n,unit(bent[i]),weight));
  }
 }
 loop(i,(int)(sizeof skinFaces/sizeof *skinFaces))loop(k,3){
  int idx=skinFaces[i][sign<0?2-k:k];
  SkinPoint t=live[idx];
  // Material 235 expects its seam at u=.145. Trace that line around
  // the dorsal/palmar boundary, with grain running down the finger.
  put(t.p,t.n,t.c,glove?235:255,handFinish[glove][idx].grain,
      (skinRest[idx].p[0]*(1.f/64.f)+26.f)*.0034f);
 }
 if(glove){
  V seal=along(along(wrist,axis,.054f),back,.0169f);
  azulejo(seal,back,axis,radial,.014f,0xd9a464);
 }else if(fine&&sign>0){
  // Fit the signet to the ring finger, following the proximal
  // phalanx as it moves away from the plane of the palm.
  HandMap bone=map[7];
  V a=hmRead(restDigit[6][0]),b=hmRead(restDigit[6][1]);
  V center=add(bone.origin,hmRotate(bone,between(a,b,.49f)));
  V anchor=along(wrist,hmRotate(world,center),scale);
  V length=unit(hmRotate(world,hmRotate(bone,sub(b,a))));
  V outward=unit(hmRotate(world,bone.z));
  tube(along(anchor,length,-.0026f),along(anchor,length,.0026f),.0097f,.0096f,0xffcc71,12);
  V setting=along(anchor,outward,.0096f);
  tube(along(setting,outward,-.002f),along(setting,outward,.0012f),.0048f,.004f,0xf7c560,8);
  tube(along(setting,outward,.0012f),along(setting,outward,.003f),.0037f,.002f,0x169588,8);
 }
}
static void offeredGlove(V wrist,V fore,V outside,float sign,float offer,float count){
 V axis=unit(rise(fore,.122f*offer+.49f*count-.17f*(sign>0&&state==FREE?pulse(age,162,192,221):0.f)));
 V radial=unit(mul(cross(outside,axis),sign));
 V back=mul(cross(axis,radial),sign);
 // Let the wrist turn first and the fingertips uncurl into the offer.
 float release=sign>0&&state==FREE?(ease(age,122,141)*(1-ease(age,151,175))):0;
 float roll=(1.03f-.73f*count-.28f*release+.18f*(ease(age,154,178)*(1-ease(age,188,210))))*offer;
 if(state==FREE&&sign>0){
  // A soft turn under the reply. Keep the thumb-to-ring pinch
  // on its own beat, then let the palm ease open toward Layla.
  roll+=.16f*pulse(age,98,120,137)-.23f*pulse(age,170,192,228);
 }
 V thumb=along(mul(radial,cosf(roll)),back,sinf(roll));
 gestureHand(wrist,fore,axis,thumb,sign,offer,count,1,1,0);
}
