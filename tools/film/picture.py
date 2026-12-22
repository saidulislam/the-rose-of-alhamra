from design import *
from scenes import shots
import sys,os,subprocess as sp
from pathlib import Path
FPS=30
frames=[round(item[0]*FPS) for item in shots]
ctlg={'p':'faces.mp4','g':'story.mp4','b':'binds.mp4','a':'angle.mp4'}
@functools.lru_cache(None)
def capture(key):
 return cv.VideoCapture(ctlg[key],cv.CAP_FFMPEG,[cv.CAP_PROP_N_THREADS,2])
@functools.lru_cache(None)
def photo(k):
 q={'end':'4.bmp','dawn':'0.bmp','moon':'2.bmp','storm':'3.bmp'}
 return cv.imread(q[k])
def normalize(m):
 return (np.clip(m,0,255)).astype('uint8')
def vignette():
 y,x=np.indices((H,W),dtype='f');r=((x/W-.5)*1.8)**2+((y/H-.47)*1.55)**2
 return cv.merge([normalize((1-.27*r**1.35)*255)]*3)
vign=vignette()
def dust(t,level,base):
 plate=np.zeros((H//2,W//2,3),np.uint8)
 for x,y,v,phase,d,op in stars:
  xp=int((x+v*6*t+sin(.91*t+phase)*9)%1024)-32;yp=int((y-v*13*t+sin(.73*t+phase)*4)%462)-26
  alpha=level*op*(.53+.47*sin(1.7*t+phase))
  if d<4:cv.circle(plate,(xp,yp),int(d*.53),tuple(int(c*alpha) for c in base),-1,cv.LINE_AA)
  else:cv.circle(plate,(xp,yp),int(d),tuple(int(c*alpha*.12) for c in base),-1,cv.LINE_AA)
 return cv.resize(cv.GaussianBlur(plate,(5,5),.73),(W,H))
rng=np.random.default_rng(763)
stars=[(rng.uniform(0,1024),rng.uniform(0,462),rng.uniform(.37,2.4),rng.uniform(0,6.28),rng.choice([1,2,2,2,2,2,3,4,8]),rng.uniform(.25,1)) for _ in range(170)]
def curve(r,g,b):
 return np.array([np.interp(np.arange(256),[0,31,85,158,218,255],p) for p in (b,g,r)],'uint8').T.copy().reshape((256,1,3))
warm=curve([3,24,88,176,236,255],[6,25,81,161,222,253],[11,33,87,153,208,241])
ice=curve([2,20,81,167,235,255],[7,30,91,172,230,255],[13,43,106,178,232,251])
wine=curve([5,30,97,184,247,255],[4,23,77,154,221,251],[10,30,79,148,208,242])
face=curve([4,25,87,168,226,252],[5,25,82,159,219,251],[10,35,88,154,210,248])
def read(cap,n):
 if int(cap.get(1))!=n:
  gap=n-int(cap.get(1))
  if gap>=0 and gap<10:
   for i in range(gap):cap.grab()
  else:cap.set(1,n)
 ok,img=cap.read()
 if not ok:raise ValueError(n)
 return img
def frame(k,i):
 t=i/FPS
 q=shots[k];a,key=q[:2];local=(i-frames[k])/FPS;dur=(frames[k+1]-frames[k])/FPS
 f=local/dur
 cardshot=key in ('title','taken','thread','safe','quest','end')
 if key=='black':return np.zeros((H,W,3),np.uint8)
 if cardshot:
  if key=='end':
   img=remap(photo(key),1.009+.022*f,.49,.338)
   img=cv.LUT(img,face)
   img=cv.multiply(img,np.broadcast_to(np.interp(np.arange(H),[0,200,370,540,655,816],[.91,1,.86,.21,.12,.10]).astype('f')[:,None,None],img.shape),dtype=cv.CV_8U)
   img=compos(img,graphic(key),ease(local/.84))
  elif key=='taken':
   img=remap(photo('moon'),1.01+.135*f,.46+.05*f,.47)
   img=cv.convertScaleAbs(cv.GaussianBlur(img,(0,0),3.4),alpha=.31)
   img=compos(img,remap(graphic(key),.986+.044*f),ease(local/.45))
  else:img=card(key,local,dur)
 else:
  source,spd,z0,z1,x0,y0,x1,y1=q[2:]
  tick=source+local*60*spd
  if a==82.25:
   tick=5554+np.interp(local,[0,.50,.92,1.15,1.25],[0,40,54,65,72])
  subtick=tick-int(tick)
  tick=int(tick)
  if key in ctlg:
   im=read(capture(key),tick)
   if (key=='g' and spd>=.9) or subtick>.005:
    nxt=read(capture(key),tick+1)
    w=subtick if key!='g' else .13+.62*subtick
    im=cv.addWeighted(im,1-w,nxt,w,0)
  else:im=photo(key)
  v=.66*f+.34*ease(f)
  z,x,y=[interp(a,b,v) for a,b in [(z0,z1),(x0,x1),(y0,y1)]]
  sx=sy=0
  for hit in [6.24,26.83,27.67,30.15,35.77,36.4,38.12,42.46,51.59,54.87,60.2,62.87,70.01,72.05,73.2,77,81.67,83.44]:
   if 0<=t-hit<=.29:
    u=t-hit;amount=math.exp(-12*u)
    sx+=sin(62*u)*9*amount;sy+=cos(65*u)*13*amount;z+=.024*amount
  img=remap(im,z,x,y,sx,sy)
  grade=face if key=='p' else ice if key=='moon' or 3<t<6.6 or 38.58<t<45.62 or 47.49<t<55.83 or 68.38<t<75.76 else wine if key=='storm' or 55.83<t<65.5 or t>=75.76 else warm
  img=cv.LUT(img,grade)
  if key=='storm':
   w=sum(math.exp(-max(0,t-hit)*19) for hit in (64.5,64.64,65.2) if t>hit)
   img=cv.convertScaleAbs(img,alpha=1+.17*w,beta=16*w)
  if key=='dawn':
   for j in range(9):
    u=local*.025+i*.00015
    rx=round(W*(.59+u+.023*j+.024*sin(2.1*j)));ry=round(H*(.27-.017*j-.014*local+.01*sin(j*3.71)+.022*cos(4*j)))
    l=4+(j%5);h=round(l*.55*cos(local*(5.5+.34*j)+j*8))
    cv.polylines(img,[np.int32([[rx-l,ry-h],[rx-3,ry-h//2-1],[rx,ry],[rx+3,ry-h//2-1],[rx+l,ry-h]])],False,(39,44,61),1,cv.LINE_AA)
  # Soft halation only on the hottest highlights.
 sm=cv.resize(img,(W//4,H//4),interpolation=cv.INTER_AREA)
 bloom=cv.GaussianBlur(cv.subtract(sm,(106,106,106)),(21,21),4.1)
 img=cv.addWeighted(img,1,cv.resize(bloom,(W,H)),.47 if cardshot else .34,0)
 if cardshot or key!='g' or k>=32:
  amt=1.05 if cardshot else .36 if key=='p' else .64
  img=cv.add(img,dust(t,amt,(92,182,255) if key!='moon' else (255,211,153)))
 img=cv.multiply(img,vign,scale=1/255)
 for strike in (6.24,27.66,38.12,42.46,54.88,62.87,73.21,81.67,83.43):
  if 0<=t-strike<.20:
   power=math.exp(-22*(t-strike))
   img=cv.convertScaleAbs(img,alpha=1+.17*power,beta=9*power)

 # Only fade at chapter beats. Preserve fast match cuts.
 fadeIn={0:.76,7.12:1.12,10.34:.54,13.22:.28,16.96:.28,20.1:.42,43.31:.48,45.63:.33,65.5:.14,84.27:.55,90.46:.53}.get(a,0)
 fadeOut={10.34:.59,13.22:.58,16.96:.29,20.1:.28,22.47:.15,43.31:.27,45.63:.49,47.5:.18,65.5:.1,68.39:.25,90.46:.59,96:1.12}.get(shots[k+1][0],0)
 alpha=(ease(local/fadeIn) if fadeIn else 1)*(ease((dur-local)/fadeOut) if fadeOut else 1)
 if alpha<1:img=cv.convertScaleAbs(img,alpha=alpha)
 return img
def render(lo,hi):
 cmd=['ffmpeg','-hide_banner','-loglevel','error','-y','-f','rawvideo','-pix_fmt','bgr24','-s','1920x816','-r','30','-i','-','-an','-c:v','libx264','-vf','scale=in_range=full:out_range=tv:out_color_matrix=bt709','-pix_fmt','yuv420p','-threads','3','-color_primaries','bt709','-color_trc','bt709','-colorspace','bt709','-preset','fast','-crf','14','-g','48','part%d.mp4'%lo]
 pr=sp.Popen(cmd,stdin=sp.PIPE)
 try:
  for k in range(lo,hi):
   print(k,shots[k][:2],flush=True)
   for i in range(frames[k],frames[k+1]):pr.stdin.write(frame(k,i).data)
 finally:pr.stdin.close()
 assert pr.wait()==0
if __name__=='__main__':
 if len(sys.argv)>1:render(int(sys.argv[1]),int(sys.argv[2]))
 else:
  samples=[]
  for k in range(len(shots)-1):
   s=frame(k,(frames[k]+frames[k+1])//2)
   samples.append(cv.resize(s,(270,115),interpolation=cv.INTER_AREA))
  cv.imwrite('proof.jpg',np.vstack([np.hstack(samples[k:k+5]+[np.zeros_like(s) for s in samples[:max(0,5-len(samples[k:k+5]))]]) for k in range(0,len(samples),5)]))
