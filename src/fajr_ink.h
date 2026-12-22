// The same balcony, seen twice from the road. Draw in ink over the existing
// Alhamra panorama. Frame ages drive every event, including skipped draws.
static void inkOval(float x,float y,float w,float h,int c,int a){
 V q=v(x,y,0),u=v(x+w,y,0);
 loop(i,32){float t=TAU*(i+1)/32;V r=v(x+w*cosf(t),y+h*sinf(t),0);uiTri(q,u,r,c,a);u=r;}
}
static void inkLamp(float x,float y,float size,float strength){
 if(strength<=0)return;
 int a=min(255,255*strength);
 loop(i,5)inkOval(x,y,size*(1.1+i*.62),size*(1.1+i*.62),0xffb953,a/(7+i*4));
 uiGem(x,y,size*.47,size,0xffab3e,a);
 uiGem(x,y,size*.26,size*.65,0xfff3bb,a);
}
static void patrolPage(void){
 int t=secondAt?age-replyAt:-200,gap=min(secondAt-callAt,38),late=t>=97;
 int ink=0x080e1c;
 uiFade(0,540,late?0x26091d:0x132138,190,51);
 float drift=calm?0:16*ease(t,-39,97);
 // A horseshoe arch, its gilded reveal and the parapet in silhouette.
 for(int side=-1;side<=1;side+=2){
  V last=zero;
  loop(j,49){
   float u=j/48.f*1.91f;
   V q=v(480+side*324*sinf(u),277-267*cosf(u),0);
   if(j){
    plane(last,q,v(480+480*side,q.y,0),v(480+480*side,last.y,0),zero,ink,255);
    uiStroke(last,q,3,0xc88d4a,240);
    V a=along(last,v(side,0,0),11),b=along(q,v(side,0,0),11);
    uiStroke(a,b,1.4,GOLD,177);
    if(j%2==0)uiGem(q.x+side*27,q.y,4,6,0x975a3c,176);
   }last=q;
  }
 }
 box(0,0,960,11,ink,255);
 int x=472+drift;
 inkOval(x,196,57,52,ink,255);
 box(x-57,196,114,190,ink,255);
 box(x-64,192,128,5,0x784737,255);
 box(x-67,201,134,3,GOLD,186);
 box(x,120,1,27,GOLD,255);uiGem(x,128,3,6,GOLD,255);
 loop(j,3){
  int px=x+(j-1)*31;
  int glow=j==1&&!late?0xae5535:0x382338;
  inkOval(px,238,12,18,glow,255);box(px-12,237,24,34,glow,255);
  box(px-1,219,2,51,ink,255);
 }
 box(x-74,270,148,12,ink,255);box(x-75,271,150,2,0xba8144,255);
 loop(j,11)uiGem(x-60+12*j,278,3,3,0xc48650,192);
 float flame=late?0:.47f+.07f*sinf(frame*.085f)+.59f*max(pulse(t,-1,3,21),pulse(t-gap,-1,3,20));
 inkLamp(x,246,12+12*flame,flame);
 for(int s=-1;s<=1;s+=2){
  int a=x+118*s;
  box(a-13,246,26,130,ink,255);inkOval(a,246,13,20,ink,255);
  box(a-19,260,38,6,ink,255);uiGem(a,224,2,6,GOLD,222);
  inkLamp(a,277,5,late?.21:.8);
 }
 uiFade(296,375,ink,0,255);box(0,375,960,165,ink,255);
 uiRule(165,375,630,170);
 loop(i,2){
  int px=463+34*i,done=late?t>=131+gap*i:i?secondAt&&age>=secondAt:callAt>0;
  uiGem(px,349,9,11,ink,255);uiGem(px,349,6,8,done?JADE:0x807574,255);
  if(!late&&t>=i*gap)inkLamp(px,349,9,1);
 }
 if(!calm&&t>77&&t<118)box(0,0,960,540,ink,255*pulse(t,77,97,118));
 flush(5,0);
 mid(396,0,GOLD,late?"ON THE ROAD HOME":"BEFORE THE PATROL");
 mid(427,1,WHITE,late?(t<168?"Zayd knocks again.":"This time the balcony stays dark."):t>=0?"Two taps from Layla. Come home safe.":!callAt?"A    Tap Dawn against the gate":"A    Tap again");
 mid(498,0,JADE,"B    Skip");flush(4,font);
}
static void homeVignette(void){
 if(watchAge>151)return;
 // Small illuminated cutaway, clear of the arch and the navigation prompt.
 int x=pathChoice==2?117:843,y=220,c=0x101422;
 float u=ease(watchAge,1,65);
 uiBand(x-79,y-88,158,178,23,c,246);
 uiRule(x-55,y-79,110,151);uiRule(x-55,y+80,110,151);
 inkOval(x,y-12,51,53,0x9c5240,255);box(x-51,y-12,102,70,0x9c5240,255);
 inkOval(x+12,y-30,21,21,0xffc47a,255);
 if(ch==1){
  box(x-51,y-12,48*(1-u),70,c,255);box(x+51-48*(1-u),y-12,48*(1-u),70,c,255);
  loop(j,2){
   float z=x-27+u*37-21*j,b=y+17+17*j;
   inkOval(z,b-7,6,8,c,255);
   plane(v(z-6,b,0),v(z+6,b,0),v(z+12,y+58,0),v(z-12,y+58,0),zero,c,255);
  }
 }else{
  box(x-51,y-7,47,65,c,255);box(x-51,y-11,55,4,c,255);
  inkOval(x-14,y-22,6,7,c,255);box(x-19,y-17,11,9,c,255);
  int b=y+5+u*36;
  uiStroke(v(x-14,y-15,0),v(x+13,y-9,0),4,c,255);box(x+12,y-10,2,b-y+12,c,255);
  inkOval(x+13,b,14,8,c,255);box(x-2,b-6,30,3,GOLD,245);
  box(x-51,y+58-u*27,102,u*27,0x174450,180);
 }
 inkLamp(x+34,y+8,7,u);
}
static const char*dispatchHeading(void){
 const char*head[]={"The torn sash","The boatman's debt","A light across the water","The reservoir","The stolen seal","The last stair","The bell brake"};
 return ch==4&&!orders.secured?"The accusation":ch==1&&(run.lights&ARCH)?"Through the side door":head[ch];
}
static const char*dispatchLine(void){
 switch(ch){
 case 0:return "Zahir took Layla while you were out. Blue silk catches on the gate.";
 case 1:return run.lights&ARCH?"The family is safe. The ferryman waits on the west bank.":"Zahra let a boatman escape. Find him on the west bank.";
 case 2:return "Layla has tied two turns in the silk. Answer her at the grille.";
 case 3:return run.lights&COURT?"From the roof a child points out the floodgate. Nine bells will open it.":"Every channel runs to one gate. The ninth toll will open it.";
 case 4:return orders.secured?"'Drown the witnesses.' Your seal, in Zahir's hand. You know Khalid's tell.":"Khalid guards the keep. He believes you ordered the flood.";
 case 5:return "Zahir needs Layla to sound the all-clear. She refuses.";
 default:return "Layla has held the brake alone. Reach her before the ninth toll.";
 }
}
static void homecoming(void){
 int f=run.lights;
 const char *a=f&PACT?"Khalid held the stair":f&PAPER?"The order survived":"The tower fell";
 const char *b=f&REPLY?"Layla heard you":smithsReady()?"Salma came":ferrymen()?"The skiffs came":"The gates held";
 char line[124];snprintf(line,sizeof line,"%s     /     %s     /     %d of 2 homes answered",a,b,savedHomes());
 mid(444,0,JADE,line);
}
