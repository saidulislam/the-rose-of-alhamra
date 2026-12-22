set -eu
python mix.py >mixlog
ffmpeg -nostdin -hide_banner -i score.wav -af loudnorm=I=-15:TP=-1.8:LRA=11:print_format=json -f null - >loud 2>&1
filter=$(python - <<'PY'
import json
s=open('loud').read();d=json.loads(s[s.rindex('{'):s.rindex('}')+1])
print('loudnorm=I=-15:TP=-1.8:LRA=11:measured_I={input_i}:measured_TP={input_tp}:measured_LRA={input_lra}:measured_thresh={input_thresh}:offset={target_offset}:linear=true:print_format=summary'.format(**d))
PY
)
ffmpeg -y -nostdin -hide_banner -i score.wav -af "$filter" -ar 48000 -c:a pcm_s24le master.wav >masterlog 2>&1
