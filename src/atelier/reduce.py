"""Keep the authored vertex locations and bake lower detail for fighting."""
import bpy
from mathutils.bvhtree import BVHTree
exec(open('pose.py').read().split('if __name__')[0])
data=np.load('posed.npz')
q=data['v']
def overlap(m,r):
 b=BVHTree.FromPolygons(m.tolist(),r.tolist(),all_triangles=True)
 return len([(i,j) for i,j in b.overlap(b) if i<j and not set(r[i])&set(r[j])])
def write(f,N,tag):
 a,w0,r=simplify(q,weights,t,N)
 ixs=cKDTree(q).query(a)[1]
 # Expand any long chord that could intrude into the winding.
 I,K=np.unique(np.sort(np.vstack([r[:,[i,i-1]] for i in range(3)]),axis=1),axis=0).T
 for it in range(9):
  e=a[I,1:];d=a[K,1:]-e
  rr=np.linalg.norm(e+d*np.clip(-np.sum(e*d,axis=1)/np.maximum(1e-6,np.sum(d*d,axis=1)),0,1)[:,None],axis=1)
  delta=np.zeros(N)
  for i in [I,K]:np.maximum.at(delta,i,np.maximum(0,16.67-rr))
  a[:,1:]+=delta[:,None]*unit(a[:,1:])
 print(tag,N,len(r),min(rr),overlap(a,r))
 nr=normals(a,r)
 print('static const FormPoint '+tag+'V[]={',file=f)
 for row in np.c_[a*64,nr*126,data['follow'][ixs]*255,np.clip(data['light'][ixs]*145,1,248),p[ixs]*32]:
  print('{'+','.join(map(str,np.rint(row).astype(int)))+'},',file=f)
 print('};\nstatic const unsigned short '+tag+'Tri[][3]={',file=f)
 for row in r:print('{'+','.join(map(str,row))+'},',file=f)
 print('};',file=f)
 np.savez(tag+'.npz',t=r,v=a)
with open('../hand-lods.h','w') as f:
 write(f,510,'midHand')
 write(f,246,'farHand')
