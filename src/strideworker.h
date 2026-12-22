// Only the GL thread owns buffers on the GPU. The worker consumes an
// immutable batch between arrange and finishCrowd, including the fold axes.
static struct{
 SDL_Thread* thread;
 SDL_sem *start,*done;
 int stopping,queued,disabled,vertices;
 Vertex *scratch;
} strideWorker;
static int makeBoots(void *unused){
 data=strideWorker.scratch;
 for(;;){
  SDL_SemWait(strideWorker.start);
  if(strideWorker.stopping)return 0;
  num=0;
  finishLegs();
  strideWorker.vertices=num;
  SDL_SemPost(strideWorker.done);
 }
}
static void stopBoots(void){
 if(strideWorker.thread){
  strideWorker.stopping=1;SDL_SemPost(strideWorker.start);
  SDL_WaitThread(strideWorker.thread,NULL);
 }
 if(strideWorker.start)SDL_DestroySemaphore(strideWorker.start);
 if(strideWorker.done)SDL_DestroySemaphore(strideWorker.done);
 SDL_free(strideWorker.scratch);
 memset(&strideWorker,0,sizeof strideWorker);
}
static void startBoots(void){
 if(!deferLegs)return;
 if(state!=FINALE){finishLegs();return;}
 if(!strideWorker.thread&&!strideWorker.disabled){
  strideWorker.start=SDL_CreateSemaphore(0);strideWorker.done=SDL_CreateSemaphore(0);
  strideWorker.scratch=SDL_malloc(sizeof primary);
  if(strideWorker.start&&strideWorker.done&&strideWorker.scratch)
   strideWorker.thread=SDL_CreateThread(makeBoots,"boots",NULL);
  if(!strideWorker.thread){stopBoots();strideWorker.disabled=1;}
 }
 if(!strideWorker.thread){finishLegs();return;}
 strideWorker.queued=1;
 SDL_SemPost(strideWorker.start);
}
static void submitBoots(void){
 if(!strideWorker.queued)return;
 SDL_SemWait(strideWorker.done);
 strideWorker.queued=0;
 // Leg coordinates already include any rotation onto the court floor.
 if(num+strideWorker.vertices>400000)flush(0,brocade);
 memcpy(data+num,strideWorker.scratch,strideWorker.vertices*sizeof *data);
 num+=strideWorker.vertices;
}
