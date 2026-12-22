import cv2 as cv,numpy as np,sys
from scenes import shots
cv.setNumThreads(2)
for s in sys.argv[1:]:
 v=cv.VideoCapture(s)
 for k in [0,5,8,9,13,22,28,47]:
  a,b=[round(i[0]*30) for i in shots[k:k+2]]
  v.set(1,a);p=None; stats=[];samp=[]
  for i in range(a,b):
   ok,x=v.read()
   if (i-a)%(int((b-a)/6))==2 and len(samp)<6:samp.append(cv.resize(x,(240,102),interpolation=cv.INTER_AREA))
   im=cv.cvtColor(cv.resize(x,(960,408),interpolation=cv.INTER_AREA),cv.COLOR_BGR2GRAY)
   if k in (5,8):im=im[90:330,390:580]
   elif k==0:im=im[212:365,385:550]
   else:im=im[50:355,230:730]
   if (k not in (0,5,8) or (i-a>=11 and b-i>={5:16,8:6,0:11}[k])) and p is not None and p.mean()>20 and im.mean()>20:
    pts=cv.goodFeaturesToTrack(p,110,.01,8)
    if pts is not None:
     nxt,st,err=cv.calcOpticalFlowPyrLK(p,im,pts,None,winSize=(19,19),maxLevel=2)
     delta=(nxt-pts)[st.astype(bool)]
     if len(delta)>6:stats.append([*np.percentile(np.linalg.norm(delta,axis=1),[50,80]),i])
   p=im
  m=np.array(stats)
  print(k,'peak med,80pct,sec',np.round(np.max(m[:,:2],0),2),round(m[m[:,0].argmax(),2]/30,2))
  cv.imwrite(('rev' if 'Rev2' in s else 'orig')+str(k)+'.jpg',np.vstack([np.hstack(samp[:3]),np.hstack(samp[3:])]))
