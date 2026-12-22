// The Bath take records two weapons but only the defending skeleton.
// Retarget a second, separately captured Motus body for the attacking role.
// A wrist-speed crest lands on the approach of the recorded weapons.
// In actor space the entry vector selects the stroke and its mirror.
#ifdef TOUCHE_TEST
static int bypassPartner;
#endif
static StageStroke partnerStroke(int rival,float t){
 StageStroke none={0};
 #ifdef TOUCHE_TEST
 if(bypassCapture||bypassPartner)return none;
 #endif
 int pass=t<=31?0:t<=53?1:2;
 int clip=toucheIndex(pass);
 if(clip<0||toucheRivalLeads[clip]!=rival)return none;
 float elapsed=t-(pass==0?firstBind():pass==1?41:63);
 float lead=pass?10.f:15.f,tail=pass?11.f:15.f;
 if(elapsed<=-lead||elapsed>=tail)return none;
 V travel=sub(toucheVector(clip,0,8),toucheVector(clip,0,2));
 travel=along(travel,sub(toucheVector(clip,3,8),toucheVector(clip,3,2)),.62f);
 int rising=travel.y>.03f,straight=fabsf(travel.x)<.075f&&fabsf(travel.y)<.13f;
 float side=(travel.x<0?-1.f:1.f)*(rising?1.f:-1.f);
 // The point-first drive uses a narrower shoulder arc. Maintain the
 // measured delay between waist and ribs through the four-tick catch.
 return stageAt(straight?2:rising?1:0,(elapsed+lead)/(lead+tail),lead/(lead+tail),
                side,straight?.54f:pass?.71f:.86f);
}

// The other fighter's waist, weight over both ankles and trunk inclination
// come from the same Bath frames as that fighter's wrists and shoulders.
#include "partnerBalance.h"
static float partnerGuard(int rival,float t,V *result){
 #ifdef TOUCHE_TEST
 if(bypassCapture||bypassPartner)return 0;
 #endif
 int pass=t<=31?0:t<=53?1:2;
 int clip=toucheIndex(pass);
 if(clip<0||toucheRivalLeads[clip]==rival)return 0;
 float elapsed=t-(pass==0?firstBind():pass==1?41:63);
 float start=pass?-10.f:-15.f,end=pass?10.f:14.f;
 if(elapsed<=start||elapsed>=end)return 0;
 float sample=8.f+elapsed*(elapsed<0?-8.f/start:8.f/end);
 int j=clamp((int)sample,0,15);
 const short *a=partnerBalance[clip][j],*b=partnerBalance[clip][j+1];
 *result=mul(between(v(a[0],a[1],a[2]),v(b[0],b[1],b[2]),sample-j),.0001f);
 return ease(elapsed,start,start*.5f)*(1-ease(elapsed,4,end));
}
