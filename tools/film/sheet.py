import cv2 as c,numpy as np,sys
src,step,nc,w=sys.argv[1:];w=int(w);nc=int(nc);step=int(step);h=round(w*9/16)
cap=c.VideoCapture(src+'.mp4');out=[]
for i in range(int(cap.get(7))):
 if not cap.grab():break
 if i%step==step//2:
  img=c.resize(cap.retrieve()[1],(w,h),interpolation=c.INTER_AREA)
  c.putText(img,str(i),(4,15),0,.45,(255,255,255),1,c.LINE_AA);out.append(img)
out+= [out[0]*0]*(-len(out)%nc)
c.imwrite(src+'.jpg',np.vstack([np.hstack(out[k:k+nc]) for k in range(0,len(out),nc)]))
