import numpy as np
from pathlib import Path
p=Path(__file__).resolve().parents[1]/"build"/"steel"
p.mkdir(parents=True,exist_ok=True)
rng=np.random.default_rng(91)
r=24000
t=np.arange(r)/r
def noise(n):
 return np.convolve(rng.normal(0,1,r),np.ones(n)/np.sqrt(n),'same')
def ring(hz,fall):
 return sum((np.sin(2*np.pi*t*f*hz)*np.exp(-t*fall*(1+.15*j)))/(1+j*.45) for j,f in enumerate([1,1.54,2.42,3.08,4.21,5.12]))
def save(n,a):
 for d,g in [(.038,.21),(.091,.15),(.15,.11)]:
  k=int(r*d);a[k:]+=g*a[:-k]
 (np.tanh(a)*24100).astype('<i2').tofile(p/f'fx{n}.pcm')
for j,n in enumerate([0,8,9]):
 dt=t-[.119,.104,.173][j]
 wind=np.exp(-(dt/(.042+j*.009))**2)
 sig=(noise(25)*.3+noise(5)*.12+noise(75)*.18)*wind
 sig+=.09*wind*np.sin(6.283*(570*dt-1100*dt**2))
 sig+=noise(3)*.08*np.exp(-((dt+.073)/.023)**2)
 save(n,sig)
for n,hz,level,fall in [(1,1190,.24,14),(2,1780,.5,4.7),(7,745,.12,23),(10,932,.36,11)]:
 clang=ring(hz,fall)*level
 strike=(noise(2)*.83+noise(26)*.56)*np.exp(-85*t)
 thump=np.sin(6.283*(t*(76 if n==10 else 103)-1.3*np.exp(-60*t)))*np.exp(-20*t)
 save(n,clang+strike+thump*(.35 if n==2 else .89)+.17*noise(8)*np.exp(-((t-.039)/.023)**2))
save(11,.34*noise(36)*np.exp(-34*t)+.16*noise(4)*np.exp(-55*t))
