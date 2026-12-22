from PIL import Image, ImageFont, ImageDraw
from pathlib import Path
lines=[(.68,3.55,'At the ninth bell, they’ll flood the lower city.'),(6.08,7.01,'[Swords clash]'),(8.23,9.49,'[Two taps]'),(11.22,12.62,'[Two taps in answer]'),(17.23,18.55,'[Two taps]'),(19.06,21.6,'Two turns. She’s alive.'),(43.31,45.36,'[A bell tolls]'),(65.49,67.33,'[The bell sounds again]'),(78.65,80.69,'The braid! Now!'),(83.45,84.9,'[Steel rings out]'),(89.19,90.43,'[Two taps in answer]'),(90.98,92.91,'I knew you’d remember.')]
def stamp(t):
 n=round(1000*t)
 return '00:%02d:%02d,%03d'%(n//60000,n//1000%60,n%1000)
s='';j=0;f='[0:v]scale=1280:544:flags=lanczos,pad=1280:720:0:88:black[t0];'
for i,(a,b,line) in enumerate(lines):
 s+=f'{i+1}\n{stamp(a)} --> {stamp(b)}\n{line}\n\n'
 if line.startswith('['):continue
 im=Image.new('RGB',(2560,176));d=ImageDraw.Draw(im)
 font=ImageFont.truetype('/System/Library/Fonts/Supplemental/Athelas.ttc',84)
 d.text((1280,80),line,font=font,fill='#fff3dc',anchor='mm')
 im.resize((1280,88),Image.Resampling.LANCZOS).save('sub%d.png'%j)
 f+=f"[t{j}][{j+1}:v]overlay=x=0:y=632:enable='between(t,{a},{b})'[t{j+1}];"
 j+=1
Path('film.en.srt').write_text(s)
Path('filter').write_text(f[:-1])
