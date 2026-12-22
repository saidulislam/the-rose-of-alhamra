// The campaign checkpoint and user preferences have independent lifetimes.
static int settingsError;
static const char *settingsPath(void){return testing?"trial.options":"rose.options";}
static void readSettings(void){
 assist=calm=settingsError=0;
 FILE *f=fopen(settingsPath(),"rb");
 if(!f)return;
 char bits[5];
 if(fread(bits,1,5,f)==4&&!ferror(f)&&bits[0]=='R'&&bits[1]=='1'&&
    (bits[2]=='0'||bits[2]=='1')&&(bits[3]=='0'||bits[3]=='1')){
  assist=bits[2]-'0';calm=bits[3]-'0';
 }
 fclose(f);
}
static void writeSettings(void){
 const char *path=testing?"trial.options.new":"rose.options.new";
 settingsError=1;
 FILE *f=fopen(path,"wb");if(!f)return;
 int ok=fprintf(f,"R1%d%d",!!assist,!!calm)==4;
 if(fclose(f)||!ok)return;
 if(!rename(path,settingsPath()))settingsError=0;
}
