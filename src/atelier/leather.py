"""Bake the seams, finger contact shadows and edge wear in posed space."""
import bpy
from mathutils import Vector
from mathutils.bvhtree import BVHTree
import numpy as np
from scipy.spatial import cKDTree
src=np.load('posed.npz')
def bake(f,tag,name):
 data=np.load(name+'.npz');p=data['v'];t=data['t']
 n=np.zeros_like(p);a,b,c=p[t.T]
 for i in t.T:np.add.at(n,i,np.cross(b-a,c-a))
 n/=np.maximum(1.e-6,np.linalg.norm(n,axis=1,keepdims=True))
 tree=BVHTree.FromPolygons(p.tolist(),t.tolist(),all_triangles=True)
 # Hilt and nearest leather occluders. Coherent directions for smooth gradients.
 k=np.arange(112);z=2*(k+.5)/len(k)-1.;theta=k*2.399963
 sphere=np.c_[np.cos(theta)*np.sqrt(1-z*z),np.sin(theta)*np.sqrt(1-z*z),z]
 darkness=[]
 for v,normal in zip(p,n):
  o=v+normal*.23
  rays=sphere[(sphere@normal)>.012]
  weights=rays@normal
  dst=[tree.ray_cast(Vector(o),Vector(r),24)[3] for r in rays]
  xy=rays[:,1:];m=xy@o[1:];q=np.sum(xy*xy,1)
  disc=m*m-q*(o[1:]@o[1:]-16.32**2)
  length=np.where((disc>0)&(m<0),(-m-np.sqrt(np.maximum(0.,disc)))/q,24.)
  length=np.minimum(length,[d if d is not None else 24. for d in dst])
  darkness.append(np.average(np.maximum(0,1-length/24)**1.4,weights=weights))
 ring=np.vstack([t[:,[i,i-1]] for i in range(3)])
 edges=np.unique(np.vstack([ring,ring[:,::-1]]),axis=0)
 u,v=edges.T
 bend=((p[u]-p[v])*n[u]).sum(1)/np.maximum(.01,np.linalg.norm(p[v]-p[u],axis=1))
 arc=np.bincount(u,bend)/np.bincount(u)
 light=np.clip(1.005-.56*np.array(darkness)+.32*np.clip(arc,-.38,.38),.52,1.15)
 print(tag,len(p),light.min(),light.mean(),light.max())
 f.write('static const unsigned char '+tag+'[]={'+','.join(map(str,np.rint(light*200).astype(int)))+'};\n')
with open('../palmLight.h','w') as f:
 for tag,name in [('palmClose','posed'),('palmMid','midHand'),('palmFar','farHand')]:bake(f,tag,name)
