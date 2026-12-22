// The river duel. Lay the new pieces directly on the two triangles of
// each cloth cell. Remove the old chest bands and shoulder yokes rather
// than laying another opaque garment over them.
static void riverBaldric(RobePoint g[][49],int n){
 // A broad oiled sling, lined with madder leather. Its load goes from
 // the scabbard side to the opposite shoulder. The two ends meet at
 // the side of the belt and disappear under the bound shoulder cap.
 const float X[]={-1,-.89f,-.79f,-.66f,0,.66f,.79f,.89f,1};
 const int col[]={0,0x301819,0xb77c42,0x4d241c,0x804029,0x743720,0x432222,0xd49853,0x371f1d};
 for(int rear=0;rear<2;rear++){
  RobePoint prev[9],line[9];
  for(int j=0;j<=22;j++){
   float t=j/22.f;
   float row=10.7f+11.7f*t;
   float x=-.191f+.351f*t+.013f*t*(1-t);
   float u=rear?.5f-x:x;
   for(int k=0;k<9;k++){
    float w=X[k];
    float edge=1.f-w*w;
    // Width in turns tapers with the increasing chest circumference.
    float q=(.037f-.010f*ease(t,.12f,.79f))*w*(rear?-1.f:1.f);
    float y=row-.70f*w;
    float crown=.009f+.008f*edge+.004f*ease(t,.1f,.46f);
    line[k]=brocadeAt(g,n,u+q,y,crown);
    line[k].u=.21f*w;line[k].vv=t*1.35f;
    if(k){
     V across=unit(sub(line[k].p,line[k-1].p));
     line[k].n=unit(along(line[k].n,across,.39f*w));
     if(j)robePatch(prev[k-1],prev[k],line[k],line[k-1],col[k],k==2||k==7?255:241);
    }
   }
   // A small champleve clasp sits between two keepers, high enough
   // to follow the chest rather than the twisting sash.
   if(!rear&&(j==12||j==17)){
    for(int k=1;k<9;k++){
     RobePoint a=prev[k-1],b=prev[k],c=line[k],d=line[k-1];
     a.p=along(between(a.p,d.p,.36f),a.n,.003f);
     b.p=along(between(b.p,c.p,.36f),b.n,.003f);
     d.p=along(d.p,d.n,.003f);c.p=along(c.p,c.n,.003f);
     robePatch(a,b,c,d,k==1||k==8?0x77462c:0xd9a361,255);
    }
   }
   if(!rear&&j==14){
    V normal=line[4].n,axis=unit(sub(line[7].p,line[1].p));
    opalSeal(along(line[4].p,normal,.006f),normal,axis,.046f,0x096f71,8);
   }
   memcpy(prev,line,sizeof line);
  }
 }
}

// Nadir wears an asymmetrical river-green quilt under a pearl-grey gorget.
// A deep point over the sword side opens into a shallow back. Ridges
// are fitted to the moving shoulders. Their shadow belongs to the fold.
static void riverGorget(RobePoint g[][49],int n){
 static const float frac[]={0,.028f,.08f,.135f,.155f,.34f,.49f,.62f,.70f,.736f,.82f,.915f,1};
 static const float bulge[]={0,.002f,.009f,.004f,.008f,.017f,.008f,.021f,.011f,.01f,.026f,.012f,0};
 static const float angle[]={-.92f,-.39f,.045f,.43f,-.19f,.13f,-.27f,.17f,.23f,-.39f,.14f,.21f,.15f};
 const int dyeKey[]={0,0xc4e2df,0x153939,0x2e8480,0x9bc6bd,0x90aea8,0xabc6ba,0xbcd2c8,0x879fa2,0x427172,0x0c4c4c,0x268882,0x17565d};
 RobePoint prev[13],line[13];
 for(int i=0;i<=n;i++){
  float u=i/(float)n,a=i==n?0:TAU*u,x=sinf(a),z=cosf(a);
  float seam=1.f-fabsf(x);
  float point=20.32f-(z>0?5.52f:3.45f)*seam-.86f*x+.68f*sinf(2*a);
  float neck=23.70f-.31f*z;
  float shift=.26f*sinf(4*a)+.17f*sinf(3*a+.58f);
  for(int j=0;j<13;j++){
   float t=frac[j],y=point+(neck-point)*t+shift*t*(1-t)*4.f;
   int k=(int)y;
   V warpNormal=unit(between(g[k][i].n,g[k+1][i].n,y-k));
   V p=between(g[k][i].p,g[k+1][i].p,y-k);
   V tangent=unit(sub(g[k+1][i].p,g[k][i].p));
   float lift=.014f+.005f*z*z+bulge[j]*(.86f+.13f*sinf(5.f*a));
   p=along(p,warpNormal,lift*(1.f-ease(t,.83f,1.f)));
   line[j]=(RobePoint){p,unit(along(warpNormal,tangent,angle[j])),3*u,t};
   if(i&&j)robePatch(prev[j-1],line[j-1],line[j],prev[j],dyeKey[j],
                      j==1||j==4?255:j==3?237:j>=10?246:242);
  }
  if(i){
   V p=along(line[0].p,line[0].n,-.028f),q=along(prev[0].p,prev[0].n,-.028f);
   plane(prev[0].p,line[0].p,p,q,unit(sub(line[0].p,line[2].p)),0x16272a,255);
  }else{
   V warpNormal=line[6].n,axis=unit(sub(g[18][1].p,g[18][n-1].p));
   opalSeal(along(line[6].p,warpNormal,.011f),warpNormal,axis,.048f,0x186b68,8);
  }
  memcpy(prev,line,sizeof line);
 }
}
