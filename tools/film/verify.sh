set -eu
o=../outputs/The-Rose-of-Alhamra-1.0-Launch-Trailer
for f in "$o.mp4" "$o-Share.mp4";do
ffmpeg -hide_banner -nostdin -xerror -i "$f" -map 0:v:0 -map 0:a:0 -vf 'blackdetect=d=0.15:pix_th=0.05,freezedetect=n=-52dB:d=0.37' -af 'ebur128=peak=true:framelog=verbose,silencedetect=n=-65dB:d=1.0' -f null - >"${f##*/}.log" 2>&1
grep -E 'black_start|freeze_start|silence_start|I:|Peak:' "${f##*/}.log" |tr '\r' '\n'|grep -v 'frame='|tail -10
ffprobe -v error -show_entries stream=codec_name,width,height,nb_frames,duration,channels,avg_frame_rate:format=size -of csv "$f"
python - "$f" <<'PY'
import sys,subprocess as sp,json
from pathlib import Path
f=sys.argv[1];x=Path(f).read_bytes()
assert 0<x.index(b'moov')<x.index(b'mdat')
v=json.loads(sp.check_output(['ffprobe','-v','error','-of','json','-show_streams',f]))['streams']
assert abs(float(v[0]['duration'])-96)<.01 and int(v[0]['nb_frames'])==2880
assert abs(float(v[1]['duration'])-96)<.05 and v[1]['channels']==2
if 'Share' in f:assert len(x)<25000000
PY
done
ffmpeg -y -v error -i "$o-Share.mp4" -vf "select='eq(n,56)+eq(n,356)+eq(n,605)+eq(n,1274)+eq(n,2380)+eq(n,2450)+eq(n,2637)+eq(n,2770)',scale=512:288,tile=2x4" -frames:v 1 -q:v 2 phone.jpg
