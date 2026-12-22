// An actor holds the thought while a line is spoken. Interpolate in
// expression space; never drive head orientation or audio with this bank.
//          brow  inner bias  wide  knit cheek smile lead press 
typedef struct { int at; float raise,inner,bias,wide,knit,cheek,smile,lead,press; } Thought;
static const Thought zaydThought[]={
 { 85,.21,.38,.14,.22,.28,.04,-.06,.04,.23},
 {117,.12,.42,.03,.24,.32,.05,-.07,.07,.20},
 {139,-.17,.12,-.24,-.07,.78,.04,-.21,-.09,.24},
 {151,-.11,.21,-.24,.12,.56,.06,-.15,-.13,.52},
 {169,.46,.76,-.13,.65,.18,.08,-.05,-.07,.22},
 {193,.19,.52,.20,.47,.12,.19,.04,.23,.06},
 {213,.23,.69,.20,.39,.09,.46,.19,.37,.08},
 {239,.01,.20,.08,.19,.02,.65,.48,.26,.05},
 {264,.03,.17,-.05,.06,.03,.67,.57,.09,.32},
 {328,.12,.18,-.09,.21,.04,.23,.16,.06,.37},
 {347,.22,.36,.11,.39,.06,.18,.12,.12,.56},
 {369,.11,.17,.09,.23,.04,.52,.42,.28,.36},
 {409,.05,.11,.05,.11,.06,.29,.27,.07,.21}
};
static const Thought laylaThought[]={
 { 85,.13,.38,.21,.21,.22,.09,.18,.05,.27},
 {157,.29,.69,.08,.37,.17,.11,.18,-.12,.08},
 {202,.10,.28,-.10,.22,.20,.12,.16,-.10,.47},
 {239,.06,.14,.19,.15,.19,.18,.29,-.09,.33},
 {258,-.21,.22,.16,-.07,.36,.12,.17,-.08,.45},
 {274,.04,.31,.08,.11,.23,.09,.13,-.22,.17},
 {289,.43,.61,-.09,.66,.08,.09,.11,-.14,.04},
 {303,.27,.78,-.22,.50,.17,.20,.17,-.08,.22},
 {315,.02,.35,-.16,.32,.09,.31,.34,-.21,.17},
 {336,.06,.14,-.12,.43,.03,.52,.50,-.35,.05},
 {350,.15,.29,.07,.42,.05,.61,.62,-.17,.14},
 {367,.14,.32,.10,.36,.03,.41,.38,.14,.17},
 {381,.09,.15,.05,.20,.04,.74,.68,-.10,.12},
 {409,.10,.19,.12,.24,.06,.38,.36,.12,.11}
};
static void directExpression(FacePose *v,int girl,int t){
 const Thought *bank=girl?laylaThought:zaydThought;
 int n=girl?sizeof laylaThought/sizeof(Thought):sizeof zaydThought/sizeof(Thought);
 int i=1;while(i<n-1&&t>bank[i].at)i++;
 Thought a=bank[i-1],b=bank[i];
 float u=ease(t,a.at,b.at);
 float hold=heldBeat(t,70,100,398,426);
 // Stop lip seals, rounded vowels and smile corners competing for
 // the same vertices. The cheek can still rise behind a closed mouth.
 float relax=1-.27f*max(0.f,v->round)-.12f*v->drop;
 #define PLAYKEY(dst,key,strength) do{float next=(a.key+(b.key-a.key)*u); dst+=(next-(dst))*hold*(strength);}while(0)
 PLAYKEY(v->raise,raise,.90f);
 PLAYKEY(v->inflect.inner,inner,.88f);
 PLAYKEY(v->uneven,bias,.88f);
 PLAYKEY(v->wide,wide,.84f);
 PLAYKEY(v->knit,knit,.91f);
 PLAYKEY(v->inflect.cheek,cheek,.95f);
 PLAYKEY(v->smile,smile,.94f);
 PLAYKEY(v->inflect.side,lead,.89f);
 PLAYKEY(v->inflect.pressure,press,.61f);
 #undef PLAYKEY
 v->smile*=1-hold*(1-relax);
 v->squint+=hold*(.04f+.28f*v->knit+.09f*v->inflect.cheek-v->squint);
 // Smile motion already acts on the lower lids. Lift just the upper
 // lid to retain a strip of iris in three-quarter profile.
 v->wide+=hold*(girl?.46f:.32f)*v->inflect.cheek;
}
