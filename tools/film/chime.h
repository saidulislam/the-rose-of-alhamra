// Trailer rig. The weight, neck and ferrule turn around the same pin.
static V chimePin(void){return v(0,3.97f,-7.95f);}
static V eastClapper(void){
#ifdef CHIME_INSERT
 float t=age, a=.095f*cosf(t*.0359f)*expf(-.008f*t);
#else
 float t=rcState()==FREE?age:0;
 float a=.055f*sinf(t*.0359f)*expf(-.012f*t);
#endif
 return along(chimePin(),v(sinf(a),-cosf(a),0),2.214f);
}
static void eastTower(void){
 V pivot=v(0,2.064,-7.95),q=eastClapper();
 eastBronze(pivot,1.19,0);
 tube(rise(pivot,2.36),rise(pivot,2.98),.086,.117,eastGold,18);
 // Dark cast interior, with a warm bevel inside the sound bow.
 const float h[]={.091,.146,.289,.51,1.79},w[]={1.048,.965,.844,.755,.53};
 const int patina[]={0x76402a,0x391f1c,0x20141a,0x180f13};
 V arm=eastZ;
 loop(i,84){
  float t=(i+1)*TAU/84;
  V next=v(sinf(t),0,cosf(t));
  loop(j,4){
   V a=rise(pivot,h[j]),b=rise(pivot,h[j+1]);
   plane(along(a,arm,w[j]),along(b,arm,w[j+1]),along(b,next,w[j+1]),along(a,next,w[j]),unit(rise(mul(arm,-1),-.74)),patina[j],255);
  }
  arm=next;
 }
 V down=unit(sub(q,chimePin()));
 const float y[]={-2.214,-.322,-.312,-.282,-.266,-.236,-.191,-.166,-.136,-.096,-.049,.002,.05,.095,.131,.159,.176,.183};
 const float r[]={.058,.045,.058,.059,.05,.051,.075,.105,.134,.158,.172,.176,.169,.149,.123,.088,.049,0};
 const int metal[]={0x654237,0x9b6538,0xc59355,0x654534,0x764b31,0x90613a,0xb17c46,0xbb854b,0xb88347,0xae7940,0xa87240,0xa16a3e,0x935d37,0x885535,0x805134,0x785032,0x704931};
 loop(j,17)tube(along(q,down,y[j]),along(q,down,y[j+1]),r[j],r[j+1],metal[j],28);
}
