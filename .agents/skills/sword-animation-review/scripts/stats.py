"""Summarize per-tick changes in velocity. Include all live poses, even warps."""
import sys
for file in sys.argv[1:]:
 d=[list(map(float,x.split())) for x in open(file+'.log') if x[0].isdigit()]
 print(file,'sample count, p95 and p99 in mm/tick^2 for hilt, point, rear and lead boots')
 for c in range(10):
  q=[r for r in d if r[1]==c] if c<7 else d
  label='district '+str(c+1) if c<7 else 'all'
  if c==8:
   label='recovery'
   q=[r for r in d if 0<r[4]<(11 if r[2] else 10 if r[6]==2 else 9)]
  if c==9:
   label='hero dash'
   q=[r for r in d if r[8]>0 and r[2]==0]
  print(label,len(q),end=' ')
  for j in [12,14,20,22]:
   t=sorted(r[j] for r in q)
   print('%.1f %.1f'%(1000*t[int(.95*len(t))],1000*t[int(.99*len(t))]),end=' ')
  print()
