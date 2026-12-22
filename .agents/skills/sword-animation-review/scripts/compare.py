# Keep exact outcomes distinct from single-precision coordinate drift.
from math import dist
a,b=[open(f+'.sim').readlines() for f in ('baseline','candidate')]
assert len(a)==len(b)
ticks=poses=0
error=[0]*3
for u,v in zip(a,b):
 if u.startswith("sim edge"):
  assert u.split()[:3]==v.split()[:3]
  poses+=1
  x,y=[list(map(float.fromhex,s.split()[3:]))for s in (u,v)]
  for j in range(3):
   e=dist(x[3*j:3*j+3],y[3*j:3*j+3])
   error[j]=max(error[j],e)
 else:
  assert u==v
  ticks+=1
print('Identical tracked gameplay ticks',ticks,'attack poses',poses,'peak hilt and tip distance (m) and axis difference',*error)
assert max(error)<.00001
