set -eu
python picture.py 0 10 >run0 2>&1 & a=$!
python picture.py 10 25 >run1 2>&1 & b=$!
python picture.py 25 41 >run2 2>&1 & c=$!
python picture.py 41 53 >run3 2>&1 & d=$!
wait $a;wait $b;wait $c;wait $d
printf "file 'part%s.mp4'\n" 0 10 25 41 >edits
ffmpeg -v error -y -nostdin -f concat -safe 0 -i edits -c copy film.mp4
