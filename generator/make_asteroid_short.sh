#!/usr/bin/env bash
# Asteroid Short: VOICE=<folder with as0..7.wav> make_asteroid_short.sh <out.mp4>
# Code-made scenes (asteroid.c) + Google Flow clips made by Eyal (scenes/asteroid_flow). Sound: asteroid_audio.py.
set -euo pipefail
cd "$(dirname "$0")"; OUT=$1; TD=$(mktemp -d); SP=../scenes/space; FL=$(cd ../scenes/asteroid_flow && pwd)
gcc -O3 -march=native -ffast-math asteroid.c -o "$TD/ast" -fopenmp -lm
raw(){ ffmpeg -loglevel error -y -i "$SP/$1" -vf "scale=$2" -f rawvideo -pix_fmt "$3" "$TD/$4"; }
raw earth_day.jpg 4096:2048 rgb24 earth_day.rgb; raw earth_night.jpg 2048:1024 rgb24 earth_night.rgb
raw earth_clouds.jpg 4096:2048 gray earth_clouds.g; raw earth_water.png 2048:1024 gray earth_spec.g; raw moon.jpg 4096:2048 rgb24 moon.rgb
python3 asteroid_audio.py "$TD/a.wav" "${VOICE:?}"
cd "$TD"; X="-r 30 -c:v libx264 -preset ultrafast -crf 10 -pix_fmt yuv420p"; U="scale=1080:1920:flags=lanczos,setsar=1"
# clip <out> <src> <from> <to> <speed> <seconds> <extra filters>
clip(){ ffmpeg -loglevel error -y -i "$FL/$2" -an -vf "trim=$3:$4,setpts=(PTS-STARTPTS)/$5,$7$U" -frames:v "$(python3 -c "print(round($6*30))")" $X "$1"; }
scene(){ ./ast "$2" "$3" | ffmpeg -loglevel error -y -f rawvideo -pix_fmt rgb24 -s 1080x1920 -r 30 -i - -vf "$4" $X "$1"; }
W="fade=t=in:st=0:d=0.22:color=white,"
clip 0.mp4 impact.mp4 0 1 0.9 0.6 "fps=30,"
clip 1.mp4 ejecta.mp4 0.5 5 1.3 2.6 "fps=30,$W"
ffmpeg -loglevel error -y -i "$FL/fall.mp4" -an -vf "trim=0.5:8,setpts=PTS-STARTPTS,reverse,setpts=PTS/15,fps=30,$U" -frames:v 15 $X 2.mp4
scene 3.mp4 a 10.5 "fade=t=in:st=0:d=0.15"
clip 4.mp4 fall.mp4 0.95 8 2.33 3.0 "fps=30,"
clip 5.mp4 impact.mp4 0 0.75 0.40 1.5 "minterpolate=fps=30:mi_mode=mci,$W"
clip 6.mp4 ejecta.mp4 0.35 8 1.0 7.6 "minterpolate=fps=30:mi_mode=blend,$W"
scene 7.mp4 b 10.4 "fade=t=in:st=0:d=0.3"
scene 8.mp4 c 8.0 "fade=t=in:st=0:d=0.5"
for i in 0 1 2 3 4 5 6 7 8; do echo "file '$i.mp4'"; done > l.txt; for i in 0 1 2 3 4 5 6 7 8; do ffprobe -v error -count_packets -show_entries stream=nb_read_packets -of csv=p=0 $i.mp4; done | tr '\n' ' '
B=/usr/share/fonts/opentype/inter/Inter-ExtraBold.otf; [ -f "$B" ] || B=/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf
CAPS='0.00|3.20|A rock this size|ended the dinosaurs
3.75|11.40|5 hours earlier|20 km every second
11.70|16.90|Through the atmosphere|in about 5 seconds
17.50|22.80|A crater|over 150 km wide
23.10|28.00|Molten rock|falls back worldwide
28.20|33.10|Dust blocks the Sun|for plants, almost 2 years of dark
33.30|36.60|3 of 4 species|gone
37.10|44.60|Relax - 95% of big ones are found|None expected for 1,000 years'
F="[0:v]"
while IFS='|' read -r a b l1 l2; do
  fs1=$(python3 -c "import sys;from PIL import ImageFont as F;w=F.truetype('$B',76).getlength(sys.argv[1]);print(min(76,int(76*930/w)))" "$l1"); fs2=$(python3 -c "import sys;from PIL import ImageFont as F;w=F.truetype('$B',54).getlength(sys.argv[1]);print(min(54,int(54*930/w)))" "$l2")
  l1=${l1//%/\\\\%}; al="if(lt(t,$a+0.25)*gt($a,0.01),(t-$a)/0.25,if(gt(t,$b-0.2),($b-t)/0.2,1))"
  F+="drawtext=fontfile=$B:text='$l1':fontsize=$fs1:fontcolor=white:borderw=5:bordercolor=black@0.75:x=(w-tw)/2:y=190:alpha='$al':enable='between(t,$a,$b)',drawtext=fontfile=$B:text='$l2':fontsize=$fs2:fontcolor=0xFFD27A:borderw=4:bordercolor=black@0.75:x=(w-tw)/2:y=285:alpha='$al':enable='between(t,$a,$b)',"
done <<< "$CAPS"
K="(384400*(1-0.965*(t-3.7)/10.5))"; C="fontfile=$B:borderw=3:bordercolor=black@0.75:x=(w-tw)/2"
F+="drawtext=$C:text='%{eif\:trunc($K/1000)\:d},%{eif\:mod(trunc($K)\,1000)\:d\:3} km away':fontsize=44:fontcolor=white@0.92:y=395:enable='between(t,3.72,14.17)',"
F+="drawtext=$C:text='%{eif\:$K/1200\:d} min left':fontsize=32:fontcolor=white@0.75:y=452:enable='between(t,3.72,14.17)',"
F+="drawtext=$C:text='%{eif\:max(0\,300*(17.2-t)/3)\:d} km away':fontsize=44:fontcolor=white@0.92:y=395:enable='between(t,14.2,17.18)',"
F+="drawtext=$C:text='%{eif\:max(0\,15*(17.2-t)/3)\:d} sec left':fontsize=32:fontcolor=white@0.75:y=452:enable='between(t,14.2,17.18)',"
F+="drawtext=$C:text='Not to scale':fontsize=24:fontcolor=white@0.6:y=505[v]"
printf '%s' "$F" > f.txt
ffmpeg -loglevel error -y -f concat -i l.txt -i a.wav -filter_complex_script f.txt -map "[v]" -map 1:a -af "loudnorm=I=-15:TP=-1.5" -ar 44100 -c:v libx264 -preset veryfast -crf 20 -pix_fmt yuv420p -g 60 -c:a aac -b:a 160k -t 44.7 -movflags +faststart o.mp4
cd - >/dev/null; mv "$TD/o.mp4" "$OUT"; rm -rf "$TD"; ls -la "$OUT"
