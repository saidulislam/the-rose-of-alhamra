// Milliseconds in the four masters. A loop lands on "back" using the
// preroll BEFORE that marker. There is no extra beat at the splice.
enum { HUM, SAND, SEA, BLOOM };
enum { MEMORY, THREAD, MERCY, DEFEAT, MARKET, RIVER, NIGHTROAD, BELLS,
       PALACE, ASH, RAINFIGHT, JADE_CUE, DROWNED, KEEP, TOWER, RUSH, WARD,
       REST, HOME, WATER, WINDOW, SCORE_COUNT };
typedef struct {
 int track,mark,pulse,back,end,splice,fade;
} ScorePart;
static const ScorePart parts[SCORE_COUNT]={
 //                  entry  pulse   loop    out  overlap fade
 [MEMORY]  ={HUM,        0,   0,   1100, 66900,1050,1250},
 [THREAD]  ={HUM,    13490,   0,   1200, 66800,1150,1040},
 [MERCY]   ={HUM,    49830,   0,  13490, 66700,1340,1060},
 [DEFEAT]  ={HUM,    37600,   0,   1100, 66600,1060,1520},
 [MARKET]  ={SAND,     190, 365,   6220, 64710, 730, 960},
 [RIVER]   ={SEA,      170, 365,   6230, 64800, 730,1120},
 [NIGHTROAD]={SEA,  162120,   0,   1100,179630,1000,1300},
 [BELLS]   ={BLOOM,   3200,   0,   1700, 20200,1050,1100},
 [PALACE]  ={SAND,   23760, 366,  23760, 64710, 730, 660},
 [ASH]     ={SEA,    45350, 365,  23800, 64720, 730, 760},
 [RAINFIGHT]={SEA,   71100, 364,  71100,117430, 730, 740},
 [JADE_CUE]    ={SAND,   69840, 364,  69840,104830, 730, 700},
 [DROWNED] ={BLOOM,  69650, 360,  69650,115730, 720, 830},
 [KEEP]    ={BLOOM, 128940, 357,  69650,139160, 720, 780},
 [TOWER]   ={SEA,   125430, 363, 125430,160270, 725, 790},
 [RUSH]    ={SEA,   150590, 363, 125430,160270, 725, 740},
 [WARD]    ={BLOOM, 132510, 357,  69650,139160, 720, 810},
 [REST]    ={BLOOM, 140180,   0,   1010,155970, 970,1090},
 [HOME]    ={BLOOM,   9200,   0,   1220,115740,1150, 830},
 [WATER]   ={SAND,   11700, 366,   6220, 64710, 730, 940},
 [WINDOW]  ={HUM,    25500,   0,   1100, 66900,1050,1050}
};
static int scoreIndex(int track){return track==BLOOM?15:track;}
typedef struct {int at,start,weight;} ScoreVoice;
static ScoreVoice scoreVoice[SCORE_COUNT];
static int activeScore[SCORE_COUNT],activeCount,fadeAt,fadeLen;
static int bedLevel=16384,bedTarget=16384;
static int rootPower[16385];
static void scoreInit(void){
 loop(i,16385)rootPower[i]=(int)(128.f*sqrtf(i)+.5f);
}
static int scoreReady(void){
 loop(j,SCORE_COUNT){
  const ScorePart*p=parts+j;
  if(p->mark>=p->end-p->splice||p->back<p->splice||p->end-p->back<=p->splice||
     p->mark<0||p->splice<=0||p->fade<=0||p->end*24>lengths[scoreIndex(p->track)])return 0;
 }
 return 1;
}
// Called with the device lock. Keep a fading voice alive on a reversal,
// including its read position. A new phrase never seeks an audible buffer.
static void scoreTo(int next,int level){
 bedTarget=level;
 if(next==song)return;
 int ms=next<0?510:parts[next].fade;
 int lead=ms*14;
 if(next>=0){
  const ScorePart*p=parts+next;
  if(song>=0&&parts[song].pulse&&p->pulse&&scoreVoice[song].weight>8192){
   // Put the entrance accent on the nearest pulse of the outgoing phrase.
   int period=parts[song].pulse*24;
   int phase=(scoreVoice[song].at+lead-parts[song].mark*24)%period;
   lead-=(phase+period*3/2)%period-period/2;
  }
  if(!p->pulse)lead=0;
  if(song<0&&activeCount==0)lead=0;
 }
 int n=0,found=0;
 loop(i,activeCount){
  int j=activeScore[i];ScoreVoice*v=scoreVoice+j;
  if(!v->weight)continue;
  v->start=v->weight;activeScore[n++]=j;found|=j==next;
 }
 if(next>=0&&!found){
  scoreVoice[next]=(ScoreVoice){.at=max(0,parts[next].mark*24-lead)};
  activeScore[n++]=next;
 }
 activeCount=n;fadeLen=ms*24;fadeAt=0;song=next;
}
static inline int scoreRead(int j){
 ScoreVoice*v=scoreVoice+j;const ScorePart*p=parts+j;
 short*data=samples[scoreIndex(p->track)];
 int at=v->at++,left=p->end*24-at,k=p->splice*24;
 if(left>k)return data[at];
 if(left==1)v->at=p->back*24;
 int a=left*16384/k;
 return (data[at]*rootPower[a]+data[p->back*24-left]*rootPower[16384-a])/16384;
}
static inline int scoreSample(void){
 int sum=0;
 if(fadeAt<fadeLen){
  // Interpolate squared gains so that total power stays continuous even
  // when a retry or skip interrupts a transition.
  int f=(++fadeAt)*16384/fadeLen;
  int t=((f*f)>>14)*(49152-2*f)>>14;
  loop(i,activeCount){
   int j=activeScore[i];ScoreVoice*v=scoreVoice+j;
   int a=(v->start*v->start)>>14;
   v->weight=rootPower[a+(((j==song?16384:0)-a)*t>>14)];
  }
  if(fadeAt==fadeLen){activeCount=song>=0;activeScore[0]=song;}
 }
 loop(i,activeCount){
  int j=activeScore[i];sum+=scoreRead(j)*scoreVoice[j].weight/16384;
 }
 bedLevel+=clamp(bedTarget-bedLevel,-5,2);
 return (int)((long long)sum*bedLevel/16384);
}
