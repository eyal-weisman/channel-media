#!/usr/bin/env bash
# "What if a black hole swallowed Earth?" Short: make_bh_short.sh <out.mp4> [seed=1]
# Animation: moon.c (36 s). Sound: bh_audio.py. Captions + live distance counter via ffmpeg drawtext.
set -euo pipefail
cd "$(dirname "$0")"
OUT=$1; SEED=${2:-1}; SECS=42; TD=$(mktemp -d)
gcc -O3 -march=native -ffast-math -DSECS=$SECS ${MOON_CFLAGS:-} bh.c -o "$TD/moon" -fopenmp -lm
SP=../scenes/space
raw(){ ffmpeg -loglevel error -y -i "$SP/$1" -vf "scale=$2" -f rawvideo -pix_fmt "$3" "$TD/$4"; }
raw earth_day.jpg 4096:2048 rgb24 earth_day.rgb; raw earth_night.jpg 2048:1024 rgb24 earth_night.rgb
raw earth_clouds.jpg 4096:2048 gray earth_clouds.g; raw earth_water.png 2048:1024 gray earth_spec.g
raw moon.jpg 4096:2048 rgb24 moon.rgb; raw moon_bump.jpg 2048:1024 gray moon_bump.g
python3 bh_audio.py "$TD/a.wav" "${VOICE:?folder with bh0..7.wav from bh_lines.py}"
B=/usr/share/fonts/opentype/inter/Inter-ExtraBold.otf
[ -f "$B" ] || B=/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf
# caption list: start|end|line1|line2   (no ' or % ; ':' is escaped below)
CAPS=$(cat <<'EOF'
0.00|3.20|A 60 km black hole|could shred the entire Earth
3.75|10.60|3.5 hours earlier|10x the mass of the Sun, 60 km wide
10.90|15.50|Tides over 50,000x|stronger than the Moon makes
15.70|19.80|Seas surge over the land|the crust cracks
20.00|25.50|The last 9 minutes|Earth can no longer hold together
25.70|29.20|Stretched into a stream|of glowing rock
29.40|34.70|Millions of degrees|and then it is gone
35.30|41.20|Relax - the closest known one|is about 1,600 light-years away
EOF
)
F="[0:v]"
i=0
while IFS='|' read -r a b l1 l2; do
  e1=${l1//:/\\:}; e2=${l2//:/\\:}
  fs1=$(python3 -c "import sys;from PIL import ImageFont as F;w=F.truetype('$B',76).getlength(sys.argv[1]);print(min(76,int(76*930/w)))" "$l1")
  fs2=$(python3 -c "import sys;from PIL import ImageFont as F;w=F.truetype('$B',54).getlength(sys.argv[1]);print(min(54,int(54*930/w)))" "$l2")
  al="if(lt(t,$a+0.25)*gt($a,0.01),(t-$a)/0.25,if(gt(t,$b-0.2),($b-t)/0.2,1))"
  F+="drawtext=fontfile=$B:text='$e1':fontsize=$fs1:fontcolor=white:borderw=5:bordercolor=black@0.7:x=(w-tw)/2:y=190:alpha='$al':enable='between(t,$a,$b)',"
  F+="drawtext=fontfile=$B:text='$e2':fontsize=$fs2:fontcolor=0xFFD27A:borderw=4:bordercolor=black@0.7:x=(w-tw)/2:y=285:alpha='$al':enable='between(t,$a,$b)',"
  i=$((i+1))
done <<< "$CAPS"
T="if(lt(t\,3.2)\,22.3+t\,if(lt(t\,3.7)\,25.5*pow(1-(t-3.2)/0.5\,1.6)\,t-3.7))"
D="pow(max(0\,1-$T/23.5)\,1.73)"
F+="drawtext=fontfile=$B:text='%{eif\:trunc(10*$D)\:d}.%{eif\:mod(trunc(1000*$D)\,100)\:d\:2} million km away':fontsize=44:fontcolor=white@0.92:borderw=3:bordercolor=black@0.7:x=(w-tw)/2:y=395:enable='lt(t,0.9)+between(t,3.2,26.6)',"
F+="drawtext=fontfile=$B:text='%{eif\:max(1\,215.7*pow($D\,1.5))\:d} min left':fontsize=32:fontcolor=white@0.7:borderw=3:bordercolor=black@0.7:x=(w-tw)/2:y=452:enable='lt(t,0.9)+between(t,3.2,26.6)',"
F+="drawtext=fontfile=$B:text='Not to scale':fontsize=24:fontcolor=white@0.55:borderw=2:bordercolor=black@0.5:x=(w-tw)/2:y=505[v]"
printf '%s' "$F" > "$TD/filter.txt"
# render in parallel chunks (lossless-ish intermediates), then one pass for captions + sound
NP=1; STEP_=$(printf '%s' "${MOON_CFLAGS:-}" | sed -n 's/.*-DSTEP=\([0-9]*\).*/\1/p'); [ -n "$STEP_" ] && NP=1
N=1239; C=$(( (N+NP-1)/NP )); PIDS=()
for ((k=0;k<NP;k++)); do
  (cd "$TD" && ./moon $((k*C)) $(((k+1)*C)) | ffmpeg -loglevel error -y -f rawvideo -pix_fmt rgb24 -s 1080x1920 -r ${RATE:-30} -i - -c:v libx264 -preset ultrafast -crf 10 -pix_fmt yuv420p p$k.mp4) & PIDS+=($!)
  echo "file 'p$k.mp4'" >> "$TD/list.txt"
done
for p in "${PIDS[@]}"; do wait "$p"; done
ffmpeg -loglevel error -y -f concat -i "$TD/list.txt" -i "$TD/a.wav" \
  -filter_complex_script "$TD/filter.txt" -map "[v]" -map 1:a -af "loudnorm=I=-15:TP=-1.5" -ar 44100 -c:v libx264 -preset veryfast -crf 20 -pix_fmt yuv420p -g 60 \
  -c:a aac -b:a 160k -shortest -movflags +faststart "$OUT.tmp.mp4"
mv "$OUT.tmp.mp4" "$OUT"; rm -rf "$TD"; ls -la "$OUT"
