// Rain Court. The actors' attention is anchored to their shared action,
// independent of render cadence. Turns are local to the neck. The rigid
// helmet and the hair roots inherit the same basis as the face.
typedef struct {
 float pitch,turn,tilt,eyes,brace,alarm,air,blink,grit;
} CourtLook;
static CourtLook courtLook(int foe,float tick){
 CourtLook beat={0};
 float bind=tick-firstBind(),hit=tick-cuts[2].hit;
 float read=heldBeat(bind,-12,-6,-2,6);
 float hold=heldBeat(bind,-3,1,5,11);
 float glance=heldBeat(bind,0,4,8,16);
 float decide=heldBeat(hit,-27,-17,-14,-8);
 if(foe){
  // He checks the low bind, sees the opening too late and flinches
  // after the edge clears. Hold his breath until his seat hits stone.
  float seen=pulse(hit,-14,-6,1);
  float pain=heldBeat(hit,0,5,9,23);
  float drop=pulse(hit,22,38,56);
  beat.pitch=-.17f*glance+.06f*decide-.104f*seen-.084f*drop-.425f*ease(hit,43,62);
  beat.turn=-.092f*glance+.096f*decide+.18f*pain-.122f*ease(hit,24,51);
  beat.tilt=.078f*read-.116f*hold+.132f*pain-.157f*ease(hit,23,42);
  beat.eyes=1.74f*read-1.19f*glance+1.53f*seen;
  beat.brace=hold;
  beat.alarm=.65f*decide+.95f*seen;
  beat.blink=pulse(hit,0,3,9);
  beat.air=.33f*seen+.18f*drop;
  beat.grit=.66f*hold+.86f*pain;
 }else{
  // He loads behind the right shoulder. Keep his attention on Nadir
  // through the cut, then follow the fall with eyes before chin.
  float drive=heldBeat(hit,-16,-7,2,14);
  float letGo=heldBeat(hit,6,15,21,31);
  float follow=ease(hit,18,44);
  beat.pitch=-.092f*hold+.064f*decide-.122f*drive-.172f*follow;
  beat.turn=.135f*read-.078f*hold-.159f*drive+.096f*letGo;
  beat.tilt=-.081f*glance+.129f*drive-.043f*follow;
  beat.eyes=1.35f*read-1.5f*glance+2.88f*ease(hit,11,26)-1.04f*follow;
  beat.brace=.75f*hold+.8f*decide;
  beat.air=.35f*pulse(hit,0,7,14)+.1f*pulse(hit,35,48,71);
  beat.grit=.74f*drive+.32f*hold;
 }
 return beat;
}
