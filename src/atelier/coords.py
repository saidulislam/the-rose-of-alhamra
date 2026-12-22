from read import *
wrist=pos('wrist.L')[0]
def norm(x):return x/np.linalg.norm(x)
def sp(a,b=1):return pos('finger%d-%d.L'%(a,b))
def first(a):return sp(a)[0]
A=norm(first(3)-wrist)
D=norm(np.cross(A,first(2)-first(5)))
if D@(first(1)-wrist)>0:D=-D
R=norm(first(2)-first(5)-(first(2)-first(5))@A*A)
M=np.stack([A,R,D]).T
def uv(x):return (x-wrist)@M
if __name__=='__main__':
 print(M,np.linalg.det(M))
 for i in range(1,6):print(i,np.round(uv(np.vstack([sp(i,j)[0] for j in range(1,4)]+[sp(i,3)[1]]))))
 local=uv(v[f])
 idx=set(f[(local[:,:,0].min(axis=1)>-30)&(np.max(np.linalg.norm(local,axis=2),axis=1)<230)].flatten())
 print(len(idx))
 for k,ww in w.items():
  h=set(x[0] for x in ww)&idx
  if h:print(k,len(h))
