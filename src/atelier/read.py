import json,numpy as np
d=json.load(open('skeleton.json'))
w=json.load(open('weights.json'))['weights']
v=[];f=[]
for line in open('base.obj'):
 if line.startswith('v '):v.append(list(map(float,line.split()[1:])))
 if line.startswith('g '):g=line.split()[1]
 if line.startswith('f ') and g=='body':f.append([int(x.split('/')[0])-1 for x in line.split()[1:]])
v=np.array(v)*100;f=np.array(f)
def pos(k):
 j=d['bones'][k]
 return np.array([v[d['joints'][j[t]]].mean(axis=0) for t in ('head','tail')])
if __name__=='__main__':
 print(d['license'],d['copyright'],d['weights_file'],v.shape,f.shape)
 for k in d['bones']:
  if k.endswith('.L') and ('hand' in k or 'finger' in k or 'wrist' in k or 'arm' in k):print(k,len(w[k]),pos(k).round().astype(int).ravel())
