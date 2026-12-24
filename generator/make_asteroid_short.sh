#!/usr/bin/env bash
# Asteroid Short: VOICE=<folder with as0..7.wav> make_asteroid_short.sh <out.mp4>
# One continuous shot: asteroid.c (code) + Google Flow clips made by Eyal, joined in asteroid_comp.py. Sound: asteroid_audio.py.
# About 14 min. KEEP=story.mp4 saves the picture without captions; STORY=story.mp4 reuses it.
set -euo pipefail
cd "$(dirname "$0")"; OUT=$1; TD=$(mktemp -d); SP=../scenes/space; FL=$(cd ../scenes/asteroid_flow && pwd)
gcc -O3 -march=native -ffast-math asteroid.c -o "$TD/ast" -fopenmp -lm
raw(){ ffmpeg -loglevel error -y -i "$SP/$1" -vf "scale=$2" -f rawvideo -pix_fmt "$3" "$TD/$4"; }
raw earth_day.jpg 4096:2048 rgb24 earth_day.rgb; raw earth_night.jpg 2048:1024 rgb24 earth_night.rgb
raw earth_clouds.jpg 4096:2048 gray earth_clouds.g; raw earth_water.png 2048:1024 gray earth_spec.g; raw moon.jpg 4096:2048 rgb24 moon.rgb
python3 asteroid_audio.py "$TD/a.wav" "${VOICE:?}"
HERE=$PWD; cd "$TD"; X="-r 30 -c:v libx264 -preset ultrafast -crf 10 -pix_fmt yuv420p"
sc(){ ./ast "$1" "$2" | ffmpeg -loglevel error -y -f rawvideo -pix_fmt rgb24 -s 1080x1920 -r 30 -i - $X "$1.mp4"; }
if [ -n "${STORY:-}" ]; then cp "$STORY" story.mp4; else sc a 9.4; sc g 18.3; python3 "$HERE/asteroid_comp.py" a.mp4 g.mp4 track.txt "$FL" story.mp4; [ -z "${KEEP:-}" ] || cp story.mp4 "$KEEP"; fi
# cold open = the climax of the same shot; rewind = the same shot backwards
ffmpeg -loglevel error -y -i story.mp4 -vf "trim=12.434:15.7,setpts=PTS-STARTPTS" -frames:v 96 $X c.mp4
ffmpeg -loglevel error -y -i story.mp4 -vf "trim=0.5:12.2,setpts=(PTS-STARTPTS)/23.4,fps=30,reverse" -frames:v 15 $X r.mp4
printf "file 'c.mp4'\nfile 'r.mp4'\nfile 'story.mp4'\n" > l.txt
B=/usr/share/fonts/opentype/inter/Inter-ExtraBold.otf; [ -f "$B" ] || B=/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf
CAPS='0.00|3.20|A rock this size|ended the dinosaurs
3.75|11.40|5 hours earlier|20 km every second
11.70|15.95|Through the atmosphere|in about 5 seconds
16.90|21.00|A crater|over 150 km wide
21.30|26.20|Molten rock|falls back worldwide
26.60|31.70|Dust blocks the Sun|for plants, almost 2 years of dark
31.90|35.10|3 of 4 species|gone
35.60|42.50|Relax - 95% of big ones are found|None expected for 1,000 years'
F="[0:v]"
while IFS='|' read -r a b l1 l2; do
  fs1=$(python3 -c "import sys;from PIL import ImageFont as F;w=F.truetype('$B',76).getlength(sys.argv[1]);print(min(76,int(76*930/w)))" "$l1"); fs2=$(python3 -c "import sys;from PIL import ImageFont as F;w=F.truetype('$B',54).getlength(sys.argv[1]);print(min(54,int(54*930/w)))" "$l2")
  l1=${l1//%/\\\\%}; al="if(lt(t,$a+0.25)*gt($a,0.01),(t-$a)/0.25,if(gt(t,$b-0.2),($b-t)/0.2,1))"
  F+="drawtext=fontfile=$B:text='$l1':fontsize=$fs1:fontcolor=white:borderw=5:bordercolor=black@0.75:x=(w-tw)/2:y=190:alpha='$al':enable='between(t,$a,$b)',drawtext=fontfile=$B:text='$l2':fontsize=$fs2:fontcolor=0xFFD27A:borderw=4:bordercolor=black@0.75:x=(w-tw)/2:y=285:alpha='$al':enable='between(t,$a,$b)',"
done <<< "$CAPS"
K="(384400-384100*(t-3.7)/9.2)"; C="fontfile=$B:borderw=3:bordercolor=black@0.75:x=(w-tw)/2"
F+="drawtext=$C:text='%{eif\:trunc($K/1000)\:d},%{eif\:mod(trunc($K)\,1000)\:d\:3} km away':fontsize=44:fontcolor=white@0.92:y=395:enable='between(t,3.72,12.62)',"
F+="drawtext=$C:text='%{eif\:max(0\,300*(16.05-t)/3.42)\:d} km away':fontsize=44:fontcolor=white@0.92:y=395:enable='between(t,12.63,16.03)',"
F+="drawtext=$C:text='%{eif\:ceil($K/1200)\:d} min left':fontsize=32:fontcolor=white@0.75:y=452:enable='between(t,3.72,12.62)',"
F+="drawtext=$C:text='%{eif\:max(0\,15*(16.05-t)/3.42)\:d} sec left':fontsize=32:fontcolor=white@0.75:y=452:enable='between(t,12.63,16.03)',"
F+="drawtext=$C:text='Not to scale':fontsize=24:fontcolor=white@0.6:y=505[v]"
printf '%s' "$F" > f.txt
ffmpeg -loglevel error -y -f concat -i l.txt -i a.wav -filter_complex_script f.txt -map "[v]" -map 1:a -af "loudnorm=I=-15:TP=-1.5" -ar 44100 -c:v libx264 -preset veryfast -crf 20 -pix_fmt yuv420p -g 60 -c:a aac -b:a 160k -t 42.6 -movflags +faststart o.mp4
cd - >/dev/null; mv "$TD/o.mp4" "$OUT"; rm -rf "$TD"; ls -la "$OUT"
