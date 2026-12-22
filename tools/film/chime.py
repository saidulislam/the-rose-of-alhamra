from pathlib import Path
import sys
p=Path(sys.argv[1])/'east.h'
s=p.read_text()
s=s[:s.index('static V eastClapper(')]+Path(__file__).with_suffix('.h').read_text()+s[s.index('// The silent keep'):]
s=s.replace('size>.75?28:16','size>.75?84:16').replace('if(j==10&&size>.75f){','''if(j==10&&size>.75f){
     if(i%3!=1)continue;
     V left=add(mul(side,sinf((i-1)*TAU/steps)),mul(eastZ,cosf((i-1)*TAU/steps)));
     V right=add(mul(side,sinf((i+2)*TAU/steps)),mul(eastZ,cosf((i+2)*TAU/steps)));
     V x=along(o,left,.704f*size),y=along(o,right,.704f*size);
     V p=along(along(origin,axis,.681f*size),left,.726f*size),q=along(along(origin,axis,.681f*size),right,.726f*size);''')
# Render the original decorative panels atop a round body.
s=s.replace('if(i%3!=1)continue;', 'plane(x,y,q,p,beam,c,255); if(i%3!=1){x=p;y=q;continue;}').replace('     plane(x,y,q,p,beam,c,255);\n     plane(along','     plane(along')
p.write_text(s)
