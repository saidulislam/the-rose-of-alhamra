// Half-width of the clean portrait at successive 25-pixel guide lines.
// Continue skin and beard into the unused margin before generating mips.
// Oblique mirrored bands keep hairs and pores at their original scale.
static void padPortraits(SDL_Surface *q){
 if(q->w!=900||q->h!=900)return;
 static const int cuts[9][13]={
  {91,95,98,99,102,101,100,97,95,84,55,20,9},
  {81,88,93,95,97,97,93,88,81,69,48,20,10},
  {82,87,87,89,90,90,86,82,76,68,47,26,11},
  {76,85,90,93,95,94,91,84,78,67,44,18,8},
  {97,101,105,108,108,108,108,110,108,103,87,64,26},
  {85,89,92,93,92,90,88,82,77,63,44,17,7},
  {91,95,97,98,98,98,99,100,97,90,73,41,18},
  {83,91,95,97,98,97,96,94,89,80,63,39,19},
  {78,87,91,96,97,95,92,90,85,78,59,32,15}};
 loop(i,9){
  int center=((int[]){153,152,159,159,156,155,159,153,155})[i];
  int pupil=((int[]){84,95,90,94,83,83,93,91,105})[i];
  loop(y,300){
   unsigned char *row=(unsigned char*)q->pixels+(300*(i/3)+y)*q->pitch+1200*(i%3);
   const int *edge=cuts[i]+y/25;
   int width=edge[0]+(edge[1]-edge[0])*(y%25)/25;
   int band=min(24,width/2);
   for(int sign=-1;sign<=1;sign+=2){
    for(int x=width;x<(sign>0?300-center:center);x++){
     int k=(x-width)%(2*band);
     int sx=width-1-(k<band?k:2*band-1-k);
     unsigned char *dst=row+4*(center+sign*x);
     // Continue past the hairline with clear temple skin. Do not
     // reflect eyebrows, lashes or the outer canthus onto the side.
     int gap=pupil-y;
     if(gap>-26&&gap<61){
      int source=pupil+32+(y+3*x/7)%26;
      unsigned char *skin=row+(source-y)*q->pitch+4*(center+sign*(52+(x+y/7)%22));
      int weight=min(16,min(26+gap,61-gap));
      weight=min(weight,2*(x-width)+1);
      loop(c,3)dst[c]=(skin[c]*weight*3+row[4*(center+sign*sx)+c]*(16-weight)*4)/64;
      dst[3]=255;
     }else memcpy(dst,row+4*(center+sign*sx),4);
    }
   }
  }
 }
}
// Lid motion and the tear line are measured relative to the pupil axis.
// Each eye uses its own deformed lid boundary. Brow and eyelash texture
// coordinates stay independent of the gaze offset.
#define PORTRAIT_FS \
 "if(mode==-1){vec3 q=skinN*inversesqrt(max(.0001,dot(skinN,skinN)));if(c.a<.39){c.a=1.;}else if(c.a<.7){" \
 "float x=abs(uv.x),t=uv.y;" \
 "float y=(c.b-.27*castLight.x-.37647)*31.875;" \
 "float u=max(0.,x-9.1);" \
 "float lobe=x<9.1?x/9.1:(u<6.6?u/6.6:(u-6.6)/6.);" \
 "float crown=4.*lobe*(1.-lobe);" \
 "float back=smoothstep(7.,21.,x);" \
 "float edge=3.26+.64*crown-1.48*back-.30*smoothstep(8.,12.,x);" \
 "float enamel=(1.-smoothstep(edge-1.09,edge+1.16,y))*(1.-smoothstep(15.,23.,x));" \
 "float rim=.78+.22*smoothstep(.01,.45,crown);" \
 "float light=smoothstep(.055,.31,expression.z)*smoothstep(.0,.19,t)*(1.-smoothstep(.63,.92,t));" \
 "vec3 tooth=vec3(.598,.53,.476)*rim*(1.-.47*back)*(.68+.32*smoothstep(-1.25,1.75,y));" \
 "vec3 cavity=mix(vec3(.119,.036,.033),vec3(.34,.127,.097),smoothstep(.52,.86,t)*(1.-smoothstep(6.,20.,x)));" \
 "c.rgb=c.r*mix(cavity,tooth,light*enamel);c.a=1.;" \
 "}else if(c.a<.9){" \
 "vec2 eye=vec2(uv.x-sign(uv.x)*38.,uv.y-.71);" \
 "vec2 place=floor(landmarks.xy*3./landmarks.w);" \
 "float royal=step(.5,place.x)*step(1.5,place.y);" \
 "vec2 xy=eye-gaze;float lid=c.b;" \
 "xy.x-=royal*sign(uv.x)*.21;" \
 "float d=length(xy),ir=1.-smoothstep(6.70+.34*royal,7.60+.34*royal,d);" \
 "float irisEdge=smoothstep(5.24+.34*royal,7.28+.34*royal,d);" \
 "float pupil=1.-smoothstep(3.32+.50*royal,4.05+.50*royal,d);" \
 "float shade=.37+.705*smoothstep(.016,.49,lid);" \
 "vec3 white=mix(vec3(.527,.488,.454),vec3(.36,.214,.176),smoothstep(6.,17.8,abs(eye.x)));" \
 "float hazel=step(1.5,place.y)*step(1.5,place.x)+step(.5,place.x)*(1.-step(1.5,place.x))*(1.-step(.5,place.y));" \
 "vec2 radial=xy/max(1.,d);" \
 "float spoke=sin(33.*radial.x+24.*radial.y)*sin(12.*radial.x-27.*radial.y);" \
 "vec3 iris=mix(vec3(.33,.184,.11),vec3(.367,.26,.151),hazel);" \
 "iris*=(.63+.68*smoothstep(-4.2,4.7,xy.y))*(1.-.69*irisEdge)*(.94+.19*spoke);" \
 "vec3 base=mix(white,mix(iris,vec3(.037,.024,.020),pupil),ir);" \
 "vec2 hi=xy+vec2(2.18,1.66)+.48*gaze;" \
 "vec2 sky=xy-vec2(2.7,1.32);" \
 "float film=(1.-smoothstep(5.,8.,d))*(1.-smoothstep(.09,.61,expression.x))*smoothstep(.03,.24,lid);" \
 "c.rgb=mix(base*shade*abs(expression.w),vec3(.106,.063,.044),smoothstep(.31,.78,expression.x))*mix(1.,c.g,.67);" \
 "c.rgb+=film*(vec3(.797,.786,.752)*(1.-.06*royal)*exp(-dot(hi,hi)*(.83-.22*royal))+vec3(.085,.117,.138)*(1.-.35*royal)*exp(-dot(sky,sky)*.42)+vec3(.093,.132,.174)*(1.-smoothstep(.03,.51,lid)));" \
 "float reflection=clamp(.17+.68*q.x+.25*q.y,0.,1.);" \
 "c.rgb+=vec3(.135,.169,.195)*film*(.38+reflection)*(1.-smoothstep(1.2,3.6,length(hi)));" \
 "float wet=smoothstep(.76,.92,lid)*(1.-smoothstep(.925,1.,lid));" \
 "if(rainCourt>.5){" \
 "float skylight=(1.-smoothstep(.09,.58,expression.x))*smoothstep(.09,.4,lid);" \
 "c.rgb+=skylight*(vec3(.32,.42,.51)*exp(-dot(hi,hi)*.23)+vec3(.076,.066,.05)*ir*(1.-pupil));" \
 "}" \
 "c.rgb+=vec3(.147,.129,.104)*wet*(1.-smoothstep(.08,.52,expression.x))*(1.-smoothstep(7.,16.,abs(eye.x)));" \
 "if(expression.w<0.){" \
 "float window=exp(-dot(hi*vec2(.64,1.13),hi*vec2(.64,1.13)));" \
 "vec2 wick=xy-vec2(2.77,1.82)+.31*gaze;" \
 "c.rgb+=film*(window*vec3(.22,.236,.25)+vec3(.165,.107,.074)*exp(-1.32*dot(wick,wick)));" \
 "c.rgb+=wet*vec3(.051,.073,.084)*(1.-smoothstep(5.,16.,abs(eye.x)))*(1.-expression.x);" \
 "}" \
 "c.a=1.;" \
 "}else if(landmarks.z<0.&&expression.w==1.){" \
 "vec3 hue=texture2D(image,uv,1.46).rgb;" \
 "float lift=smoothstep(-.71,.78,dot(q,vec3(-.74,.23,.63)));" \
 "vec3 bounce=mix(vec3(.73,.76,.96),vec3(1.22,1.07,.96),lift);" \
 "float under=1.-smoothstep(.3,.69,c.r);" \
 "c.rgb=hue*(c.rgb+.023*under)*bounce+vec3(.011,.012,.013)*under;c.a=1.;" \
 "}else if(landmarks.w>649.5&&landmarks.w<650.5&&landmarks.z>=0.&&c.a<.96){" \
 "vec3 fiber=texture2D(image,uv,-.12).rgb;" \
 "float ribbon=.61+.21*sin(uv.x*912.+uv.y*17.)+.18*sin(uv.x*1608.-uv.y*25.);" \
 "float turn=clamp(q.z,.0,1.);" \
 "float glint=max(.0,1.-abs(q.y-.22+.16*q.x));" \
 "float glint2=max(.0,1.-abs(q.y+.28+.08*q.x));" \
 "float sun=smoothstep(-.63,.96,dot(q,vec3(-.79,.42,.45)));" \
 "float edge=max(0.,dot(q,vec3(.88,.33,-.35)));" \
 "float back=max(0.,dot(q,vec3(-.84,.25,-.42)));" \
 "vec3 breaklight=vec3(.24,.35,.49)*edge*edge+vec3(.68,.39,.21)*back*back;" \
 "vec3 sheen=vec3(.14,.105,.084)*pow(glint,7.)+vec3(.063,.072,.084)*pow(glint2,10.);" \
 "vec3 shade=vec3(.035,.028,.026)+fiber*vec3(.91,.73,.61)*(.47+.58*sun);" \
 "c.rgb=c.rgb*(shade+(.61+.62*ribbon)*(sheen*(.68+.36*turn)+.52*breaklight));c.a=1.;" \
 SIMA_SKIN
