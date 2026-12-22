static void districtPrompt(const char**prompt,const char**hint,int*color){
 int side=closeTo(station(1))?1:closeTo(station(2))?2:0;
 if(pathChoice){
  if(shelter()&&(!closeTo(north())||pathTicks<40)){
   *prompt=watchCall==1?"X   Tap once more":run.lights&shelter()?"Go to the arch":ch==1&&!run.seals?"Go to the arch":ch==1?"X   Show your seal and tap":"X   Signal the rooftop";
   *hint=run.lights&shelter()?(ch==1?"The watch lifts the latch. A family escapes. You keep your seal.":"A basket comes down. The people below have food."):
    ch==1?(!run.seals?"The door is barred. A seal would convince the watch.":"A family waits behind the side door. Keep your seal."):
    "A child is waiting above the water. Give Layla's two taps.";
   return;
  }
  *prompt=closeTo(north())&&pathTicks>=40?"A   Enter battle":"Go to the arch";
  *hint=ch==6?(council()?"Three seals. The watch will expose Zahir after the last guard.":"Zahir wants her to sound the all-clear. She refuses."):
   ch==1?(pathChoice==1?"Latch shattered. Zahra starts exposed.":"Bronze key found. Start with 85 focus."):
   ch==3?(pathChoice==1?"Channel drained. Safiya's opening wave is delayed.":"The water turns. Your focus is full."):
   ch==4?(pathChoice==1?"Pendulum stopped. The Keeper's first spell is delayed.":"Rift passage. Start beside Bashir with 95 focus."):
   pathChoice==1?"Mirror broken. Khalid starts exposed.":"Parry Khalid, then press X again to give Layla's signal.";
  return;
 }
 int gauge=-1,lo=0,hi=0;
 if(pathAction){
  *hint="B   Leave the mechanism";
  if(ch==1&&pathAction==1){*prompt="Run out of the violet circle";*hint="Let Zahra's pillar strike the latch.";gauge=100*pathTime/72;}
  else if((ch==3||ch==4)&&pathAction==1){*prompt=ch==3?"Hold A   Turn the wheel":"Hold A   Brake the pendulum";gauge=100*pathStep/60;}
  else if(ch==3){*prompt=pathTime<46?"Wait for the glint":pathTime<=82?"L   Reflect now":"Wait for the next wave";gauge=100*pathTime/95;lo=48;hi=86;}
  else if(ch==5&&pathAction==2){*prompt=pathStep?"A   Strike in the marked zone":"X   Guard in the marked zone";gauge=100*pathTime/90;lo=27;hi=71;}
  else{*prompt=ch==6?"The eighth toll":ch==4?"Across the bars":ch==5?"Break the reflection":"The bronze key";*hint="";}
 }else if(ch==6){*prompt=side?"A   Read Layla's signal":"Reach the blue silk";*hint="The guards sustain Zahir's ward.";}
 else if(ch==1){
  *prompt=side==1?"A   Draw the pillar":side==2?"A   Take the key":"Left    Iron latch       Right    Bronze key";
  *hint="Break the latch to expose Zahra or take the key for focus.";
 }else if(ch==3){
  *prompt=side==1?"Hold A   Turn the wheel":side==2?"L   Practice Mirror":"Left    Waterwheel      Right    Mirror";
  *hint="Delay the first wave or reflect the current for full focus.";
 }else if(ch==4){
  *prompt=side==1?"Hold A   Stop the pendulum":side==2?"R   Try Rift":"Left    Brake      Right    Rift";
  *hint="Delay Bashir's magic or cross the bars for a close start.";
 }else{
  *prompt=side==1?"A   Shatter the mirror":side==2?"X   Start the echo":"Left    Break the mirror      Right    Echo";
  *hint="Break his guard or learn the signal that can stop the fight.";
 }
 if(gauge>=0){
  box(309,416,342,18,DARK,220);box(320,423,320,5,0x78637c,255);
  if(hi){box(320+3.2f*lo,422,3.2f*(hi-lo),7,JADE,255);*color=gauge>=lo&&gauge<=hi?JADE:GOLD;}
  else box(320,423,3.2f*gauge,5,GOLD,255);
  uiGem(320+3.2f*gauge,425,6,10,WHITE,255);
 }
}
