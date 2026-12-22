import bpy
import numpy as np
from mathutils.bvhtree import BVHTree
from mathutils import Vector
f=np.load('posed.npz')
v,t=f['v'],f['t']
b=BVHTree.FromPolygons(v.tolist(),t.tolist(),all_triangles=True)
def hit(u,h):
 pt,n,face,d=b.ray_cast(Vector((u,145,h)),Vector((0,-1,0)),160)
 if pt is None: return
 x,y,z=v[t[face]];a,c=np.linalg.lstsq(np.array([y-x,z-x]).T,np.array(pt)-x,rcond=None)[0]
 return [face,a,c],np.array(pt)
for y in range(24,-40,-8):
 print(y,[int(h[1][1]) if (h:=hit(x,y)) else -1 for x in range(-40,45,5)])
# Surface coordinates for a low-profile, stitched leather saddle with gold piping.
with open('../saddle.h','w') as out:
 print('static const struct {unsigned short face; float u,v;} saddle[][32]={',file=out)
 for radius in [0,.20,.34,.56,.67,.73,.83,.88,.92,1.]:
  print('{',file=out)
  for i in range(32):
   a=i*2*np.pi/32
   r=radius*(1+.14*np.cos(4*a))
   x=-6+21*r*np.cos(a)-6*r*np.sin(a);z=-4-17*r*np.sin(a)
   (j,u,w),_=hit(x,z)
   print('{%d,%.7ff,%.7ff},'%(j,u,w),file=out)
  print('},',file=out)
 print('};',file=out)
