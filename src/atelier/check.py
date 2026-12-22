import bpy
from mathutils.bvhtree import BVHTree
exec(open('pose.py').read().split("if __name__")[0])
q=np.load('posed.npz')['v']
b=BVHTree.FromPolygons(q.tolist(),t.tolist(),all_triangles=True)
x=[(i,j) for i,j in b.overlap(b) if i<j and not set(t[i])&set(t[j])]
from collections import Counter
id=np.array([0]+[a//3+1 for a in range(15)]+[0])[np.argmax(weights,axis=1)]
print('overlap',len(x),Counter(tuple(sorted([int(np.median(id[t[i]])),int(np.median(id[t[j]]))])) for i,j in x))
for i in range(1,6):
 a=q[id==i]
 print(i,a.min(0).round(),a.max(0).round(),np.min(radius(a)),[round(float(cKDTree(q[id==j]).query(a)[0].min()),2) for j in range(1,6)])
