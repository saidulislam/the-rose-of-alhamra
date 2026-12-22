"""Build paired action curves from the 009_sword2 3D body sequence."""
import numpy as np
from pathlib import Path
root=Path(__file__).parent
p=np.load(root/'paired.npy',allow_pickle=False)
assert p.shape==(1040,2,17,4) and (p[...,3]>.5).all()
xyz=p[...,:3]
def unit(v):
 return v/np.linalg.norm(v,axis=-1,keepdims=True)
def sm(x):
 return sum(x[2+i:len(x)-2+i]*w for i,w in zip(range(-2,3),[1,4,6,4,1]))/16
def trace(at):
 # Binomial smoothing, 21 common samples, the middle is the editorial beat.
 a=sm(xyz[at-13:at+12])
 hips=a[:,:,11:13].mean(2);chest=a[:,:,5:7].mean(2)
 hand=a[:,:,9:11].mean(2)
 front=unit((hips[:,1,:2]-hips[:,0,:2]).mean(0))
 fwd=np.array([front,-front]);right=fwd[:,[1,0]]*[1,-1]
 def proj(q,d):return (q[:,:,:2]*d).sum(2)
 def dz(q):return q[:,:,2]
 def angle(q):return np.unwrap(np.arctan2(proj(q,fwd),proj(q,right)),axis=0)
 values=np.stack([proj(hips,fwd),proj(hips,right),-dz(hips),
  proj(chest-hips,fwd)/.48,angle(a[:,:,6]-a[:,:,5]),dz(hand-hips),
  proj(hand-hips,fwd),np.arctan2(proj(hand-hips,right),np.maximum(.16,proj(hand-hips,fwd))),
  proj(a[:,:,16]-a[:,:,15],fwd),proj(a[:,:,16]-a[:,:,15],right),
  dz(a[:,:,8]-chest)-dz(a[:,:,7]-chest)],-1)
 # Remove the straight drift from mark to mark. Saturate isolated
 # estimates smoothly instead of snapping a limb to a hard limit.
 u=np.linspace(0,1,21)[:,None,None]
 delta=values-(1-u)*values[:1]-u*values[-1:]
 peak=np.array([.22,.15,.12,.42,.76,.43,.28,.96,.48,.30,.52])
 scale=np.array([.106,.091,.073,.22,.365,.19,.093,.36,.089,.049,.19])
 return np.rint(10000*scale*np.tanh(delta/peak)*np.sin(np.pi*u)).astype(int)
with (root.parent/'exchange3d.h').open('w') as out:
 print('// Retimed from Harmony4D, copyright 2024 Jyun-Ting Song. See harmony/LICENSE.\n'
  'typedef struct {short forward,across,sink,lean,turn,lift,reach,sweep,stride,width,roll;} Motion3;\n'
  'static const Motion3 exchanges[7][21][2]={',file=out)
 for i,(center,swap) in enumerate([(401,1),(260,0),(540,1),(458,0),(597,1),(819,0),(76,0)]):
  track=trace(center)[:,[swap,1-swap]]
  print(i,center,abs(track).max(axis=(0,1)))
  print(' { // 009_sword2 frames %d through %d'%(center-10,center+10),file=out)
  for row in track:
   print('  {'+','.join('{'+','.join(map(str,r))+'}' for r in row)+'},',file=out)
  print(' },',file=out)
 print('};',file=out)
