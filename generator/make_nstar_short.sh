#!/usr/bin/env bash
# "What if two neutron stars collided as close as the Sun?" Short: make_nstar_short.sh <out.mp4> [seed=1]
# Animation: nstar.c (33 s, one shot, text only, no cold open). Sound: nstar_audio.py. Rendered chunks are kept in WORK (default: mktemp) and skipped if present.
set -euo pipefail
OUT=$(realpath -m "$1"); cd "$(dirname "$0")"; SEED=${2:-1}; SECS=33; TD=${WORK:-$(mktemp -d)}; mkdir -p "$TD"
gcc -O3 -march=native -ffast-math ${MOON_CFLAGS:-} nstar.c -o "$TD/nstar" -fopenmp -lm
SP=../scenes/space
raw(){ ffmpeg -loglevel error -y -i "$SP/$1" -vf "scale=$2" -f rawvideo -pix_fmt "$3" "$TD/$4"; }
raw earth_day.jpg 4096:2048 rgb24 earth_day.rgb; raw earth_night.jpg 2048:1024 rgb24 earth_night.rgb
raw earth_clouds.jpg 4096:2048 gray earth_clouds.g; raw earth_water.png 2048:1024 gray earth_spec.g
python3 nstar_audio.py "$TD/a.wav" $SECS "$SEED"
B=/usr/share/fonts/opentype/inter/Inter-ExtraBold.otf
[ -f "$B" ] || B=/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf
# caption list: start|end|line1|line2   (no ' or % or , ; ':' is escaped below)
CAPS=$(cat <<'EOF'
0.00|3.00|What if two neutron stars|collided as close as the Sun?
3.00|5.90|Each one outweighs the Sun|but is only as wide as a city
5.90|8.80|A sugar cube of this stuff|weighs about a billion tons
8.80|11.50|They circle hundreds of times a second|and shake space itself
12.10|15.00|The flash arrives first|and the oceans start to boil
15.00|18.40|The crash forges gold and platinum|about 10 times the mass of Earth
18.40|21.80|It glows 100 million times|brighter than the Sun
21.80|25.70|The ground melts - and the real blast|has not even arrived yet
26.60|29.60|Debris hits at 60000 km per second|a fifth of the speed of light
29.60|33.00|About 100x the energy it takes|to tear a planet apart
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
# counter 1: real chirp. tau = 100*(1-t/11.5)^2.2 s; orbits/s = 12*(100/tau)^(3/8); separation = 400*(tau/100)^(1/4) km
U="max(0.0065\,1-t/11.5)"
F+="drawtext=fontfile=$B:text='IMPACT IN %{eif\:ceil(100*pow($U\,2.2)-0.01)\:d} s':fontsize=44:fontcolor=white@0.92:borderw=3:bordercolor=black@0.7:x=(w-tw)/2:y=395:enable='lt(t,11.5)',"
F+="drawtext=fontfile=$B:text='%{eif\:12*pow($U\,-0.825)\:d} orbits per second - %{eif\:400*pow($U\,0.55)\:d} km apart':fontsize=32:fontcolor=white@0.75:borderw=3:bordercolor=black@0.7:x=(w-tw)/2:y=452:enable='lt(t,11.5)',"
# counter 2: debris at 0.2 c needs about 33 min more than the light
V="clip((26-t)/13.9\,0\,1)"
F+="drawtext=fontfile=$B:text='BLAST ARRIVES IN %{eif\:ceil(33*$V)\:d} min':fontsize=44:fontcolor=white@0.92:borderw=3:bordercolor=black@0.7:x=(w-tw)/2:y=395:enable='between(t,12.1,26)',"
F+="drawtext=fontfile=$B:text='%{eif\:120*$V\:d} million km away':fontsize=32:fontcolor=white@0.75:borderw=3:bordercolor=black@0.7:x=(w-tw)/2:y=452:enable='between(t,12.1,26)',"
F+="drawtext=fontfile=$B:text='Not to scale - slowed down':fontsize=24:fontcolor=white@0.55:borderw=2:bordercolor=black@0.5:x=(w-tw)/2:y=505[v]"
printf '%s' "$F" > "$TD/filter.txt"
N=$((SECS*30)); C=60; ST=$(printf '%s' "${MOON_CFLAGS:-}" | sed -n 's/.*-DSTEP=\([0-9]*\).*/\1/p'); : > "$TD/list.txt"
for ((k=0;k*C<N;k++)); do echo "file 'p$k.mp4'" >> "$TD/list.txt"; [ -f "$TD/p$k.mp4" ] && continue
  (cd "$TD" && ./nstar $((k*C)) $(((k+1)*C)) | ffmpeg -loglevel error -y -f rawvideo -pix_fmt rgb24 -s 1080x1920 -r ${RATE:-30} -i - -c:v libx264 -preset ultrafast -crf 10 -pix_fmt yuv420p t.mp4 && mv t.mp4 p$k.mp4); done
ffmpeg -loglevel error -y -f concat -i "$TD/list.txt" -i "$TD/a.wav" \
  -filter_complex_script "$TD/filter.txt" -map "[v]" -map 1:a -af "loudnorm=I=-15:TP=-3:LRA=9,aresample=176400,alimiter=limit=0.60:level=false,volume=-1.2dB" -ar 44100 -c:v libx264 -preset veryfast -crf 18 -pix_fmt yuv420p -g 60 \
  -c:a aac -b:a 160k -shortest -movflags +faststart "$OUT.tmp.mp4"
mv "$OUT.tmp.mp4" "$OUT"; [ -n "${WORK:-}" ] || rm -rf "$TD"; ls -la "$OUT"
