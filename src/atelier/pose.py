"""Retarget the connected CC0 HM08 mesh onto the hilt (millimetres).
Reconstruct from rotated local edges, with anchors on the posed joints."""
exec(open('bake.py').read().split('p,weights,t=simplify')[0])
from scipy import sparse
from scipy.sparse.linalg import factorized
from scipy.spatial.transform import Rotation
from scipy.spatial import cKDTree
J=np.array([uv(pos(k)) for k in bones])
def unit(x):return x/np.maximum(1e-10,np.linalg.norm(x,axis=-1,keepdims=True))
def basis(a,h):
 a=unit(a);b=unit(np.cross(h,a));return np.array([a,b,np.cross(a,b)]).T
def smooth(a,b,x):
 u=np.clip((x-a)/(b-a),0,1);return u*u*(3-2*u)
def radius(q):return np.linalg.norm(q[:,1:],axis=1)
n=normals(p,t)
# MCP, PIP, DIP and pad. Diagonal metacarpal fan and opposed thumb.
chain=np.array([
[[29,32,19],[32,6,33],[32,-16,24],[27,-25,0]],
[[7,29,24],[11,-3,33],[10,-23,17],[6,-23,-11]],
[[-14,28,21],[-10,-2,30],[-10,-22,15],[-12,-24,-9]],
[[-34,23,16],[-32,9,28],[-30,-9,24],[-29,-23,8]],
[[4,34,-21],[28,13,-23],[32,-19,-23],[25,-37,8]]],float)
W=np.array([-32,66,-45.])
def pose(p,weights,t,n,chain):
 R=np.zeros((17,3,3));T=np.zeros((17,3))
 R[0]=basis(chain[1,0]-W,[0,1,.32])
 T[0]=W
 R[16]=R[0];T[16]=T[0]
 anchors=[]
 for k,(a,b) in enumerate(J):
  i,j=divmod(k,3);u,v=chain[i,j:j+2]
  # Align dorsal direction of each phalanx with its own knuckle arc.
  rest=basis(b-a,[0,0,1] if i<4 else [0,1,.6])
  if i<4:
   target=basis(v-u,[0,*(u+v)[1:]])
  else:
   target=basis(v-u,[[.82,.1,-.7],[.9,0,-.6],[.8,-.42,-.4]][j])
  R[k+1]=target@rest.T
  T[k+1]=(u+v)*.5-R[k+1]@((a+b)*.5)
  anchors.append((a,b,u,v))
 # The palm is slightly cupped. The fingers have their own axis and bend.
 q=(p@R[0].T+W)
 q[:,0]+=(p[:,1]+6)*.04
 q[:,1]-=np.maximum(-p[:,1]-14,0)*.22
 q[:,2]+=smooth(30,96,p[:,0])*(p[:,1]*.044-6.0)
 loc=q*weights[:,0,None]
 for k in range(1,17):
  if k==16:qk=q
  else:
   a,b,u,v=anchors[k-1]
   along=(p-a)@unit(b-a)
   qk=u+(p-a)@R[k].T+np.outer(along,(v-u)/np.linalg.norm(b-a)-R[k]@unit(b-a))
  loc+=weights[:,k,None]*qk
 I,K=np.unique(np.sort(np.vstack([t[:,[i,i-1]] for i in range(3)]),axis=1),axis=0).T
 N=len(I);L=len(p)
 D=sparse.csr_matrix((np.tile([1.,-1.],N),(np.repeat(np.arange(N),2),np.c_[I,K].ravel())),shape=(N,L))
 def avgrot(m):
  u,_,vh=np.linalg.svd(m);return u@vh
 rot=avgrot((weights@R.reshape(17,9)).reshape(-1,3,3))
 wt=.17+np.max(weights[:,1:16],axis=1)*.23
 fit=factorized((D.T@D+sparse.diags(wt)).tocsc())
 for _ in range(4):
  adv=np.einsum('ijk,ik->ij',avgrot(rot[I]+rot[K]),D@p)
  q=fit(D.T@adv+wt[:,None]*loc)
  cov=(D@q)[:,:,None]*(D@p)[:,None,:]
  mat=np.zeros_like(rot);np.add.at(mat,I,cov);np.add.at(mat,K,cov)
  rot=avgrot(mat+55*rot)
 # Leather thickness, with extra padding across the dorsal knuckles.
 q+=np.einsum('ijk,ik->ij',rot,n)*(2.65+.65*smooth(0,1,n[:,2]))[:,None]
 wrist=1-smooth(3,55,p[:,0])
 q[:,0]+=wrist*.17*(p[:,1])
 q[:,1]+=wrist*.25*p[:,2]
 # Ease nail plates beneath reinforced fingertips and fold the grain
 # along the two flexion lines of the individual finger bones.
 S=sparse.csr_matrix((np.ones(2*len(I)),(np.r_[I,K],np.r_[K,I])),shape=(L,L))
 S=sparse.diags(1/S.sum(1).A.ravel())@S
 tips=weights[:,[3,6,9,12,15]].sum(1)
 for _ in range(3):q+=(S@q-q)*(.33*tips)[:,None]
 # Bring the web pad in against the narrow shaft.
 q[:,1]-=smooth(4,38,p[:,0])*(1-smooth(68,105,p[:,0]))*smooth(12,35,q[:,1])*10
 # Fit neighbouring leather faces onto shared slanting interdigital planes.
 ids=np.array([0]+[a//3+1 for a in range(15)]+[0])[np.argmax(weights,axis=1)]
 for _ in range(3):
  q+=(S@q-q)*.35
 for _ in range(5):
  slant=np.clip(q[:,2]*.10,-2,3)
  for i,(a,b) in enumerate([(18,42),(-3,17.6),(-23.5,-3.4),(-43,-23.9)],1):
   m=ids==i
   q[m,0]=np.clip(q[m,0]-slant[m],a,b)+slant[m]
  q+=(S@q-q)*.15
 # Stagger finger lengths across the knuckle fan and roll the
 # thumb pad down onto the far edge of the index. Avoid axial drift.
 q[:,0]+=np.clip((q[:,2]-17)*.145,-2.5,3.)*smooth(80,105,p[:,0])
 q[:,1:]+=unit(q[:,1:])*(np.minimum(0,q[:,0]+12)*.085*smooth(23,37,radius(q))*smooth(75,110,p[:,0]))[:,None]
 # Compress the pads to meet the wrap without narrowing the glove.
 q[:,1:]-=unit(q[:,1:])*(3.8*(1-smooth(24,44,radius(q))))[:,None]
 for iteration in range(7):
  rad=radius(q)
  q[:,1:]*=np.maximum(1,16.81/rad)[:,None]
  # A chord of the skin must clear the grip, including coarse triangles.
  a=q[I,1:];d=q[K,1:]-a
  rr=np.linalg.norm(a+d*np.clip(-np.sum(a*d,axis=1)/np.maximum(1e-6,np.sum(d*d,axis=1)),0,1)[:,None],axis=1)
  delta=np.zeros(L)
  for i in [I,K]:np.maximum.at(delta,i,np.maximum(0,16.65-rr))
  q[:,1:]+=delta[:,None]*unit(q[:,1:])
 print('extent',q.min(0),q.max(0),'clearance',rr.min()-16.32)
 return q
if __name__=='__main__':
 q=pose(p,weights,t,n,chain)
 # Weighted wrist motion falls away smoothly before the finger roots.
 follow=(1-smooth(-4,81,p[:,0]))*(1-weights[:,1:16].sum(1))
 nr=normals(q,t)
 # Baked cavity shading and fingertip wear.
 tree=cKDTree(q);oc=[]
 for i,x in enumerate(q):
  j=tree.query_ball_point(x,16)
  d=q[j]-x
  oc.append(np.clip((np.maximum(unit(d)@nr[i]-.08,0)*np.exp(-np.linalg.norm(d,axis=1)/10)).sum()*.105,0,.6))
 light=(1-np.array(oc))*(.61+.39*smooth(16,32,radius(q)))*(.84+.13*n[:,2])
 light*=1+.08*np.sin(.21*p[:,0])*smooth(87,125,p[:,0])
 # Narrow saddler's ridges follow the knuckle fan.
 u=p[:,0];v=p[:,1]
 panel=smooth(17,48,u)*(1-smooth(73,94,u))*smooth(.36,.75,n[:,2])
 light*=1-.32*panel
 for x in (-20,0,20):
  welt=np.exp(-((v-x*(.6+.004*u)+3)/4)**2)*panel
  light+=welt*.41
  q+=nr*welt[:,None]*2.1
 # Distinct burnished creases at each joint and reinforced tips.
 for k in range(12):
  if k%3==0: continue
  a=J[k][0];b=J[k][1];x=(p-a)@unit(b-a)
  band=weights[:,k:k+2].sum(1)*smooth(.07,.76,n[:,2])
  light*=1+band*(.26*np.exp(-(x/4)**2)-.23*np.exp(-((x-5)/3)**2))
 light*=1-.16*weights[:,[3,6,9,12,15]].sum(1)
 nr=normals(q,t)
 np.savez('posed.npz',v=q,t=t,n=nr,follow=follow,light=light)
 with open('../formed.h','w') as h:
  print('// Projected HM08, CC0. Axis, outward, knuckle in 1/64 mm.\nstatic const struct {short x,y,z; signed char nx,ny,nz; unsigned char w,l; short f,r,d;} formV[]={',file=h)
  for a in np.c_[q*64,nr*126,follow*255,np.clip(light*145,1,248),p*32]:print('{'+','.join(map(str,np.rint(a).astype(int)))+'},',file=h)
  print('};\nstatic const unsigned short formTri[][3]={',file=h)
  for a in t:print('{'+','.join(map(str,a))+'},',file=h)
  print('};',file=h)
