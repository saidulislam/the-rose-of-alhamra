set -euo pipefail
d=$PWD
cd ../work/rosefinal
cp -cR proofs/premiere proofs/angle
cp "$d/angle.h" proofs/angle/recital.h
python3 "$d/camera.py";python3 "$d/chime.py" proofs/angle
sed 's@movie/ground.c@proofs/angle/inspect.c@g;s@-o movie/ground@-o proofs/angle/test@' ../rosethuraya/proofs/compile.sh|sh
cd "$d"
SDL_AUDIODRIVER=dummy ../work/rosefinal/proofs/angle/test preview 3>&1 >angle.log | ffmpeg -v error -nostdin -y -f rawvideo -pixel_format rgba -video_size 2560x1440 -framerate 60 -i - -vf vflip,scale=1920:1080:flags=lanczos -pix_fmt yuv420p -c:v libx264 -preset veryfast -threads 6 -g 48 -crf 13 angle.mp4
python sheet.py angle 50 6 230
