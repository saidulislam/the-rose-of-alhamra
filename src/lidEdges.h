// Keep the upper lash root on the deformed skin. Taper at both corners
// and flatten the strip against the eye without reversing its winding.
// Emitted after subdivision so this strip never changes the base mesh.
static V lashRoot[2][9];
static void lidEdges(Cranial q,int cell,float scale,FacePose pose){
 float width=(cell==8||cell==1||cell==3)?1.12f:.84f;
 loop(side,2){
  Vertex inner={0},outer={0};
  loop(j,9){
   const float weight[9]={.04f,.74f,1.f,.95f,.84f,.73f,.52f,.29f,.03f};
   float w=scale*width*weight[j];
   V root=along(lashRoot[side][j],q.front,.00107f);
   V lower=along(root,q.vertical,-(.24f+.63f*pose.blink)*w);
   V lip=along(along(root,q.front,(.87f-.52f*pose.blink)*w),q.vertical,(.85f-.05f*pose.blink)*w);
   lip=along(lip,q.right,w*(side?-1:1)*(.82f-.09f*j));
   Vertex a={lower,q.front,{52,30,24,72},0,0},b={lip,q.front,{77,46,40,72},0,0};
   if(j){
    data[num++]=inner;data[num++]=a;data[num++]=b;
    data[num++]=inner;data[num++]=b;data[num++]=outer;
   }
   inner=a;outer=b;
  }
 }
}
