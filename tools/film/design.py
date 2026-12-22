import cv2 as cv, numpy as np, math,ctypes as ct,functools
from PIL import Image,ImageDraw,ImageFont,ImageFilter
from math import sin,cos,pi
W,H=1920,816
cv.setNumThreads(1)
def clamp(x):return min(1,max(0,x))
def ease(x):
 x=clamp(x);return x*x*(3-2*x)
def interp(a,b,t):return a+(b-a)*t
def remap(img,z,x=.5,y=.5,fx=0,fy=0):
 h,w=img.shape[:2];s=max(W/w,H/h)*z
 tx=max(W-w*s,min(0,W*.5-w*s*x+fx));ty=max(H-h*s,min(0,H*.5-h*s*y+fy))
 return cv.warpAffine(img,np.float32([[s,0,tx],[0,s,ty]]),(W,H),flags=cv.INTER_LINEAR,borderMode=cv.BORDER_REPLICATE)
def color(x):return tuple(bytes.fromhex(x)[::-1])
# A nested eight-fold rosette. Two bands weave through the outer petals.
def compass(d,xc,yc,r,pred,detail=1):
 def polar(angle,radius):return xc+r*radius*cos(angle),yc+r*radius*sin(angle)
 def line(pts,w=1,val=255):d.line(pts,fill=val,width=max(1,round(w*r/125)),joint='curve')
 def circle(rr,w,val):
  R=r*rr;d.ellipse((xc-R,yc-R,xc+R,yc+R),outline=val,width=max(1,round(w*r/125)))
 for i in range(8):
  t=pi/4*i
  for sign in [1,-1]:
   line([polar(t,.975),polar(t+sign*.164,.675),polar(t+sign*pi/8,.565),polar(t+sign*.55,.39),polar(t+sign*.55,.195),polar(t+sign*.3927,.12)],2)
   line([polar(t,.814),polar(t+sign*.19,.44),polar(t+sign*.392699,.395)],1.3,215)
   line([polar(t+sign*pi/8,.82),polar(t+sign*.326,.78),polar(t+sign*.30,.66),polar(t+sign*.135,.538),polar(t+sign*.075,.4),polar(t,.36)],1.6)
  line([polar(t+a,v) for a,v in [(0,1.102),(.034,1.02),(0,.99),(-.034,1.02),(0,1.102)]],1.5,255)
  line([polar(t+pi/8+a,v) for a,v in [(0,.242),(.16,.18),(0,.078),(-.16,.18),(0,.242)]],2)
  if pred:
   pred.polygon([polar(t+a,v) for a,v in [(0,.738),(.098,.467),(.056,.33),(0,.302),(-.056,.33),(-.098,.467)]],fill=255)
 for rad,l in [(.91,1),(.295,1.4),(.089,2)]:circle(rad,l,215)
 if detail:
  for i in range(128):
   t=2*pi*i/128
   if i%16 not in (0,1,15):line([polar(t,.954),polar(t,.953+(.05 if i%4==0 else .016))],1.1,168)
def ornament(d,y,x0,x1):
 m=(x0+x1)/2
 for sign in [-1,1]:
  def pt(n,z):return m+sign*n,y+z
  d.line([pt(29,0),pt((x1-x0)/2,0)],fill=223,width=2)
  d.line([pt(43,5),pt((x1-x0)*.37,5)],fill=113,width=2)
  for x,w,h in [(0,14,9),(21,5,3),((x1-x0)/2,9,4)]:
   d.polygon([pt(x-w,0),pt(x,-h),pt(x+w,0),pt(x,h)],fill=255)
def label(d,text,y,size,track=0,face='Baskerville',style=0,x=960):
 f=ImageFont.truetype('/System/Library/Fonts/Supplemental/'+face+'.ttc',size*2,index=style)
 width=f.getlength(text) if not track else sum(f.getlength(k) for k in text)+2*track*(len(text)-1)
 px=x*2-width/2
 if width>W*1.88:raise ValueError((text,width))
 for letter in (text if track else [text]):
  d.text((px,y*2),letter,font=f,fill=255,anchor='ls',stroke_width=0)
  px+=f.getlength(letter)+2*track
@functools.lru_cache(None)
def graphic(which):
 mask=Image.new('L',(W*2,H*2));red=mask.copy();d=ImageDraw.Draw(mask);rd=ImageDraw.Draw(red)
 if which=='title':
  compass(d,1920,318,188,rd)
  label(d,'THE ROSE',393,111,18)
  for x in [1220,2250]:
   ornament(d,913,x,x+370)
  label(d,'of',481,69,0,'Hoefler Text',2)
  label(d,'ALHAMRA',651,176,19)
  ornament(d,1420,1690,2150)
 elif which=='end':
  label(d,'THE ROSE OF ALHAMRA',607,80,10)
  ornament(d,1303,1680,2160)
  label(d,'TRIMUI  SMART  PRO  S',735,48,10,'Athelas')
 elif which=='thread':
  label(d,'Two turns of blue silk.',413,86,0,'Hoefler Text',2)
  ornament(d,930,1680,2160)
 else:
  compass(d,1920,458,113,rd)
  ornament(d,895,1650,2190)
  a,b={'safe':('Two taps on the gate meant','“Come home safe.”'),'taken':('When Zahir took Princess Layla,','she left Zayd a sign.'),'quest':('Save her before','THE NINTH BELL')}[which]
  label(d,a,393,64,0,'Hoefler Text',2)
  label(d,b,566,95,10 if which=='quest' else 2)
 def shrink(im):return np.array(im.resize((W,H),Image.Resampling.LANCZOS))
 m=shrink(mask);r=shrink(red)
 f=m.astype('f')/255
 # warm, uneven burnished metal under raking light
 y,x=np.indices((H,W),dtype=np.float32);rn=np.random.default_rng(121)
 tex=rn.normal(0,1,(H,W)).astype('f')
 rough=cv.GaussianBlur(tex,(9,9),1.45)
 s=cv.GaussianBlur(f,(7,7),1.18)
 relief=cv.Sobel(s,-1,0,1)*.103+cv.Sobel(s,-1,1,0)*.058
 v=.75+.13*np.sin(.012*x+.037*y)+.079*np.cos(.032*x-.008*y)+tex*.038+rough*.19+relief
 if which!='title':v=np.clip(v+.15,.73,1.32)
 pixels=np.clip((np.float32([153,204,246])*v[:,:,None]+np.maximum(v[:,:,None]-.81,0)*115),0,255).astype('uint8')
 pixels[r>32]=np.clip(v[r>32,None]*[47,43,230],0,255).astype('uint8')
 out=cv.merge((*cv.split(pixels),cv.max(m,r)))
 return out
def compos(bg,top,alpha=1):
 if alpha<=0:return bg
 m=top[:,:,3]
 if alpha<1:m=cv.convertScaleAbs(m,alpha=alpha)
 ma=cv.merge((m,m,m))
 return cv.add(cv.multiply(top[:,:,:3],ma,scale=1/255),cv.multiply(bg,cv.bitwise_not(ma),scale=1/255))
@functools.lru_cache(None)
def pattern():
 mask=Image.new('L',(W,H));d=ImageDraw.Draw(mask)
 for i in [0,W]:compass(d,i,H/2,483,None)
 a=np.array(mask)
 return cv.merge((a,a,a))
def texture():
 y,x=np.indices((H,W),dtype='f');x=x/W-.5;y=y/H-.5
 rng=np.random.default_rng(458)
 fog=sum(cv.resize(rng.normal(size=(3*u,7*u)).astype('f'),(W,H),interpolation=cv.INTER_CUBIC)/u**.64 for u in [1,2,4,8,16,32])
 ink=np.exp(-5*(x-.16)**2-4*(y+.20)**2)
 sky=(fog*.20+.9)[:,:,None]*ink[:,:,None]*[30,15,4]+[9,5,3]+np.exp(-14*(x+.36)**2-7*(y-.4)**2)[:,:,None]*[4,8,19]
 return np.clip(sky,1,65).astype('uint8')
ink=texture()
lib=ct.CDLL('./silk.dylib')
def band(t,size,drop,drift):
 p=np.zeros((H,W,4),np.uint8)
 lib.silk(ct.c_void_p(p.ctypes.data),W,H,*map(ct.c_float,[t,size,drop,drift]))
 return cv.GaussianBlur(p,(3,3),.56)
def card(which,t,dur):
 f=t/dur;z=1.02+.066*f
 bg=remap(ink,z,.48,.5)
 bg=cv.addWeighted(bg,1,remap(pattern(),1.06+.058*f),.041,0)
 if which=='thread':
  sh=band(t*.84+.85,1.1+.32*f,.17+.04*f,-.36+.69*f)
  bg=compos(bg,sh,.96)
  shade=np.minimum(1,(np.abs(np.arange(H)-379)/170)**1.32)
  bg=cv.multiply(bg,np.broadcast_to((.24+.76*shade[:,None,None]).astype('f'),bg.shape),dtype=cv.CV_8U)
 if which=='title':
  for k,y in enumerate([-.485,.475]):
   sh=band(t*.29+2*k,1.04,y,.1*sin(.48*t)-k*.19)
   bg=compos(bg,sh,.42)
 img=graphic(which)
 z=1.014+f*(.106 if which=='title' else .041)
 ty=remap(img,z)
 k=clamp(t/(1.05 if which=='title' else .49))
 if which in ('safe','taken','quest'):
  ty[479:,:,3]=cv.convertScaleAbs(ty[479:,:,3],alpha=ease((t-.54)/.48))
 # Narrow streak across the gold
 x=np.arange(W,dtype='f');light=np.exp(-((x-W*(1.45*f-.24))/108)**2)*.32
 ty[:,:,:3]=cv.multiply(ty[:,:,:3],np.broadcast_to(1+light[None,:,None],(H,W,3)),dtype=cv.CV_8U)
 if k<.96:ty=cv.GaussianBlur(ty,(0,0),max(.1,4*(1-k)))
 return compos(bg,ty,ease(k)*ease((dur-t)/.38))
if __name__=='__main__':
 grid=[cv.resize(card(u,2,4),(722,306),interpolation=cv.INTER_AREA) for u in ('safe','taken','thread','quest','title','end')]
 cv.imwrite('cards.jpg',np.vstack([np.hstack(grid[j:j+2]) for j in range(0,6,2)]))
