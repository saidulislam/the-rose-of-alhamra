// Neck gestures are additive to the existing weight transfer. Read the
// bind in advance, follow its break, then react to the first support.
// Angles are in radians. No displacement of shoulders, wrists or weapons.
typedef struct {
 float pitch,turn,tilt,eyes,brace,alarm,air,blink,grit;
} DuelLook;
static DuelLook duelLook(int foe,float tick){
 DuelLook a={0};
 if(cut>=7)return a;
 const Response *fall=answers+cut;
 float b=tick-firstBind(),t=tick-cuts[cut].hit;
 float read=heldBeat(b,-12,-6,-2,6),hold=heldBeat(b,-3,1,5,11);
 float slip=pulse(b,3,10,19),breakaway=pulse(t,-21,-10,0);
 float drive=heldBeat(t,-11,-3,2,14),pain=heldBeat(t,0,5,10,23);
 float catch=pulse(t,2,fall->catchAt,fall->catchAt+17);
 float land=pulse(t,fall->land-10,fall->land+2,fall->land+19);
 float follow=ease(t,fall->catchAt-4,fall->land+5);
 float high=pulse(tick,31,41,52),feint=pulse(tick,54,64,74);
 float anticipate=0,check=0;
 switch(cut){
 case 0: // Harith shelters beneath the high guard. Zayd watches the knee give.
  a.pitch=foe?.102f*read-.124f*hold-.134f*drive+.115f*catch:-.09f*hold-.144f*drive-.235f*follow;
  a.turn=foe?-.143f*breakaway+.124f*catch:.114f*slip-.103f*drive;
  a.tilt=foe?-.116f*hold+.103f*catch:.098f*drive;
  anticipate=.53f*slip;check=.86f*drive;
  break;
 case 1: // Zahra tracks the pass past her shoulder before her guard opens.
  a.pitch=foe?-.071f*hold+.111f*breakaway-.147f*follow:-.128f*slip+.062f*drive-.117f*follow;
  a.turn=foe?.146f*slip-.223f*drive-.162f*catch:-.184f*breakaway+.147f*catch;
  a.tilt=foe?.118f*read-.148f*catch:-.124f*slip+.088f*pain;
  anticipate=.94f*breakaway;check=.46f*catch;
  break;
 case 2: // Nadir checks the low bind, then loses sight of the rising edge.
  a.pitch=foe?-.164f*hold+.079f*slip-.101f*drive-.181f*follow:-.091f*hold-.125f*drive-.178f*follow;
  a.turn=foe?-.096f*hold+.161f*pain:.13f*read-.161f*drive;
  a.tilt=foe?-.103f*hold+.124f*pain-.109f*follow:.124f*drive-.061f*catch;
  anticipate=.52f*slip+.85f*breakaway;check=.85f*hold;
  break;
 case 3: // Safiya looks up on the second crossing and follows the reversal.
  a.pitch=foe?.137f*high-.139f*breakaway-.074f*land:.105f*high-.14f*drive-.18f*follow;
  a.turn=foe?-.16f*high+.201f*drive:.143f*high-.162f*breakaway;
  a.tilt=foe?-.111f*high+.13f*catch:.119f*high-.101f*drive;
  anticipate=.61f*high+.83f*drive;check=.76f*breakaway;
  break;
 case 4: // Bashir braces twice. Look at his planted point before his face.
  a.pitch=foe?-.125f*read-.116f*hold+.093f*catch-.111f*land:-.126f*drive-.18f*catch-.108f*follow;
  a.turn=foe?.11f*hold-.14f*catch+.091f*land:-.094f*hold+.162f*drive;
  a.tilt=foe?.105f*pain-.078f*land:-.08f*hold+.117f*catch;
  anticipate=.46f*drive;check=.88f*hold+.89f*breakaway;
  break;
 case 5: // Khalid looks over the departing shoulder, tries to stand.
  a.pitch=foe?-.095f*slip+.115f*breakaway+.127f*pulse(t,51,65,78):-.112f*hold+.089f*catch;
  a.turn=foe?.211f*breakaway-.223f*catch+.132f*follow:-.135f*slip+.186f*drive;
  a.tilt=foe?-.108f*hold-.138f*catch:.104f*slip-.092f*drive;
  anticipate=.98f*breakaway;check=.71f*hold;
  break;
 case 6: // Zahir takes the feint. Zayd holds him in view until the second knee.
  a.pitch=foe?.081f*high+.121f*feint-.156f*drive+.083f*catch:-.093f*hold+.078f*feint-.115f*drive-.26f*follow;
  a.turn=foe?-.103f*high+.187f*feint-.156f*drive:.118f*high-.144f*feint+.13f*drive;
  a.tilt=foe?.09f*hold-.12f*feint+.143f*pain:-.079f*high+.086f*feint-.117f*drive;
  anticipate=.58f*high+.91f*feint;check=.75f*hold+.88f*drive;
  break;
 }
 a.eyes=(foe?.92f:.68f)*read-1.07f*hold+(foe?1.4f*anticipate:2.2f*follow);
 a.brace=clamp(.65f*hold+.71f*check,0,1);
 a.alarm=foe?anticipate:.44f*anticipate+.28f*catch;
 a.grit=foe?.59f*hold+.85f*pain+.45f*land:.41f*hold+.79f*drive;
 a.air=foe?.24f*anticipate+.19f*land:.19f*catch;
 a.blink=foe?0:pulse(t,fall->land+4,fall->land+8,fall->land+15);
 return a;
}
