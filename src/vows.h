// Seven optional duels. Only a completed run may replace a personal best.
// The records have their own backup and are never read as campaign data.
typedef struct {int marks,ticks;} Laurel;
static Laurel laurels[7];
static int ledger,duel,duelTicks,startParries,startMirror,startRift,vowResult,vowBest,vowError;
static int undamaged,stormUsed,reflections,rodePull;
static int watchBook,watching,readingBook;
#include "counterplay.h"
static const char *vows[]={"Catch Harith twice with X. No Storm.",
 "Reflect Zahra's wall without healing","Jump the undertow. Never use Mirror.",
 "Reflect a wave and a crosscurrent","Use Rift and catch two blades with X",
 "Defeat Khalid in under 9 seconds","Reflect the closing ring without Storm"};
static const char *vowPath(int kind){
 static const char *files[][3]={{"roses.dat","roses.bak","roses.tmp"},{"audit.dat","audit.bak","audit.tmp"}};
 static const char *watch[][3]={{"watch.dat","watch.bak","watch.tmp"},{"checkwatch.dat","checkwatch.bak","checkwatch.tmp"}};
 static const char *reads[][3]={{"reads.dat","reads.bak","reads.tmp"},{"testreads.dat","testreads.bak","testreads.tmp"}};
 if(readingBook)return reads[!!testing][kind];
 return watchBook?watch[!!testing][kind]:files[!!testing][kind];
}
static int readVows(int kind,Laurel *rows){
 FILE*f=fopen(vowPath(kind),"r");if(!f)return 0;
 Laurel temp[7];int ok=1;char tag[9]={0},extra;
 if(fscanf(f,"%8s",tag)!=1||strcmp(tag,"PETALS1"))ok=0;
 loop(i,7)if(fscanf(f,"%d%d",&temp[i].marks,&temp[i].ticks)!=2||
  (unsigned)temp[i].marks>7||(unsigned)temp[i].ticks>8640000||
  (!!temp[i].marks!=!!temp[i].ticks)||(temp[i].marks&&!(temp[i].marks&1)))ok=0;
 if(fscanf(f," %c",&extra)==1)ok=0;fclose(f);
 if(ok)memcpy(rows,temp,sizeof temp);
 return ok;
}
static void loadVows(void){
 if(!readVows(0,laurels)&&!readVows(1,laurels))memset(laurels,0,sizeof laurels);
}
static int saveVows(void){
 FILE*f=fopen(vowPath(2),"w");if(!f)return 0;
 fprintf(f,"PETALS1\n");
 loop(i,7)fprintf(f,"%d %d\n",laurels[i].marks,laurels[i].ticks);
 Laurel test[7];
 if(fclose(f)||!readVows(2,test)||memcmp(test,laurels,sizeof test))return 0;
 if(readVows(0,test)&&rename(vowPath(0),vowPath(1)))return 0;
 return !rename(vowPath(2),vowPath(0));
}
static int clearedCrest;
static void vowReset(void){
 duelTicks=0;startParries=parries;startMirror=returned;startRift=phased;
 undamaged=1;reflections=rodePull=0;clearedCrest=stormUsed=vowResult=vowBest=vowError=0;
}
#include "watch.h"
static void vowFinish(void){
 if(watching){watchWin();return;}
 int catches=parries-startParries;
 int task=((int[]){catches>=2&&!stormUsed,potions==2&&(reflections&(1<<3)),
  clearedCrest&&rodePull&&returned==startMirror,
  (reflections&(1<<2))&&(reflections&(1<<4)),phased>startRift&&catches>=2,
  duelTicks<540,!stormUsed&&(reflections&(1<<5))})[ch];
 if(readingBook)task=rival.won;
 vowResult=1+2*task+4*undamaged;
 Laurel *row=&laurels[ch];Laurel prior=*row;
 row->marks|=vowResult;
 if(!row->ticks||duelTicks<row->ticks){row->ticks=max(1,duelTicks);vowBest=1;}
 if(memcmp(row,&prior,sizeof prior)&&!saveVows()){*row=prior;vowError=1;}
 mode(CLEAR);
}
