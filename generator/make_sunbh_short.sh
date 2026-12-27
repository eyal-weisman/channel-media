#!/usr/bin/env bash
# "What if the Sun became a black hole?" Short: make_sunbh_short.sh <out.mp4> [seed=1]
# Animation: sunbh.c (37 s, text only, no narration). Sound: sunbh_audio.py. Captions + live counters via ffmpeg drawtext.
# Fast preview: MOON_CFLAGS=-DSTEP=15 RATE=2 bash make_sunbh_short.sh preview.mp4
set -euo pipefail
OUT=$(realpath -m "$1"); cd "$(dirname "$0")"; SEED=${2:-1}; SECS=37; TD=$(mktemp -d)
gcc -O3 -march=native -ffast-math ${MOON_CFLAGS:-} sunbh.c -o "$TD/sunbh" -fopenmp -lm
SP=../scenes/space
raw(){ ffmpeg -loglevel error -y -i "$SP/$1" -vf "scale=$2" -f rawvideo -pix_fmt "$3" "$TD/$4"; }
raw earth_day.jpg 4096:2048 rgb24 earth_day.rgb; raw earth_night.jpg 2048:1024 rgb24 earth_night.rgb
raw earth_clouds.jpg 4096:2048 gray earth_clouds.g; raw earth_water.png 2048:1024 gray earth_spec.g
python3 sunbh_audio.py "$TD/a.wav" $SECS "$SEED"
B=/usr/share/fonts/opentype/inter/Inter-ExtraBold.otf
[ -f "$B" ] || B=/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf
# caption list: start|end|line1|line2   (no ' or % or , ; ':' is escaped below)
CAPS=$(cat <<'EOF'
0.00|2.25|If the Sun became a black hole|Earth would NOT fall in
3.00|5.90|8 minutes 20 seconds earlier...|the Sun is crushed into a black hole
5.90|8.90|Same mass - only about 6 km wide|so its pull on Earth stays the same
8.90|12.20|But its last light is still on the way|150 million km to cross
12.20|15.80|On Earth the sky still looks normal|nobody can see what happened yet
15.80|19.60|Even a change in gravity|travels at the speed of light
19.60|22.90|8 min 20 s - the last sunlight passes|the day side goes dark in 1/50 of a second
22.90|26.30|Now only city lights shine|and Earth keeps orbiting as before
26.30|29.70|Within a week - below freezing|the oceans start to ice over
29.70|33.30|The deepest oceans would need|about 1000 years to freeze solid
33.30|37.00|After a year - about -73°C|and Earth has not moved off its path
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
# counter 1: the last sunlight on its way (story 3.0 -> 16.8 = video 5.9 -> 19.7)
S="500*(1-pow(1-clip((t-5.9)/13.8\,0\,1)\,2))"
F+="drawtext=fontfile=$B:text='LAST SUNLIGHT %{eif\:trunc($S/60)\:d}\:%{eif\:mod(trunc($S)\,60)\:d\:2}':fontsize=44:fontcolor=white@0.92:borderw=3:bordercolor=black@0.7:x=(w-tw)/2:y=395:enable='between(t,5.9,20.4)',"
F+="drawtext=fontfile=$B:text='%{eif\:trunc(149.6*(1-$S/500)+0.5)\:d} million km to Earth':fontsize=32:fontcolor=white@0.7:borderw=3:bordercolor=black@0.7:x=(w-tw)/2:y=452:enable='between(t,5.9,20.4)',"
# counter 2: days in the dark and average surface temperature (freeze: story 23.6 -> 33.2 = video 26.5 -> 36.1)
DY="clip(pow(365\,(t-26.5)/9.6)-1\,0\,365)"; L="log($DY+1)"
TT="if(lt($L\,2.079)\,15-18*$L/2.079\,-3-70*($L-2.079)/3.824)"
F+="drawtext=fontfile=$B:text='DAY %{eif\:trunc($DY)\:d} IN THE DARK':fontsize=44:fontcolor=white@0.92:borderw=3:bordercolor=black@0.7:x=(w-tw)/2:y=395:enable='between(t,23.0,37)',"
F+="drawtext=fontfile=$B:text='average surface %{eif\:round($TT)\:d}°C':fontsize=32:fontcolor=white@0.7:borderw=3:bordercolor=black@0.7:x=(w-tw)/2:y=452:enable='between(t,23.0,37)',"
F+="drawtext=fontfile=$B:text='Not to scale':fontsize=24:fontcolor=white@0.55:borderw=2:bordercolor=black@0.5:x=(w-tw)/2:y=505[v]"
printf '%s' "$F" > "$TD/filter.txt"
N=$((SECS*30)); NP=${NP:-2}; C=$(( (N+NP-1)/NP )); PIDS=()
for ((k=0;k<NP;k++)); do
  (cd "$TD" && OMP_NUM_THREADS=$(( $(nproc) / NP > 0 ? $(nproc) / NP : 1 )) ./sunbh $((k*C)) $(((k+1)*C)) | ffmpeg -loglevel error -y -f rawvideo -pix_fmt rgb24 -s 1080x1920 -r ${RATE:-30} -i - -c:v libx264 -preset ultrafast -crf 10 -pix_fmt yuv420p p$k.mp4) & PIDS+=($!)
  echo "file 'p$k.mp4'" >> "$TD/list.txt"
done
for p in "${PIDS[@]}"; do wait "$p"; done
ffmpeg -loglevel error -y -f concat -i "$TD/list.txt" -i "$TD/a.wav" \
  -filter_complex_script "$TD/filter.txt" -map "[v]" -map 1:a -af "loudnorm=I=-15:TP=-2:LRA=7,alimiter=limit=0.79:level=false,volume=-1.6dB" -ar 44100 -c:v libx264 -preset veryfast -crf 20 -pix_fmt yuv420p -g 60 \
  -c:a aac -b:a 160k -shortest -movflags +faststart "$OUT.tmp.mp4"
mv "$OUT.tmp.mp4" "$OUT"; rm -rf "$TD"; ls -la "$OUT"
