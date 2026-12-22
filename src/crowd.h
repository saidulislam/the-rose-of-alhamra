static void rivalCoat(int id,UniformDye u){
 Figure *g=&figure[id];
 courtCoat(id,g->hip,g->neck,g->chestDir,g->crossDir,u.field,u.sash,g->gold,u.jewel,u.silk);
}
// The main thread has finished all movement, arm IK and collision tests.
// Two persistent CPU workers can now tessellate clothing and hands from
// that pose while the main thread draws legs and heads. Only the main thread
// ever submits OpenGL work. Preserve face, coat, cap and arm draw order.
enum { LANES=2, COSTUMES=5, COSTUME_VERTS=24576 };
typedef struct {
 Vertex mesh[COSTUME_VERTS],face[HEAD_PACKED];
 int coat,total,tests,problems;
 float deepest;
 V anchor,seen,look;int parked,district;
 SDL_sem *finished;
} Costume;
typedef struct {
 Vertex scratch[400000];
 SDL_sem *start;
 SDL_Thread *thread;
 int stop;
} Tailor;
static Tailor atelierCPU[LANES];
static Costume garments[COSTUMES+1];
static int sewing,opened,unavailable;
static int fitEscorts;
// During a two-person finish each tailor owns a single actor. Keep the
// output in its scratch arena until the corresponding draw on the GL
// thread. A lane has one publisher and exactly one semaphore consumer.
static int fittingPair;
static struct {int coat,total,tests,problems;float deepest;} panels[LANES];
static V dressPos;
static float dressYaw,dressFreedom;
static void dressDraw(int first){
 if(first)SDL_SemWait(garments[2].finished);
 int start=first?0:dressPrefix;
 int total=(first?dressPrefix:dressCount)-start;
 if(num+total>400000){puts("robe overflow");exit(7);}
 memcpy(data+num,atelierCPU[1].scratch+start,total*sizeof(Vertex));num+=total;
}
static int SDLCALL stitch(void *arg){
 Tailor *worker=arg;
 data=worker->scratch;
 for(;;){
  SDL_SemWait(worker->start);
  if(worker->stop)return 0;
  if(dressingRoyals&&worker==atelierCPU+1){
   num=0;cheap=0;
   dressLayla(dressPos,dressYaw,dressFreedom,1);
   dressCount=num;
   SDL_SemPost(garments[2].finished);
   continue;
  }
  if(fittingPair){
   int lane=(int)(worker-atelierCPU),id=lane?fallen:0;
   Figure *g=figure+id;
   num=hemSamples=hemProblems=0;deepestHem=0;
   cheap=g->cheapMode;tailorPose=g->hand;
   if(id)rivalCoat(id,uniformFor(id));
   panels[lane].coat=num;
   arms(g->hand,g->neck,g->crossDir,!dressingRoyals,id,g->metal,g->gold);
   if(!id)armor(0,g->hip,g->neck,g->chestDir,g->crossDir,g->metal,g->gold,g->cloth);
   panels[lane].total=num;panels[lane].tests=hemSamples;
   panels[lane].problems=hemProblems;panels[lane].deepest=deepestHem;
   SDL_SemPost(garments[lane+1].finished);
   continue;
  }
  int n=count;
  // Dress both leads first, then divide the escorts between the lanes.
  for(int id=(int)(worker-atelierCPU);id<=n;id+=LANES){
   Figure *g=figure+id;
   Costume *job=garments+id;
   if(!g->active){job->parked=0;SDL_SemPost(job->finished);continue;}
   // Retain the already built mesh for settled escorts only. A camera
   // move, costume or floor basis change invalidates the view-dependent LOD.
   int parked=fitEscorts&&id>1&&ground[id].dead&&ground[id].time>=55&&folds[id].weight==1;
   if(parked&&job->parked&&job->total&&job->district==ch&&
     len(sub(job->anchor,g->pos))<.0001f&&len(sub(job->look,g->fw))<.0001f&&
     len(sub(job->seen,eye))<.18f){
    SDL_SemPost(job->finished);continue;
   }
   job->parked=parked;
   if(parked){job->anchor=g->pos;job->look=g->fw;job->seen=eye;job->district=ch;}
   num=hemSamples=hemProblems=0;deepestHem=0;
   cheap=g->cheapMode;tailorPose=g->hand;
   if(fitEscorts&&id>1){
    escortFace=job->face;
    enemy(id,g->hip,g->neck,g->chestDir,g->crossDir,g->metal,g->gold,g->cloth);
    escortFace=NULL;
   }else if(id)rivalCoat(id,uniformFor(id));
   job->coat=num;
   arms(g->hand,g->neck,g->crossDir,0,id,g->metal,g->gold);
   if(!id)armor(0,g->hip,g->neck,g->chestDir,g->crossDir,g->metal,g->gold,g->cloth);
   job->tests=hemSamples;job->problems=hemProblems;job->deepest=deepestHem;
   job->total=num<=COSTUME_VERTS?num:0;
   if(job->total)memcpy(job->mesh,data,num*sizeof(Vertex));
   SDL_SemPost(job->finished);
  }
 }
}
static void closeAtelier(void){
 stopBoots();
 loop(i,LANES){
  Tailor *w=atelierCPU+i;
  if(w->thread){w->stop=1;SDL_SemPost(w->start);SDL_WaitThread(w->thread,NULL);w->thread=NULL;}
  if(w->start){SDL_DestroySemaphore(w->start);w->start=NULL;}
 }
 for(int i=0;i<=COSTUMES;i++)if(garments[i].finished){
  SDL_DestroySemaphore(garments[i].finished);garments[i].finished=NULL;
 }
 opened=0;
}
static int openAtelier(void){
 for(int i=0;i<=COSTUMES;i++)if(!(garments[i].finished=SDL_CreateSemaphore(0)))goto failed;
 loop(i,LANES){
  Tailor *w=atelierCPU+i;
  w->start=SDL_CreateSemaphore(0);
  if(!w->start||!(w->thread=SDL_CreateThread(stitch,"costume",w)))goto failed;
 }
 return opened=1;
failed:
 unavailable=1;closeAtelier();return 0;
}
static void fitCrowd(void){
 sewing=fittingPair=0;
 if(state==FINALE&&!unavailable&&fallen>0&&fallen<=count&&figure[0].active&&figure[fallen].active){
  if(!opened&&!openAtelier())return;
  finishHand(0);finishHand(1);fittingPair=1;
  loop(i,LANES)SDL_SemPost(atelierCPU[i].start);
  return;
 }
 if(state!=PLAY||count<1||count>COSTUMES||unavailable)return;
 if(!opened&&!openAtelier())return;
 // Prewarm the read-only hand relief tables before the workers run.
 finishHand(0);finishHand(1);
 // Resolve lazily built data on the GL thread before waking workers.
 fitEscorts=count>1&&!cutting&&!recording&&prepareHeadElements();
 if(fitEscorts){headRelief(0);headRelief(ch==2?4:2);}
 sewing=1;
 loop(i,LANES)SDL_SemPost(atelierCPU[i].start);
}
static void finishCrowd(void){
 fittingPair=0;
 if(sewing)for(int id=0;id<=count;id++)
  if(!figure[id].active)SDL_SemWait(garments[id].finished);
 sewing=0;
}
static int receiveFace(int id){
 if(!sewing||!fitEscorts||id<2)return 0;
 Costume *job=garments+id;
 SDL_SemWait(job->finished);
 memcpy(data,job->face,sizeof job->face);num=HEAD_PACKED;
 return 1;
}
static int receiveCostume(int id,int sleeves){
 if(fittingPair){
  int lane=!!id;
  // Zayd submits arms and coat together. The enemy submits the coat
  // before the headgear and keeps both arms for the second pass.
  if(!id||!sleeves){
   SDL_SemWait(garments[lane+1].finished);
   hemSamples+=panels[lane].tests;hemProblems+=panels[lane].problems;
   deepestHem=max(deepestHem,panels[lane].deepest);
  }
  int first=sleeves?panels[lane].coat:0;
  int n=(sleeves?panels[lane].total:panels[lane].coat)-first;
  if(num+n>400000){puts("vertex overflow");exit(7);}
  memcpy(data+num,atelierCPU[lane].scratch+first,n*sizeof(Vertex));num+=n;
  return 1;
 }
 if(!sewing)return 0;
 Costume *job=garments+id;
 int complete=fitEscorts&&id>1;
 if(!id||(!sleeves&&!complete))SDL_SemWait(job->finished);
 if(!job->total)return 0;
 if(!id||!sleeves){
  hemSamples+=job->tests;hemProblems+=job->problems;
  deepestHem=max(deepestHem,job->deepest);
 }
 int first=sleeves?job->coat:0, end=sleeves?job->total:job->coat;
 if(num+end-first>400000){puts("vertex overflow");exit(7);}
 memcpy(data+num,job->mesh+first,(end-first)*sizeof(Vertex));num+=end-first;
 return complete?2:1;
}
