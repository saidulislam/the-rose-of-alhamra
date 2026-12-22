from statistics import median,quantiles
from pathlib import Path
for version in ('base','second'):
 for k in (5,6,7,0):
  values=[]
  for r in ('1','2'):
   p=Path('qa/1.0/pace-'+version+r+'.txt')
   if p.exists():
    values.extend(float(cols[3]) for row in p.read_text().splitlines() if (cols:=row.split()) and cols[0]=='PACE' and (not k or int(cols[1])==k) and int(cols[2])>=8)
  if values:print(version,k,len(values),round(median(values),2),round(quantiles(values,n=100,method="inclusive")[94],2),sum(t>1000/30 for t in values))
