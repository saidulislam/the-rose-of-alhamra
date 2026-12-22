import bpy
from mathutils.bvhtree import BVHTree
exec(open('pose.py').read().split("if __name__")[0])
s=np.load('posed.npz');u=s['v'];q=s['v']
for hand in ['lead','lower']:
 d=np.fromfile('../movie/'+hand+'.dat',dtype=np.float32).reshape(-1,len(q),3)[0]*1000
 b=BVHTree.FromPolygons(d.tolist(),t.tolist(),all_triangles=True)
 x=[(i,j) for i,j in b.overlap(b) if i<j and not set(t[i])&set(t[j])]
 print(hand,len(x),p[t[np.array(x)]].mean((0,2)).round(),p[np.argmin(radius(d))],u[np.argmin(radius(d))])
 print(np.c_[p,u,d][np.arange(0,len(p),3)[p[::3,0]<6]][:5].round())
