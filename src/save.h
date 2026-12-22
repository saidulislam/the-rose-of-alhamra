// BELL3 remains read-only. Only rotate a verified primary checkpoint.
static const char*saveFile(void){return testing?"trial.sav":"rose.sav";}
static const char*priorFile(void){return testing?"trial.bak":"rose.bak";}
static int readCheckpoint(const char*path,Journey*out,int legacy){
 FILE*f=fopen(path,"r");if(!f)return 0;
 Journey j={0};char extra;
 char tag[10]={0};if(fscanf(f,"%9s",tag)!=1){fclose(f);return -1;}rewind(f);
 int latest=!legacy&&!strcmp(tag,"ROSE2");
 int dawn=!legacy&&!strcmp(tag,"ROSE3");
 int n=dawn?fscanf(f,"ROSE3 %d %d %d %d %d %d %d %d %d %d %d %d %d %c",&j.chapter,&j.silver,&j.seals,&j.blade,&j.vials,&j.knowledge,&j.mirror,&j.rift,&j.route,&j.jobs,&j.phase,&j.path,&j.lights,&extra):latest?fscanf(f,"ROSE2 %d %d %d %d %d %d %d %d %d %d %d %d %c",&j.chapter,&j.silver,&j.seals,&j.blade,&j.vials,&j.knowledge,&j.mirror,&j.rift,&j.route,&j.jobs,&j.phase,&j.path,&extra):legacy?
 fscanf(f,"BELL3 %d %d %d %d %d %d %d %d %c",&j.chapter,&j.silver,&j.seals,&j.blade,&j.vials,&j.knowledge,&j.mirror,&j.rift,&extra):
 fscanf(f,"ROSE1 %d %d %d %d %d %d %d %d %d %d %d %c",&j.chapter,&j.silver,&j.seals,&j.blade,&j.vials,&j.knowledge,&j.mirror,&j.rift,&j.route,&j.jobs,&j.phase,&extra);
 fclose(f);
 if(n!=(legacy?8:dawn?13:latest?12:11)||(unsigned)j.lights>31||(unsigned)j.chapter>8||(unsigned)j.silver>999999||(unsigned)j.seals>9999||
 (unsigned)j.blade>2||(unsigned)j.vials>5||(unsigned)j.knowledge>127||(unsigned)j.mirror>1||
 (unsigned)j.rift>1||(unsigned)j.jobs>255||(unsigned)j.route>3||(unsigned)j.phase>PASSAGE||(unsigned)j.path>2)return -1;
 if(((j.phase==LANDING||j.phase==TUTOR)&&j.chapter!=2)||
 ((j.phase==OUTLET||j.phase==STAIRS)&&j.chapter!=3)||(j.phase==KNOT&&j.chapter!=1)||
 (j.phase==PATH&&(j.chapter<4||j.chapter>6)))return -1;
 if(j.phase==PATH)j.phase=CAMPFIRE; // retired walk, resume at current chapter
 if((j.phase==PASSAGE||j.path)&&(j.chapter==0||j.chapter==2||j.chapter>6))return -1;
 *out=j;return 1;
}
void loadGame(void){
 run=fresh;recovered=0;
 int ok=readCheckpoint(saveFile(),&run,0);if(ok==1)return;
 int backup=readCheckpoint(priorFile(),&run,0);
 if(backup==1){recovered=1;return;}
 int legacy=readCheckpoint(testing?"trial.old":"nara.sav",&run,1);
 recovered=ok<0||backup<0||legacy<0?2:legacy==1?3:0;
}
void checkpoint(void){
 if(preview)return;
 const char*temp=testing?"trial.write":"rose.write";
 FILE*f=fopen(temp,"w");saveError=1;if(!f)return;
 int ok=fprintf(f,"ROSE3 %d %d %d %d %d %d %d %d %d %d %d %d %d\n",run.chapter,run.silver,run.seals,run.blade,run.vials,run.knowledge,run.mirror,run.rift,run.route,run.jobs,run.phase,run.path,run.lights)>0;
 if(fclose(f)||!ok)return;
 Journey verified;
 if(readCheckpoint(temp,&verified,0)!=1||memcmp(&verified,&run,sizeof run))return;
 if(readCheckpoint(saveFile(),&verified,0)==1&&rename(saveFile(),priorFile()))return;
 if(!rename(temp,saveFile()))saveError=recovered=0;
}
