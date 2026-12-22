set -euo pipefail
d=$PWD
cd ../work/rosefinal
dest=proofs/premiere
python3 stage.py premiere .
python3 - "$dest" "$d" <<'PY'
import sys,pathlib
d=pathlib.Path(sys.argv[1])
p=d/'inspect.c'
s=p.read_text().replace('if(state==TRUCE||(state==PLAY&&accordWait))uiSignal();else if(!roseHud())hud();','').replace('hud();titleNotice();return;', 'return;')
p.write_text(s)
p=d/'base.h';p.write_text(p.read_text().replace('musicSum*duck/1024*4+v*5','v*5').replace('val=lineMix(val);','lineMix(val);'))
p=d/'recital.h'
s=pathlib.Path('proofs/pairs/grounddemo.h').read_text().replace('static int demo()', 'static int binds()').replace('getenv("FILM")&&!(j%2)','1').replace('getenv("FILM")?getenv("FILM"):"/dev/null"','"/dev/fd/3"').replace(' loop(n,7){',' FILE *out=fopen("binds.pcm","wb");short pcm[400];\n loop(n,7){').replace('   render();','   render();mix(NULL,(Uint8*)pcm,800);fwrite(pcm,1,800,out);').replace(' fclose(f);',' fclose(out);fclose(f);')
p.write_text(s+pathlib.Path(sys.argv[2]+'/shoot.h').read_text())
PY
sed 's@movie/ground.c@proofs/premiere/inspect.c@g;s@-o movie/ground@-o proofs/premiere/test@' ../rosethuraya/proofs/compile.sh|sh
for f in Apps/Nara/*.bmp Apps/Nara/*.pcm Apps/Nara/*.raw;do test -L "$d/${f##*/}" || ln -s "$PWD/$f" "$d/";done
cd "$d"
for k in "$@";do
SHOT=$k SDL_AUDIODRIVER=dummy ../work/rosefinal/proofs/premiere/test preview 3>&1 >"$k.log" | ffmpeg -v error -nostdin -y -f rawvideo -pixel_format rgba -video_size 1280x720 -framerate 60 -i - -vf vflip -pix_fmt yuv420p -c:v libx264 -preset veryfast -threads 6 -g 48 -crf 13 "$k.mp4"
done
