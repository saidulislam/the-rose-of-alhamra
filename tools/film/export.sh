set -eu
o=../outputs/The-Rose-of-Alhamra-1.0-Launch-Trailer
python captions.py
name='The Rose of Alhamra | Two Turns of Blue Silk'
note='Gameplay trailer for The Rose of Alhamra on TrimUI Smart Pro S. Desktop capture from 1.0 with cinematic camera passes and a new mix of the four original tracks.'
ffmpeg -nostdin -v error -y -i film.mp4 -i master.wav -i film.en.srt -map 0:v:0 -map 1:a:0 -map 2:s -c:v copy -c:a aac -b:a 320k -c:s mov_text -metadata:s:s:0 language=eng -metadata:s:s:0 title='English CC' -disposition:s:0 0 -metadata title="$name" -metadata description="$note" -movflags +faststart "$o.mp4"
cp film.en.srt "$o.en.srt"
share(){
 ffmpeg -nostdin -v error -y -i film.mp4 -i sub0.png -i sub1.png -i sub2.png -i sub3.png -i master.wav -filter_complex "$(cat filter)" -map '[t4]' -map 5:a:0 -c:v libx264 -b:v 1770k -maxrate 4800k -bufsize 8200k -preset slow -threads 7 -g 60 -pix_fmt yuv420p -profile:v high -level:v 3.1 -pass "$1" -passlogfile compact -c:a aac -b:a 160k -movflags +faststart -metadata title="$name" -metadata description="$note" "${@:2}"
}
share 1 -an -f null /dev/null
share 2 "$o-Share.mp4"
