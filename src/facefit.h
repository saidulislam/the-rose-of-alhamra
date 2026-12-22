static inline float padAt(float x,float width){float k=x/width,t=1-k*k;return t>0?t*t:0;}
#include "faces.h"
#include "sculpt.h"
#include "lidEdges.h"
// The lid margins already form a contiguous corneal patch. Keep the
 // eyeball's UVs in skull coordinates as the eyelids move across it.
static const unsigned short eyeTriangles[28]={0,1,2,3,36,37,38,39,524,525,526,527,572,573,574,575,588,589,590,591,608,609,610,611,624,625,626,627};

// Combat draws a shared face topology in the current streaming vertex
// buffer. Iris and lip corners have independent material and UV attributes.
// The ear pass in auricle.h appends up to 2 * 20 * 15 triangles.
enum {
 HEAD_POINTS=577, IRIS_PATCHES=sizeof eyeTriangles/sizeof eyeTriangles[0],
 HEAD_PACKED=HEAD_POINTS+3*IRIS_PATCHES+3*(FACE_TRIS-FACE_INNER),
 HEAD_EAR_LIMIT=2*20*15*3, HEAD_ELEMENTS=3*FACE_TRIS+HEAD_EAR_LIMIT
};
static void headOrder(GLushort *order){
 memcpy(order,faceIndex,3*FACE_INNER*sizeof(*order));
 loop(k,IRIS_PATCHES)loop(j,3)order[3*eyeTriangles[k]+j]=HEAD_POINTS+3*k+j;
 for(int i=3*FACE_INNER;i<HEAD_ELEMENTS;i++)order[i]=HEAD_POINTS+3*IRIS_PATCHES+(i-3*FACE_INNER);
}
static GLuint headElements;
static int headUnavailable;
static int prepareHeadElements(void){
 if(headElements)return 1;
 if(headUnavailable)return 0;
 GLushort order[HEAD_ELEMENTS];
 headOrder(order);
 glGenBuffers(1,&headElements);
 if(headElements){
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,headElements);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER,sizeof order,order,GL_STATIC_DRAW);
  GLint bytes=0;
  glGetBufferParameteriv(GL_ELEMENT_ARRAY_BUFFER,GL_BUFFER_SIZE,&bytes);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,0);
  if(bytes==sizeof order)return 1;
  glDeleteBuffers(1,&headElements);
  headElements=0;
 }
 headUnavailable=1;
 return 0;
}
static void flushPackedHead(GLuint tex){
 if(floorDraw>=0)floorMesh(floorDraw,0);
 int extra=num-HEAD_PACKED;
 if(num>peak)peak=num;
 bindMode(-1);
 glBindTexture(GL_TEXTURE_2D,tex);
 glBufferData(GL_ARRAY_BUFFER,num*sizeof(Vertex),data,GL_STREAM_DRAW);
 glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,headElements);
 glDrawElements(GL_TRIANGLES,3*FACE_TRIS+(extra<=HEAD_EAR_LIMIT?extra:0),GL_UNSIGNED_SHORT,0);
 glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,0);
 if(extra>HEAD_EAR_LIMIT)glDrawArrays(GL_TRIANGLES,HEAD_PACKED,extra);
 num=0;
}
// Deform anatomical landmarks in head space. The same eyelid contour
// carries the lash line at every distance. Keep the lip interior separate.
static void emitHead(Cranial q,int cell,float scale,FacePose pose,float length,int packed){
 Vertex mesh[HEAD_POINTS];
 const short (*m)[10]=castFit[cell];
 // Matched vertices along the two lid margins. The upper lid travels
 // farther and slides over the cornea before meeting the lower lid.
 static const unsigned short lids[14][2]={
  {246,7},{161,163},{160,144},{159,145},{158,153},{157,154},{173,155},
  {466,249},{388,390},{387,373},{386,374},{385,380},{384,381},{398,382}};
 Inflection act=pose.inflect;
 float blink=pose.blink;
 float warmth=max(0.f,pose.smile);
 float tension=max(0.f,pose.knit);
 float asym=((float[]){-.18f,.28f,-.16f,.12f,.21f,-.31f,.25f,-.14f,.13f})[cell];
 float lipY=m[13][1]/64.f;
 float amp=pose.drop*(1-.18f*pose.smile)*(1-.95f*pose.seal);
 const Relief *rest=headRelief(cell);
 float compress=act.pressure*(1-amp);
 float press=tension*(1-.73f*amp)+.31f*pose.seal+.47f*compress;
 // The chin follows the jaw. At large vowels the lower incisors
 // descend further than they retreat, with a little forward glide.
 float hinge=.141f*amp,cs=cosf(hinge),sn=sinf(hinge);
 float smileLift=warmth*(1-.23f*amp);
 float gather=.35f*pose.squint+.46f*smileLift+.25f*act.cheek;
 // The jaw rotates about a joint just anterior to the ear. Move
 // the whole mandible out of the socket slightly on the open vowel.
 // Articulation at the lower vermilion stays independent of this mass.
 float chinDrop=amp*(.81f+.19f*amp);
 float jawSlide=(1.05f*pose.uneven+.58f*act.side)*amp;
 float lead=act.side*(1-.54f*pose.round);
 // As the reply lands, carry the corner back toward the ear and
 // gather the lower lid. Keep articulation free at the centre.
 float answer=(cell==8&&state==FREE)?heldBeat(age,307,326,359,386):0;
 float gatherLip=cell==8&&state==FREE?clamp(pose.round,0,1)*heldBeat(age,268,275,344,354):0;
 // His answer is silent. Let the cheek bunch and lift on its
 // leading side while the inner edge of the lip remains sealed.
 float assent=cell==7&&state==FREE?heldBeat(age,351,362,369,387):0;
 float release=cell==7&&state==FREE?heldBeat(age,333,349,382,397):0;
 float pad=clamp(.65f*act.cheek+.35f*warmth,0,1);
 float elevate=pad*(1.f-.5f*blink);
 float joy=.73f*answer*(1-.32f*amp)*(1-.48f*clamp(pose.round,0.f,1.f));
 // The cheek already lifts the lower lid on both smiles. Let the
 // upper lid clear the pupil without lowering the cheek. Compute
 // both margins once for each eye, independent of mesh density.
 static const float restingLid[9]={-.043f,.307f,.108f,.219f,-.026f,.269f,-.052f,.095f,.209f};
 float soften=restingLid[cell]*(1-.58f*warmth)*(1-clamp(pose.wide,0,1));
 float narrow=.18f*pose.squint-.081f*pose.wide+.052f*max(0.f,pose.gazeY);
 if(state==FREE){
  if(cell==7){
   soften-=.105f*heldBeat(age,321,337,373,381);
   soften-=.105f*heldBeat(age,223,235,251,264);
  }else soften+=.088f*answer+.075f;
  // Leave room above the raised cheek. The lower lid is already
  // gathered by the cheek mask and does not need a second squeeze.
  soften-=.093f*gather+.045f*pose.wide;
  if(cell==7)soften-=.17f*tension;
 }
 float closure[2];
 loop(side,2){
  float skew=(side?1.f:-1.f)*(.053f*pose.uneven+.132f*blink);
  float close=blink+(1-blink)*(narrow+skew);
  closure[side]=clamp(close,-.23f,1.f)+soften*(1-blink);
 }

 loop(i,577){
  const short *p=m[i];
  float x=p[0]/64.f,y=p[1]/64.f,z=p[2]/64.f;
  if(i<468){x=rest[i].x;y=rest[i].y;z=rest[i].z;}
  float sign=x<0?-1:1,ax=fabsf(x);
  float lid=p[5]/256.f,jaw=p[6]*.0001f;
  // The neutral atlas for Layla already has elevated corners.
  // Restore the neutral line before animating her smile.
  float smile=pose.smile-(cell==8?.51f*(1-warmth):0);
  float corner=p[7]*.0001f*(smile*(1+.62f*asym*sign)+.31f*lead*sign);
  float brow=p[8]*.0001f*pose.knit*(1-.8f*asym*sign);
  float close=closure[x>=0];
  float d=lid*close;
  float tint=p[9]*.025f*(1-.17f*ease(y,104,137));
  float flushTone=0;
  if(i<468){
   // Lift cheek volume under the outer eye. The lower lid gathers
   // with a smile while the inner brow draws down on exertion.
   const Relief *a=rest+i;
   // Pull the frontalis up over the forehead with the medial brow.
   // Corrugator action draws the brow inward without dragging the lid.
   float inner=act.inner*(1+.16f*sign*pose.uneven);
   float furrowed=a->glabella*clamp(tension+.23f*inner,0.f,1.f);
   y-=5.03f*inner*a->innerBrow+(1.7f*inner+1.19f*pose.raise)*a->frontalis;
   x-=sign*(.97f*furrowed+.81f*a->innerBrow*inner);
   z+=.78f*inner*a->innerBrow-.9f*furrowed;
   tint*=1-.083f*furrowed;
   float orbit=padAt(ax-39,23)*padAt(y-2,14);
   float cheek=padAt(ax-49,32)*padAt(y-34,34);
   if(cell==8){
    // Recess the infraorbital plane on the three-quarter view.
    z-=cheek*(3.15f+1.85f*warmth);
    x-=sign*cheek*(2.01f+1.61f*warmth);
   }
   float lift=.61f*warmth+.21f*pose.squint+.23f*act.cheek;
   // Drape a broad falloff from the outer orbit down to the jaw.
   // Preserve the lid seam and the bridge. The far cheek must turn
   // away from the key before reaching the side of the head.
   float sidePlane=padAt(ax-67.f,23.f)*padAt(y-36.f,43.f);
   float hollow=padAt(ax-54.f,22.f)*padAt(y-70.f,28.f);
   if(cell==8){
    z-=sidePlane*4.35f;
    x-=sign*sidePlane*2.13f;
   }
   // A continuous cheek plane links the zygomatic arch to the
   // masseter. Fit each side before the moving jaw opens, keeping
   // the eyelid and vermilion free. Values are in head space.
   static const float contour[9][3]={
    {2,3,1},{2,4,2},{3,5,1},{1,3,1},{1,4,2},
    {2,3,1},{2,4,2},{5,8,4},{2,3,2}};
   const float *shape=contour[cell];
   float arch=padAt(ax-57,34)*padAt(y-31,31);
   float fullness=padAt(ax-48,27)*padAt(y-68,36);
   float gatherPad=padAt(ax-46,27)*padAt(y-30,26)*lift;
   x+=sign*(shape[1]*fullness-shape[0]*arch+.94f*gatherPad);
   z+=shape[2]*fullness-.66f*shape[0]*arch+1.23f*gatherPad;
   y-=2.83f*gatherPad;
   tint*=1.f-sidePlane*.043f+.017f*hollow+.031f*gatherPad;
   float outer=padAt(ax-49,27)*padAt(y+19,15);
   float muzzle=padAt(ax,41)*padAt(y-lipY,21);
   float alar=padAt(ax-15,10)*padAt(y-48,12);
   float stretch=padAt(ax-26,19)*padAt(y-lipY,16);
   float upper=padAt(y+18,16)*padAt(ax-33,31);
   float medial=padAt(ax-20,18)*padAt(y+16,14);
   float raise=pose.raise+pose.uneven*sign;
   y-=upper*(5.69f*raise+2.1f*pose.wide)+medial*pose.raise*1.98f;
   z+=upper*raise*.72f;
   y-=pose.wide*orbit*padAt(y+4,6)*(1-blink)*1.45f;
   float fold=padAt(ax-36,19)*padAt(y+8,5);
   tint*=1.f-.068f*tension*medial-.145f*fold*(1.f-blink);
   float socket=padAt(ax-37,22)*padAt(y-6,10);
   // Zahra has a deep painted lower rim. Ease its second shadow.
   tint*=1.f+(cell==1?.075f:cell==8?.045f:-.082f)*socket;
   // The orbicularis draws the corners in. Spreading the lips draws
   // them laterally and shortens the vertical extent of the red border.
   float lip=padAt(y-lipY,12)*padAt(ax,28);
   x+=sign*(4.1f*stretch+.78f*muzzle)*pose.stretch;
   z+=lip*(1.5f*pose.seal-1.25f*pose.stretch);
   y+=lip*(lipY-y)*(.19f*pose.seal+.117f*pose.stretch);
   corner+=pose.uneven*sign*pose.smile*.21f*stretch;
   float pursing=amp*(1-warmth*.6f)+.93f*pose.round;
   // Rounded vowels shorten the opening at the corners. The lips
   // bulge forward together. Avoid a crease at the mouth centre.
   float oval=clamp(pose.round,0,1);
   float pull=clamp((ax-1)*.066f,0,1)*padAt(ax-19,31)*padAt(y-lipY,19);
   x-=sign*(2.f*pose.round*stretch+5.2f*oval*pull);
   z+=3.54f*pose.round*muzzle;
   y+=orbit*(.34f*pose.gazeY-lift*(lid<0?1.36f:.51f))*(1-blink);
   y-=cheek*lift*3.7f+outer*(2.4f*tension+3.9f*pose.smile*asym*sign);
   y-=alar*(1.2f*tension+1.35f*warmth);
   x+=sign*(.94f*alar*tension+cheek*lift-2.8f*pursing*stretch);
   // Rounded cornea, cheek plane and chin pad in profile.
   z+=orbit*(1.7f-.7f*close)+cheek*(1.2f+2.6f*lift);
   z+=padAt(ax,27)*padAt(y-119,20)*2.4f;
   z+=muzzle*(1.1f+2.2f*pursing)-stretch*warmth*1.8f;
   tint*=1-.09f*alar-.066f*padAt(ax,19)*padAt(y-58,8);
   // Combinations matter. A smile raises the fat pad and tightens the
   // lid below the pupil, while the nasolabial seam sinks inward.
   // A clenched jaw presses the masseter outward into the temple.
   float engage=clamp(gather+.21f*lead*sign,0,1.18f);
   float jawSet=press*a->jowl;
   float furrow=a->fold*(.21f*press+.68f*smileLift+.23f*amp);
   float lowerLift=a->lowerLid*engage*(1-blink)*.78f;
   y-=a->cheek*engage*2.88f+lowerLift*1.42f;
   z+=a->cheek*engage*1.95f+lowerLift*1.42f-1.9f*furrow;
   tint*=1-.165f*furrow-.065f*lowerLift-.074f*press*a->temple;
   x+=sign*(jawTension[cell]*jawSet+.63f*press*a->temple+1.31f*engage*a->cheek);
   // Curl the lower lip in on a seal. Project the centre of the upper
   // lip during a rounded vowel, retract it under spread and tension.
   // The dimple travels upwards behind the leading corner. Let the
   // chin pad bunch on a hesitant closed mouth, then release on speech.
   float dimple=a->dimple*engage;
   // The cheek pad rises toward the outer eye on a squeeze, then
   // flattens when speaking. Preserve the eyelid seam through closure.
   float pack=clamp(engage*(1.f-.65f*amp)+.17f*press,0.f,1.f);
   float pocket=pack*(1.f+.15f*sign*asym);
   y-=pocket*(1.8f*a->cheek+1.23f*a->dimple+.59f*(1-blink)*a->lowerLid);
   x+=sign*(.96f*pocket*a->cheek-.84f*amp*a->jowl);
   z+=pocket*(1.72f*a->cheek-1.29f*a->fold-.89f*a->dimple);
   tint*=1.f-.07f*pocket*a->fold;
   if(assent>0){
    float pull=assent*(1.f+.13f*sign);
    y-=pull*(2.52f*a->cheek+1.64f*a->dimple+1.23f*a->lowerLid*(1-blink));
    z+=pull*(2.f*a->cheek-1.48f*a->dimple-1.39f*a->fold);
    tint*=1.f-pull*(.09f*a->dimple+.12f*a->fold);
   }
   if(joy>0){
    float pull=joy*(1-.09f*sign);
    float bunch=a->dimple+.43f*a->fold;
    float tether=p[7]*.0001f;
    y-=pull*(tether*1.62f+1.67f*bunch+1.92f*a->cheek);
    z-=pull*(tether*1.79f+1.34f*bunch);
    x+=pull*sign*(tether*1.72f+.83f*bunch);
    tint*=1.f-.11f*bunch*pull;
    y-=a->lowerLid*pull*(1-blink)*.96f;
   }
   if(state==FREE){
    // Draw the centre of the relaxed lip into the seal instead
    // of carrying the whole mouth forward as the corners spread.
    y+=a->lowerLip*(lipY-y)*.13f*release;
    // Draw the commissures back over the teeth. The closed smile
    // rolls the lower lip towards the incisors, especially on /v/.
    corner*=1-.41f*warmth;
    float border=padAt(y-lipY,18)*padAt(ax,39);
    float tuck=clamp(.36f+.42f*warmth+.27f*compress-.25f*amp,0,1);
    z-=border*(4.5f*tuck+3.92f*oval)+2.2f*stretch*warmth;
    y+=border*(lipY-y)*(.24f*tuck+.08f*oval);
    z-=a->lowerLip*pose.seal*2.65f;
    z-=muzzle*2.11f*release;
    x-=sign*stretch*(1.32f*warmth+1.45f*max(0.f,pose.stretch));
    z-=muzzle*(3.23f*warmth+1.8f*compress)*(1-.6f*oval);
    y+=a->lowerLip*(lipY-y)*(.23f*warmth+.08f*compress);
    // Carry the cheek and lip corners together, leaving the inner
    // margin of the lips free to articulate the word under the smile.
    float leadSide=clamp(1+sign*.48f*lead,.60f,1.4f);
    float pull=leadSide*smileLift*(1-.42f*oval);
    y-=pull*(1.44f*stretch+1.54f*a->cheek+.71f*a->lowerLid*(1-blink));
    z-=pull*(1.36f*a->dimple+1.61f*a->fold);
    x+=sign*pull*stretch*1.48f;
    // The cheek lifts the outer canthus. Keep the central aperture
    // and the inner lip line legible when the smile overlaps speech.
    y-=elevate*(.76f*orbit+1.4f*a->cheek);
    float lower=padAt(ax-47,15)*padAt(y-5,10);
    float squeeze=pad*(1-blink)*lower;
    y-=squeeze*.74f;
    z+=squeeze*1.06f;
    tint*=1.f+.067f*pad*a->cheek-.085f*squeeze;
    z+=elevate*(2.04f*a->cheek+.54f*a->lowerLid);
    float lidPress=clamp(gather*.72f+.29f*pose.squint,0,1);
    float crease=padAt(ax-43,16)*padAt(y-12,5);
    tint*=1-.13f*crease*lidPress;
    z-=.97f*crease*lidPress;
    tint*=1-pull*(.109f*a->fold+.08f*a->dimple);
   }
   z-=1.66f*dimple;
   y-=1.83f*dimple;
   tint*=1-.082f*dimple;
   z+=1.77f*compress*a->mentalis;
   y-=1.89f*compress*a->mentalis;
   x+=sign*alar*(.81f*act.breath+.36f*amp);
   z+=alar*(.59f*act.breath+.33f*amp);
   float curl=pose.seal+.43f*pose.stretch+.29f*compress;
   z+=a->upperLip*(1.73f*pose.round-.93f*curl-.61f*tension);
   z+=a->lowerLip*(1.51f*pose.round-1.9f*curl+.76f*amp);
   z+=a->chin*(.92f*press+.69f*pose.seal);
   y-=a->upperLip*(1.36f*amp+.77f*tension)+a->chin*.93f*press;
   y+=a->lowerLip*(.64f*amp-.87f*pose.seal);
   flushTone=cheek*(.029f+.076f*lift+.039f*tension);
  }
  // Rotate about the condyles instead of dropping a straight slab of
  // lower face. The chin advances with the small joint translation.
  if(jaw>0){
   float v0=y-27.f,w0=z-5.f;
   float jawBody=ease(y-lipY,4.f,33.f);
   float drive=jawBody*jaw;
   y+=jaw*((cs-1)*v0+sn*w0+1.48f*amp)+4.82f*drive*chinDrop;
   z+=jaw*((cs-1)*w0-sn*v0+3.42f*amp)+2.72f*drive*chinDrop;
   x+=jaw*jawSlide;
  }
  y+=d-7.1f*corner+5.2f*brow;
  x+=sign*(3.35f*corner-brow*2.35f);
  z+=.12f*d+.78f*corner+1.18f*brow;

  tint*=1-.19f*ease(y,122.f,140.f)*(1-ease(ax,46.f,67.f));
  // A broad darkening over the jaw roll instead of an abrupt terminator.
  if((state==FREE||state==STUDY)&&cell>=7){
   float returnLine=y+.54f*ax;
   float floorShade=ease(returnLine,110,151)*ease(y,58,87);
   tint*=1.f-(cell==7?.21f:.14f)*floorShade;
  }
  tint=clamp(tint,42,255);
  mesh[i]=(Vertex){crownAt(q,-x*scale,(1.8f-y)*scale*length,z*scale),zero,
   {min(255.f,tint*(1+.7f*flushTone)),tint*(1-.67f*flushTone),tint*(1-.48f*flushTone),255},p[3]/28800.f,p[4]/28800.f};
 }
 // Register the margins in all three axes for an oblique blink. Preserve
 // a hairline gap to keep the narrow triangles from flipping at closure.
 loop(k,14){
  Vertex *a=mesh+lids[k][0],*b=mesh+lids[k][1];
  float gap=dot(sub(a->p,b->p),q.vertical)/scale;
  float seal=gap<.14f?1.f:ease(blink,.5f,1.f);
  if(seal<=0)continue;
  // Stop the painted sclera and catchlights from leaking through
  // a closed lid when the atlas is filtered at an oblique angle.
  float edge=seal*(k%7==0||k%7==6?.5f:1.f)/900.f;
  a->t-=edge*(cell==8?5.6f:3.6f);
  b->t+=edge*2.4f;
  // The upper lid has only a few texels of painted skin to cover
  // the whole cornea during a blink. Select a softer mip near the
  // margin as the skin stretches. Keep the separate lash strip sharp.
  a->c[3]=255-(int)(8.9f*seal);
  V seam=between(a->p,b->p,.63f);
  a->p=between(a->p,along(seam,q.vertical,.07f*scale),seal);
  b->p=between(b->p,along(seam,q.vertical,-.07f*scale),seal);
 }
 if(state==FREE||state==STUDY){
  loop(side,2)loop(k,9){
   int ix=k==0?(side?263:33):k==8?(side?362:133):lids[side*7+k-1][0];
   lashRoot[side][k]=mesh[ix].p;
  }
 }
 // Keep the corners of the mouth in contact where a strong smile
 // and uneven jaw weights could otherwise invert a thin triangle.
 {
  static const unsigned short lips[9][2]={{191,95},{80,88},{81,178},{82,87},{13,14},{312,317},{311,402},{310,318},{415,324}};
  loop(k,9){
   Vertex *a=mesh+lips[k][0],*b=mesh+lips[k][1];
   float gap=dot(sub(a->p,b->p),q.vertical)/scale;
   // A rounded vowel closes progressively at the outer thirds.
   // Keep the aperture open at the centre until a consonant seal.
   float outer=ease(abs(k-4),1.f,3.75f)*clamp(pose.round,0,1);
   if(gatherLip>0){
    // On a pursed vowel the outer halves meet and the central
    // opening becomes taller. Move both edges before enforcing seal.
    float center=1-ease(abs(k-4),0,2.4f);
    float bow=center*amp*gatherLip*4.8f*(1-pose.seal);
    a->p=along(a->p,q.vertical,bow*scale*.61f);
    b->p=along(b->p,q.vertical,-bow*scale*.39f);
    outer=max(outer,gatherLip*ease(abs(k-4),.47f,3.f));
   }
   if(state==FREE&&amp>.04f){
    // A rising lip unveils the upper incisors first. Separate the
    // central margins with less drag at the corners. Preserve seals.
    float light=(.83f+2.41f*smileLift)*(1-ease(abs(k-4),1.1f,4.f));
    float show=light*ease(amp,.04f,.53f)*(1-pose.seal)*(1-.78f*pose.round);
    a->p=along(a->p,q.vertical,show*scale*.8f);
    b->p=along(b->p,q.vertical,-show*scale*.2f);
   }
   float seal=gap<.076f?1.f:max(pose.seal,outer);
   if(seal<=0)continue;
   V seam=between(a->p,b->p,.39f);
   a->p=between(a->p,along(seam,q.vertical,.038f*scale),seal);
   b->p=between(b->p,along(seam,q.vertical,-.038f*scale),seal);
  }
 }
 loop(t,FACE_INNER){
  const unsigned short *k=faceIndex[t];
  Vertex *a=mesh+k[0],*b=mesh+k[1],*c=mesh+k[2];
  V norm=mul(cross(sub(b->p,a->p),sub(c->p,a->p)),10000.f);
  a->n=add(a->n,norm);b->n=add(b->n,norm);c->n=add(c->n,norm);
 }
 loop(i,577)mesh[i].n=unit(mesh[i].n);
 // Give the cheek a single soft highlight under the eye. Small triangles
 // pulled by the lower lid can otherwise cast a sharp blue streak down
 // the cheek when a smile catches the moonlight. Work in the head frame
 // so the bounce follows the face, and leave the mobile lash margin alone.
 if(state==FREE||state==STUDY){
  loop(i,468){
   float x=rest[i].x,y=rest[i].y,ax=fabsf(x);
   float plane=padAt(ax-28,26)*padAt(y-23,31)*ease(y,5,12);
   float jaw=padAt(ax-44,45)*padAt(y-104,35)*ease(ax,19,46);
   if(plane+jaw<=0)continue;
   V front=along(q.front,q.right,-x*.0105f);
   V arc=unit(along(front,q.vertical,.105f-jaw*.89f));
   float blend=(cell==8?.92f:.49f)*plane+.31f*jaw;
   mesh[i].n=unit(between(mesh[i].n,arc,blend));
  }
 }
 int first=num;
 if(packed){
  memcpy(data+num,mesh,sizeof mesh);
  num+=HEAD_POINTS;
 }else loop(t,FACE_INNER){
  data[num++]=mesh[faceIndex[t][0]];data[num++]=mesh[faceIndex[t][1]];data[num++]=mesh[faceIndex[t][2]];
 }
 // Draw a dedicated iris material on the original triangles. Skin and
 // lashes remain fixed when the eye turns, with no extra draw calls.
 // Increase apparent iris size a little to keep the dark rim readable
 // in a wide shot. Anchor the adjustment at the moving pupil itself.
 float irisScale=state==PLAY?.88f:state==FREE?.889f:.956f;
 float centerY=.71f+pose.gazeY;
 float spacing=cell>=7?38.21f:38.f;
 // Register both pupils together. The lower lid can rise past the
 // neutral axis on a full smile. Compensate for that displacement
 // while retaining the signed look up/down and the natural blink.
 float irisShift=0;
 if(state==FREE){
  V axis=between(between(mesh[159].p,mesh[145].p,.5f),
                 between(mesh[386].p,mesh[374].p,.5f),.5f);
  float midpoint=1.8f-dot(sub(axis,q.p),q.vertical)/(scale*length);
  float offset=centerY-midpoint;
  irisShift=(offset-clamp(.52f*pose.gazeY-.22f,-1.36f,1.41f))*(1-ease(blink,.05f,.6f));
 }
 loop(k,IRIS_PATCHES){
  int tri=eyeTriangles[k];
  loop(j,3){
   int ix=faceIndex[tri][j];
   Vertex *a;
   if(packed){a=data+num++;*a=mesh[ix];}
   else a=data+first+3*tri+j;
   float centerX=pose.gazeX+(m[ix][0]<0?-spacing:spacing);
   float y=1.8f-dot(sub(a->p,q.p),q.vertical)/(scale*length);
   a->u=centerX+irisScale*(m[ix][0]/64.f-centerX);
   a->t=centerY+irisScale*(y-centerY+irisShift);
   // Interpolated distance from the moving lash line. Blue is
   // free on the procedural eye and carries the lid coordinate.
   a->c[2]=m[ix][5]>0?0:m[ix][5]<0?255:127;
   a->c[3]=204;
  }
 }
 for(int i=FACE_INNER;i<FACE_TRIS;i++)loop(j,3){
  int idx=faceIndex[i][j];
  Vertex a=mesh[idx];
  // Interpolate depth from the upper incisors to the lower lip in
  // the moving mouth instead of sampling a stretched strip of skin.
  // The incisal edge is fixed in skull space while the lips move.
  // UV.x carries the deformed width, blue the distance below the
  // central resting lip. Cancel the additive light in the shader.
  float below=1.8f-dot(sub(a.p,q.p),q.vertical)/(scale*length)-rest[13].y;
  a.u=-dot(sub(a.p,q.p),q.right)/scale-rest[13].x;
  a.c[2]=(unsigned char)clamp(96.f+below*8.f,0.f,255.f);
  a.t=(idx==78||idx==308)?.5f:m[idx][6]>0?1.f:0.f;
  a.c[3]=128;
  data[num++]=a;
 }
}
// Studio export, silhouette editing and shadow batches consume triangles.
static void castHead(Cranial q,int cell,float scale,FacePose pose,float length){
 emitHead(q,cell,scale,pose,length,0);
}
