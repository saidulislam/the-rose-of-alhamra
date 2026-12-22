// A continuous neck from the clavicles to the mastoid. The oblique cords
// run behind the jaw hinge. Use skin from the same portrait as the chin.
static void drawThroat(V neck,V f,V r,int lady,V offset){
 int fine=state==STUDY||state==FREE;
 int slices=fine?44:16,rows=fine?14:7;
 flush(0,brocade);bindMode(-1);
 feature4(expr,0,0,0,1);feature4(marks,lady?491:170,lady?132:119,-90,650);
 feature2(gazeLoc,0,0);
 Vertex prev[15],row[15];
 for(int i=0;i<=slices;i++){
  float a=TAU*i/slices,z=cosf(a),x=sinf(a);
  V ray=add(mul(f,z),mul(r,x));
  for(int j=0;j<=rows;j++){
   float t=j/(float)rows,h=t*.154f-.027f;
   float b=fabsf(x)-(.21f+.70f*t);
   float cord=.0041f/(1+71*b*b)*max(0.f,z);
   float larynx=(lady?.0016f:.0037f)*padAt(x,.37f)*max(z,0.f)*padAt(t-.39f,.19f);
   float rad=(lady?.053f:.064f)+.013f*(1-ease(t,0,.33f))+.009f*ease(t,.46f,.89f)+cord+larynx;
   V at=along(along(rise(neck,h),f,t*.009f),ray,rad);
   // Blend the throat into the raised jaw. The front follows the
   // hyoid sooner than the nape, leaving the low collar undisturbed.
   float slope=0;
   if(lady){
    float span=.51f-.23f*z;
    float u=clamp((t-.24f)/span,0.f,1.f);
    at=along(at,offset,smooth(u));
    // Preserve soft fill from the collar on the underside of the jaw.
    slope=dot(ray,offset)*3.f*u*(1.f-u)/(.154f*span);
   }
   V n=unit(rise(along(ray,r,204.f*b*cord*(x>0?1:-1)),.2f-.54f*t-slope));
   // Fade from the scarf contact into the cast shadow of the mandible.
   // Soften sternomastoid highlights without striping the moving neck.
   float shadeLine=.39f+.156f*(1-z)-.07f*x;
   float jaw=ease(t,shadeLine-.20f,shadeLine+.29f);
   float shade=clamp(222.f-91.f*jaw+9*z+10*(cord/.0041f)-38*padAt(t-.166f,.22f),60,217);
   if(!lady&&!fine)shade*=1.f-.45f*ease(t,.20f+.09f*(1-z),.56f+.09f*(1-z));
   if(lady)shade+=min(26.f,30.f*max(0.f,slope))*jaw;
   // Occlusion under the beard and veil. Fade the shadow toward
   // the collar so the light under the chin never cuts a bright wedge.
   if(fine){
    float under=ease(t,.08f+.06f*(1-z),.52f+.08f*(1-z));
    if(lady)shade*=1.f-.18f*under;
    else shade=79.f+27.f*(1.f-under)+8.f*z;
   }
   float u=(lady?822:520)+14*x+2*sinf(a*3+t*4),vv=(lady?792:776)-27*t;
   row[j]=(Vertex){at,n,{shade,shade*.985f,shade*.99f,255},u/900,vv/900};
   if(i&&j){
    data[num++]=prev[j-1];data[num++]=row[j-1];data[num++]=row[j];
    data[num++]=prev[j-1];data[num++]=row[j];data[num++]=prev[j];
   }
  }
  memcpy(prev,row,(rows+1)*sizeof(Vertex));
 }
 flush(-1,sky[6]);
}

// Layla's neck is fitted after headModel resolves her nod and lean.
// veilNeck and its axes are the same collar frame used in princess().
static void throat(V neck,V f,V r,int lady){
 if(!lady)drawThroat(neck,f,r,0,zero);
}
static void laylaThroat(Cranial q){
 V offset=sub(crownAt(q,0,-.085f,-.012f),veilNeck);
 offset.y=0;
 drawThroat(veilNeck,veilFront,veilRight,1,offset);
}
