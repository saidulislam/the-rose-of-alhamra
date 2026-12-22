set -euo pipefail
d=$PWD
cd ../work/rosefinal
cp -cR proofs/premiere proofs/royals
cp "$d/faces.h" proofs/royals/recital.h
sed -i '' 's/elevation=wide==1?.096f:wide==2?.048f:.014f;/elevation=wide==1?.096f:wide==2?.048f:.014f;if(!wide){rad*=.95f+.19f*fabsf(studyAngle);look.y+=.023f;elevation=-.077f;look=along(look,dir(az+PI\/2),studyAngle*.058f);}/' proofs/royals/inspect.c
sed 's@movie/ground.c@proofs/royals/inspect.c@g;s@-o movie/ground@-o proofs/royals/test@' ../rosethuraya/proofs/compile.sh|sh
cd "$d"
SDL_AUDIODRIVER=dummy ../work/rosefinal/proofs/royals/test preview 3>&1 >faces.log | ffmpeg -v error -nostdin -y -f rawvideo -pixel_format rgba -video_size 2560x1440 -framerate 60 -i - -vf vflip,scale=1920:1080:flags=lanczos -pix_fmt yuv420p -c:v libx264 -preset veryfast -threads 6 -g 48 -crf 13 faces.mp4
python sheet.py faces 80 6 230
