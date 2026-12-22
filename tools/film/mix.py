import numpy as np, scipy.signal as sig, scipy.io.wavfile as wav,subprocess as sp,glob
from scenes import shots
from pathlib import Path
S=48000;N=96*S
rng=np.random.default_rng(71)
def fresh():return np.zeros((N,2),np.float32)
mix=fresh();voice=fresh();effects=fresh()
def fi(t):return round(t*S)
def signal(n):return np.arange(fi(n))/S
def filt(a,f,mode='lowpass',order=2):
 return sig.sosfilt(sig.butter(order,f,mode,fs=S,output='sos'),a,axis=0).astype('f')
def put(bus,at,x,level,attack=.004,release=.02,pan=0):
 i=fi(at);x=x.copy();n=min(len(x),N-i)
 if n<=0:return
 x=x[:n];x=x[:,None] if x.ndim==1 else x
 for sec,q in ((attack,x),(release,x[::-1])):
  z=min(n,fi(sec));q[:z]*=np.sin(np.linspace(0,np.pi/2,z))[:,None]**2
 bus[i:i+n]+=x*(10**(level/20))*np.sqrt([1-pan,1+pan])
def nrm(a):return a/max(.00001,np.max(np.abs(a)))
def music(name,start,at,duration,level,fadein,fadeout):
 f=str(next(Path('music').glob('*'+name+'.wav')))
 x=np.frombuffer(sp.check_output(['ffmpeg','-v','error','-ss',str(start),'-i',f,'-t',str(duration),'-ar','48000','-ac','2','-f','f32le','-']),np.float32).reshape(-1,2)
 print(name,len(x)/S,round(20*np.log10(np.std(x)),2),np.max(abs(x)))
 put(mix,at,x,level,fadein,fadeout)
music('Humming',.04,6.8,15.5,-5,.55,2.45)
music('Sand',63.91,19.18,24.27,-4.1,2.08,.17)
music('Sea',120.72,46.04,19.56,-4.35,1.36,.22)
music('Flowers',95.05,66.05,17.63,-3.65,2.07,.2)
music('Humming',48.54,84.13,11.87,-6.3,1.82,1.62)
def pcm(p):return sig.resample_poly(np.fromfile(p,dtype='<i2')/32768.,2,1).astype('f')
for n,t in [(3,.68),(4,19.06),(0,78.65),(2,90.98)]:
 a=pcm('line%d.pcm'%n);print('voice',n,len(a)/S)
 put(voice,t,nrm(filt(a,81,'highpass')),-2.4,.004,.035)
# Extract the game's actual two-note call and answer. Give the answering strokes a distant stone reflection.
fx=pcm('story.pcm')
def tap(t,answer=False,level=-5):
 for j in range(2):
  k=(94 if answer else 27)+j*28
  a=nrm(fx[k*800:(k+24)*800]);put(effects,t+.467*j,a,level,.002,.075,.18 if answer else -.12)
  for z in range(4):put(effects,t+.467*j+.127+z*.139,filt(a,3600),level-11-z*3,.002,.1,.6*(-1)**z)
tap(8.23,False,-8);tap(11.22,True,-11);tap(17.23,False,-10);tap(89.19,True,-9)
library={'g':fx,'a':pcm('angle.pcm'),'b':pcm('binds.pcm')}
for a,b in zip(shots,shots[1:]):
 if a[1] not in library:continue
 if a[0] in (0,3.32,63.27):continue
 f=library[a[1]]
 start=round(a[0]*30)/30;end=round(b[0]*30)/30
 dur=end-start;dt=fi(dur);ofs=a[2]*800
 ids=np.arange(dt)*a[3]
 if a[0]==82.25:ids=np.interp(np.arange(dt)/S,[0,.50,.92,1.15,1.25],[0,40,54,65,72])*800
 v=np.interp(ids,np.arange(round(ids[-1])+5),f[ofs:ofs+round(ids[-1])+5])
 v=filt(v,74,'highpass')
 put(effects,start,v,-8 if start in (0,3.33) else -5.3,.026,.075)
def noise(t):return rng.standard_normal(t.shape)
def roll(at,duration,level):
 t=signal(duration)
 for j in (-1,1):
  a=filt(noise(t),[44,200],'bandpass')+.11*filt(noise(t),[210,2800],'bandpass')
  put(effects,at,nrm(a),level-6,1.45,2,j*.83)
def sweep(at,length,level,pan=1):
 t=signal(length);x=t/length
 a=filt(noise(t),[180,1350],'bandpass')+.3*filt(noise(t),[3200,7700],'bandpass')
 v=a*np.exp(-27*(x-.71)**2)+.11*np.sin(6.28*(t*62+t*x*73))*np.exp(-18*(x-.71)**2)
 put(effects,at-length*.73,nrm(v),level-1.9,.05,.19,pan*.4)
def boom(at,amp,dur=2.85):
 t=signal(dur);wave=np.exp(-2*t)*(np.sin(2*np.pi*(44*t+3.9*(1-np.exp(-20*t))))+.34*np.sin(6.28*(61*t+1.19*(1-np.exp(-29*t)))))
 body=nrm(filt(noise(t),[39,220],'bandpass'))*np.exp(-2.85*t)
 put(effects,at,nrm(.7*wave+body*1.94),amp,.009,.64)
def bell(at,f0,level,dur=6):
 t=signal(dur);a=t*0
 for ratio,w,decay in [(0.51,.45,3.3),(1,.88,2.35),(1.19,.47,1.8),(1.51,.36,1.6),(2.01,.69,1.65),(2.62,.22,.95),(3.02,.39,.98),(3.88,.19,.66),(4.13,.11,.5),(5.48,.14,.32),(7.14,.16,.21)]:
  a+=w*np.cos(2*np.pi*t*ratio*f0)*np.cos(2*np.pi*.21*ratio*t)*np.exp(-t/decay)
 a+=.15*noise(t)*np.exp(-55*t)
 put(effects,at,nrm(a),level,.004,.42)
for at,d,l in [(0,7.4,-15),(6.4,12,-24),(15.8,11,-21),(33,12,-23),(41,10,-16),(51,9,-22),(59,11,-17),(67,15,-22),(82,12,-19)]:roll(at,d,l)
for i,(at,d,l) in enumerate([(3.33,1.48,-14),(5.43,.76,-15),(6.3,.52,-14),(7.16,1.65,-23),(13.22,2.3,-17),(16.96,1.39,-16),(20.1,1.26,-22),(22.45,1,-17),(25.5,1.12,-13),(26.94,.5,-15),(29.12,.57,-16),(30.59,.64,-16),(33.5,.58,-17),(35.68,.64,-12),(37.12,.65,-16),(38.59,1,-15),(40.47,.69,-15),(42.46,.46,-16),(43.31,1.09,-12),(45.63,1.38,-14),(47.49,1.1,-13),(50.76,.7,-14),(54,.67,-15),(55.85,.75,-16),(56.56,.55,-14),(58.74,.55,-13),(60.96,.7,-15),(62,.41,-17),(63.27,.69,-14),(64.36,.54,-11),(65.5,1.1,-15),(68.4,1.2,-13),(71.27,.6,-16),(73.58,.5,-17),(75.76,.69,-12),(77.7,.64,-14),(79.9,.6,-16),(80.97,.53,-13),(82.25,.34,-14),(83.39,.48,-9),(84.27,1.0,-18),(90.46,1.7,-22)]):sweep(at,d,l,(-1)**i)
for t,l in [(0,-9),(3.35,-11),(6.24,-6),(13.23,-11),(16.98,-13),(22.45,-12),(25.49,-7),(27.68,-10),(30.59,-10),(33.5,-13),(36.4,-12),(38.13,-10),(40.46,-11),(42.46,-9),(43.31,-7),(45.64,-10),(47.5,-9),(51.58,-11),(54.88,-10),(56.56,-10),(59.83,-12),(62.87,-9),(64.48,-9),(65.49,-8),(68.4,-9),(73.2,-11),(75.77,-11),(80.98,-11),(81.67,-10),(83.46,-5),(84.32,-8)]:boom(t,l)
bell(.055,146.83,-7,5.45);bell(43.31,164.81,-5);bell(65.49,146.83,-4,5.7);bell(84.29,164.81,-10,7.6)
# Reverse the tail of steel before the last attack.
clang=fx[621*800:686*800]
put(effects,82.336,nrm(filt(clang[::-1],280,'highpass')),-14,.25,.018)
put(effects,83.43,clang,-5,.002,.2)
# Short stone chamber early reflections, then diffuse stereo late decay
# Sparse, high steel ringing out of the low end on the decisive parries.
def strike(t0,base,level,pan):
 t=signal(1.54);a=np.zeros_like(t)
 for r,w,decay in [(1,.8,6),(1.407,.32,7),(2.93,.56,3.7),(4.78,.48,8),(6.01,.24,14),(8.7,.17,18)]:
  a+=w*np.sin(2*np.pi*(base*r*t+.012*np.sin(28*t)))*np.exp(-decay*t)
 a+=1.95*filt(noise(t),[1700,10200],'bandpass')*np.exp(-95*t)
 put(effects,t0,nrm(a),level,.0011,.14,pan)
 put(effects,t0+.083,nrm(a),level-13,.007,.11,-pan)
for j,(at,b,v) in enumerate([(6.24,926,-7),(27.67,733,-11),(32.21,820,-14),(36.4,860,-11),(38.13,640,-10),(41.45,968,-14),(51.59,663,-11),(52.83,766,-12),(60.19,713,-11),(62.87,540,-11),(71.99,880,-12),(73.2,857,-10),(77.0,687,-11),(81.66,783,-8),(83.45,677,-5)]):strike(at,b,v,.25*(-1)**j)
def reverb(bus,rms,span):
 t=signal(span)
 for j in (0,1):
  impulse=filt(noise(t),4800)*np.exp(-t*5/span)*np.minimum(1,t*9)
  impulse/=np.linalg.norm(impulse)
  result=sig.oaconvolve(bus[:,j],impulse)[:N]
  bus[fi(.067):,j]+=result[:-fi(.067)]*rms
reverb(voice,.23,1.67);reverb(effects,.205,2.2)
for i,j in [(.68,3.56),(19.06,21.57),(78.58,80.59),(90.98,92.86)]:
 for bus,sub in [(mix,6.0),(effects,4.85)]:
  a=fi(i-.27);b=fi(j+.27);w=np.interp(np.arange(b-a)/S,[0,.27,j-i+.27,j-i+.54],[0,1,1,0]);bus[a:b]*=10**(-sub/20*w[:,None])
full=filt(mix+voice+effects,27,'highpass');full=np.tanh(full*1.16)*.925;full[-fi(.82):]*=np.linspace(1,0,fi(.82))[:,None]
wav.write('score.wav',S,(full*32760).astype(np.int16))
