from pathlib import Path as P
import subprocess as sp,sys
for w in [2.65,2.48,2.33,2.2,2]:
 s=P("t10.py").read_text().replace('2.0+.65',str(w)+'+.65')
 P('pose.py').write_text(s)
 sp.check_output([sys.executable,'pose.py'])
 out=sp.check_output([sys.executable,'check.py']).decode()
 print(w,out.splitlines()[1])
 if 'overlap 0 Counter()' in out:break
