#!/usr/bin/env bash
# "What if the Moon fell to Earth?" Short: make_moon_short.sh <out.mp4> [seed=1]
# Animation: moon.c (36 s). Sound: moon_audio.py. Captions + live distance counter via ffmpeg drawtext.
set -euo pipefail
cd "$(dirname "$0")"
OUT=$1; SEED=${2:-1}; SECS=36; TD=$(mktemp -d)
gcc -O3 -march=native -ffast-math -DSECS=$SECS ${MOON_CFLAGS:-} moon.c -o "$TD/moon" -lm
SP=../scenes/space
raw(){ ffmpeg -loglevel error -y -i "$SP/$1" -vf "scale=$2" -f rawvideo -pix_fmt "$3" "$TD/$4"; }
raw earth_day.jpg 4096:2048 rgb24 earth_day.rgb; raw earth_night.jpg 2048:1024 rgb24 earth_night.rgb
raw earth_clouds.jpg 4096:2048 gray earth_clouds.g; raw earth_water.png 2048:1024 gray earth_spec.g
raw moon.jpg 4096:2048 rgb24 moon.rgb; raw moon_bump.jpg 2048:1024 gray moon_bump.g
python3 moon_audio.py "$TD/a.wav" $SECS "$SEED"
B=/usr/share/fonts/opentype/inter/Inter-ExtraBold.otf
[ -f "$B" ] || B=/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf
# caption list: start|end|line1|line2   (no ' or % ; ':' is escaped below)
CAPS=$(cat <<'EOF'
0|3.6|What if the Moon fell to Earth?|Science has a scary answer
3.6|8.6|At half the distance...|tides would be 8x stronger
8.6|13.6|Oceans pile up into huge bulges|coastal cities go under
13.6|18|But it would never hit us whole|Earth would tear it apart first
18|23|Around 18,000 km - the Roche limit|the Moon shatters
23|28.5|Its pieces form a ring|just like Saturn
28.5|33|Then the pieces start falling|a meteor storm like no other
33|36|Relax - the real Moon is drifting away|about 3.8 cm every year
EOF
)
F="[0:v]"
i=0
while IFS='|' read -r a b l1 l2; do
  e1=${l1//:/\\:}; e2=${l2//:/\\:}
  fs1=$(python3 -c "import sys;from PIL import ImageFont as F;w=F.truetype('$B',76).getlength(sys.argv[1]);print(min(76,int(76*930/w)))" "$l1")
  fs2=$(python3 -c "import sys;from PIL import ImageFont as F;w=F.truetype('$B',54).getlength(sys.argv[1]);print(min(54,int(54*930/w)))" "$l2")
  al="if(lt(t,$a+0.25),(t-$a)/0.25,if(gt(t,$b-0.2),($b-t)/0.2,1))"
  F+="drawtext=fontfile=$B:text='$e1':fontsize=$fs1:fontcolor=white:borderw=5:bordercolor=black@0.7:x=(w-tw)/2:y=190:alpha='$al':enable='between(t,$a,$b)',"
  F+="drawtext=fontfile=$B:text='$e2':fontsize=$fs2:fontcolor=0xFFD27A:borderw=4:bordercolor=black@0.7:x=(w-tw)/2:y=285:alpha='$al':enable='between(t,$a,$b)',"
  i=$((i+1))
done <<< "$CAPS"
F+="drawtext=fontfile=$B:text='DISTANCE  %{eif\:max(18000\,384400*pow(0.046826\,clip((t-2)/16\,0\,1)))\:d} km':fontsize=36:fontcolor=white@0.8:borderw=3:bordercolor=black@0.7:x=(w-tw)/2:y=1600:enable='lt(t,18.6)',"
F+="drawtext=fontfile=$B:text='Not to scale':fontsize=24:fontcolor=white@0.45:x=(w-tw)/2:y=1665[v]"
printf '%s' "$F" > "$TD/filter.txt"
# render in parallel chunks (lossless-ish intermediates), then one pass for captions + sound
NP=$(nproc); STEP_=$(printf '%s' "${MOON_CFLAGS:-}" | sed -n 's/.*-DSTEP=\([0-9]*\).*/\1/p'); [ -n "$STEP_" ] && NP=1
N=$((SECS*30)); C=$(( (N+NP-1)/NP )); PIDS=()
for ((k=0;k<NP;k++)); do
  (cd "$TD" && ./moon $((k*C)) $(((k+1)*C)) | ffmpeg -loglevel error -y -f rawvideo -pix_fmt rgb24 -s 1080x1920 -r ${RATE:-30} -i - -c:v libx264 -preset ultrafast -crf 10 -pix_fmt yuv420p p$k.mp4) & PIDS+=($!)
  echo "file 'p$k.mp4'" >> "$TD/list.txt"
done
for p in "${PIDS[@]}"; do wait "$p"; done
ffmpeg -loglevel error -y -f concat -i "$TD/list.txt" -i "$TD/a.wav" \
  -filter_complex_script "$TD/filter.txt" -map "[v]" -map 1:a -af "loudnorm=I=-15:TP=-1.5" -ar 44100 -c:v libx264 -preset veryfast -crf 20 -pix_fmt yuv420p -g 60 \
  -c:a aac -b:a 160k -shortest -movflags +faststart "$OUT.tmp.mp4"
mv "$OUT.tmp.mp4" "$OUT"; rm -rf "$TD"; ls -la "$OUT"
