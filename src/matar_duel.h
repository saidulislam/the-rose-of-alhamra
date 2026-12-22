// Nadir is in mid-cast when Mirror lands. Keep the interrupted phase in
// combat time so an unrendered tick cannot lose the source of the gesture.
static int reflectedPhase;
static V reflectedOrigin;
static inline float rainEcho(void){
 return mirrorFlash && !curse ? 1-ease(26-mirrorFlash,0,15):0;
}
static inline float rainLoad(float remaining){
 // Gather behind the left heel, pushing the sword up past the ear.
 // The foot leaves the floor only on the last crest.
 return ease(castLength-remaining,0,15)*ease(remaining,0,10);
}
static inline float crestLoad(int id){
 if(id!=1||ch!=2||state!=PLAY||magicType!=2)return 0;
 float k=curse?1:rainEcho();
 int t=curse?curse:reflectedPhase;
 return k*rainLoad(t)*ease(51-t,0,18);
}
