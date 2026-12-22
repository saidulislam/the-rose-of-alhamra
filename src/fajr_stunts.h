// Presentation only. After the last live sweep the hilt returns by the
// short route while the point finishes the cut on the far side. Each
// captain has a different exit line. Use the actual cutting hand for a
// reverse cut (including Khalid's echoed attack), never the actor number.
typedef struct {
 float draw, lift, fan, turn, sink, brake;
} ExitLine;
static ExitLine exitLine(int id){
 static const ExitLine captain[7]={
  {.073f,-.053f,.18f,.38f,.044f,.37f}, // catch the descending chop low
  {.068f, .075f,.38f,.49f,.015f,.29f}, // high, short moulinet
  {.039f,-.033f,.29f,.28f,.034f,.42f},
  {.050f, .099f,.41f,.42f,.019f,.32f}, // outside shoulder
  {.107f, .027f,.08f,.29f,.033f,.31f}, // withdraw along the thrust
  {.059f, .053f,.33f,.37f,.025f,.35f},
  {.071f, .034f,.39f,.56f,.045f,.46f}
 };
 if(id==1)return captain[clamp(ch,0,6)];
 if(id)return (ExitLine){.057f,.027f,.25f,.33f,.031f,.36f};
 if(lunging())return (ExitLine){.113f,.049f,.09f,.34f,.024f,.32f};
 if(combo==2)return (ExitLine){.069f,.081f,.32f,.45f,.031f,.43f};
 if(combo==1)return (ExitLine){.056f,.069f,.25f,.34f,.022f,.33f};
 return (ExitLine){.077f,-.026f,.31f,.43f,.032f,.37f};
}
static float exitPhase(int id,float f){
 float end=id?.516f:combo==2?.785f:lunging()?.56f:.67f;
 return clamp((f-end)/(1-end),0.f,1.f);
}
static float exitBeat(float f,float crest){
 return ease(f,0,crest)*(1-ease(f,crest,1));
}
static void recoverBlade(int id,float f,float *hand,float *level,float *radius,
 float *yaw0,float *pitch,float *roll0,float *twist,float *lean,float *bend){
 float t=exitPhase(id,f);
 if(t<=0)return;
 ExitLine line=exitLine(id);
 int back=id?(id==1&&ch==5?echoCut==1:mob[id].type==1):combo==1;
 float side=back?-1:1;
 // The shoulder checks the pull. Turn the knuckles out, take in the
 // elbows and lift the point into guard, in that order.
 float check=exitBeat(t,line.brake-.105f);
 float wrist=exitBeat(t,line.brake);
 float point=exitBeat(t,line.brake+.16f);
 float raise=ease(t,.23f,.68f)*(1-ease(t,.68f,1));
 *twist+=side*(.093f*check-.039f*point);
 *lean+=.042f*check-.061f*point;
 *bend+=line.sink*wrist;
 *hand+=side*(.174f*wrist-.038f*point);
 *radius-=line.draw*wrist;
 *level+=line.lift*wrist+.054f*raise;
 *roll0+=side*line.turn*(wrist-.52f*raise);
 *yaw0-=side*line.fan*point;
 *pitch+=(back?.126f:-.121f)*wrist+.202f*raise;
}
