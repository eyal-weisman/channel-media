#!/usr/bin/env bash
# "What if a rogue planet passed closer than the Moon?" Short: make_rogue_short.sh <out.mp4> [seed=1]
# Animation: rogue.c (33 s, one shot, text only, no cold open). Sound: rogue_audio.py. Rendered chunks are kept in WORK (default: mktemp) and skipped if present.
set -euo pipefail
OUT=$(realpath -m "$1"); cd "$(dirname "$0")"; SEED=${2:-1}; SECS=33; TD=${WORK:-$(mktemp -d)}; mkdir -p "$TD"
gcc -O3 -march=native -ffast-math ${MOON_CFLAGS:-} rogue.c -o "$TD/rogue" -fopenmp -lm
SP=../scenes/space
raw(){ ffmpeg -loglevel error -y -i "$SP/$1" -vf "scale=$2" -f rawvideo -pix_fmt "$3" "$TD/$4"; }
raw earth_day.jpg 4096:2048 rgb24 earth_day.rgb; raw earth_night.jpg 2048:1024 rgb24 earth_night.rgb
raw earth_clouds.jpg 4096:2048 gray earth_clouds.g; raw earth_water.png 2048:1024 gray earth_spec.g; raw moon.jpg 2048:1024 rgb24 moon.rgb
python3 rogue_audio.py "$TD/a.wav" $SECS "$SEED"
# one fixed gain (keeps the dynamics: quiet approach, loud climax), then a limiter
LI=$(ffmpeg -i "$TD/a.wav" -af ebur128 -f null - 2>&1 | grep -E "^ +I:" | tail -1 | awk '{print $2}'); GAIN=$(python3 -c "print(round(-14.2-($LI),2))")
B=/usr/share/fonts/opentype/inter/Inter-ExtraBold.otf
[ -f "$B" ] || B=/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf
# caption list: start|end|line1|line2   (no ' or % or , ; ':' is escaped below)
CAPS=$(cat <<'EOF'
0.00|3.00|This planet never touches Earth|and it still destroys it
3.00|6.30|Rogue planets drift between the stars|maybe 20 times more of them than stars
6.30|9.60|This one is as heavy as Jupiter|318 times the mass of Earth
9.60|13.00|It passes closer than the Moon|and pulls the Moon away
13.00|16.70|Its tides: 400 thousand times|stronger than the tides from our Moon
16.70|20.40|The oceans surge over the land|and the crust cracks open
20.50|24.50|The flyby slings Earth past 42 km/s|too fast for the Sun to hold it
24.50|28.60|Within a year it is past Jupiter|and the oceans begin to freeze
28.60|33.00|Earth drifts into the dark forever|a rogue planet itself
EOF
)
F="[0:v]"
while IFS='|' read -r a b l1 l2; do
  e1=${l1//:/\\:}; e2=${l2//:/\\:}
  fs1=$(python3 -c "import sys;from PIL import ImageFont as F;w=F.truetype('$B',76).getlength(sys.argv[1]);print(min(76,int(76*930/w)))" "$l1")
  fs2=$(python3 -c "import sys;from PIL import ImageFont as F;w=F.truetype('$B',54).getlength(sys.argv[1]);print(min(54,int(54*930/w)))" "$l2")
  al="if(lt(t,$a+0.25)*gt($a,0.01),(t-$a)/0.25,if(gt(t,$b-0.2),($b-t)/0.2,1))"
  F+="drawtext=fontfile=$B:text='$e1':fontsize=$fs1:fontcolor=white:borderw=5:bordercolor=black@0.7:x=(w-tw)/2:y=190:alpha='$al':enable='between(t,$a,$b)',"
  F+="drawtext=fontfile=$B:text='$e2':fontsize=$fs2:fontcolor=0xFFD27A:borderw=4:bordercolor=black@0.7:x=(w-tw)/2:y=285:alpha='$al':enable='between(t,$a,$b)',"
done <<< "$CAPS"
# counter 1: hours to the closest pass and distance (approach at about 25 km/s, closest 150000 km at 13 s)
HH="24*pow(max(0\,1-t/13)\,1.6)"
F+="drawtext=fontfile=$B:text='CLOSEST PASS IN %{eif\:ceil($HH-0.01)\:d} h':fontsize=44:fontcolor=white@0.92:borderw=3:bordercolor=black@0.7:x=(w-tw)/2:y=395:enable='lt(t,13)',"
F+="drawtext=fontfile=$B:text='%{eif\:sqrt(22500000000+pow(90000*$HH\,2))\:d} km away':fontsize=32:fontcolor=white@0.75:borderw=3:bordercolor=black@0.7:x=(w-tw)/2:y=452:enable='lt(t,13)',"
# counter 2: distance after the pass
F+="drawtext=fontfile=$B:text='DISTANCE %{eif\:sqrt(22500000000+pow((t-13)*70000*(1+(t-13)*0.9)\,2))\:d} km':fontsize=44:fontcolor=white@0.92:borderw=3:bordercolor=black@0.7:x=(w-tw)/2:y=395:enable='between(t,13,20.5)',"
F+="drawtext=fontfile=$B:text='the Moon is 384400 km from Earth':fontsize=32:fontcolor=white@0.75:borderw=3:bordercolor=black@0.7:x=(w-tw)/2:y=452:enable='between(t,13,20.5)',"
# counter 3: days after the flyby and sunlight (our estimate: past Jupiter's orbit after about 192 days)
DD="730*pow(max(0\,t-20.5)/12.5\,2)"
F+="drawtext=fontfile=$B:text='DAY %{eif\:$DD\:d} AFTER THE FLYBY':fontsize=44:fontcolor=white@0.92:borderw=3:bordercolor=black@0.7:x=(w-tw)/2:y=395:enable='gte(t,20.5)',"
F+="drawtext=fontfile=$B:text='sunlight %{eif\:ceil(100/pow(1+4.2*pow($DD/192\,0.85)\,2)-0.01)\:d} percent of normal':fontsize=32:fontcolor=white@0.75:borderw=3:bordercolor=black@0.7:x=(w-tw)/2:y=452:enable='gte(t,20.5)',"
F+="drawtext=fontfile=$B:text='Not to scale - slowed down':fontsize=27:fontcolor=white@0.75:borderw=3:bordercolor=black@0.8:x=(w-tw)/2:y=505[v]"
printf '%s' "$F" > "$TD/filter.txt"
N=$((SECS*30)); C=60; ST=$(printf '%s' "${MOON_CFLAGS:-}" | sed -n 's/.*-DSTEP=\([0-9]*\).*/\1/p'); : > "$TD/list.txt"
for ((k=0;k*C<N;k++)); do echo "file 'p$k.mp4'" >> "$TD/list.txt"; [ -f "$TD/p$k.mp4" ] && continue
  (cd "$TD" && ./rogue $((k*C)) $(((k+1)*C)) | ffmpeg -loglevel error -y -f rawvideo -pix_fmt rgb24 -s 1080x1920 -r ${RATE:-30} -i - -c:v libx264 -preset ultrafast -crf 10 -pix_fmt yuv420p t.mp4 && mv t.mp4 p$k.mp4); done
ffmpeg -loglevel error -y -f concat -i "$TD/list.txt" -i "$TD/a.wav" \
  -filter_complex_script "$TD/filter.txt" -map "[v]" -map 1:a -af "volume=${GAIN}dB,aresample=176400,alimiter=limit=0.63:level=false,volume=-0.8dB" -ar 44100 -c:v libx264 -preset veryfast -crf 18 -pix_fmt yuv420p -g 60 \
  -c:a aac -b:a 160k -shortest -movflags +faststart "$OUT.tmp.mp4"
mv "$OUT.tmp.mp4" "$OUT"; [ -n "${WORK:-}" ] || rm -rf "$TD"; ls -la "$OUT"
