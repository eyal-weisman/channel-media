#!/usr/bin/env bash
# Build a vertical Short: make_short.sh <scene: rain|window|snow> <out.mp4> "<line1>" "<line2>" [secs=15] [seed=1] [thunder_hook=1]
set -euo pipefail
cd "$(dirname "$0")"
SCENE=$1; OUT=$2; L1=$3; L2=$4; SECS=${5:-15}; SEED=${6:-1}; HOOK=${7:-1}
SRC=$SCENE.c; [ -f "$SRC" ] || { echo "unknown scene $SCENE"; exit 1; }
gcc -O3 -march=native -ffast-math -DW=1080 -DH=1920 -DSECS=$SECS "$SRC" -o /tmp/scene_$SCENE -lm
case $SCENE in snow) DPS=0;; window) DPS=160;; *) DPS=60;; esac
python3 audio_v2.py /tmp/a.wav "$SECS" "" "$DPS" "$SEED" >/dev/null
if [ "$HOOK" = 1 ] && [ "$SCENE" != snow ]; then python3 thunder_add.py /tmp/a.wav /tmp/a2.wav 0.05; FL="eq=brightness=0.45:contrast=0.7:enable='lt(t,0.13)',eq=brightness=0.22:enable='between(t,0.26,0.42)',"; else cp /tmp/a.wav /tmp/a2.wav; FL=""; fi
[ "$SCENE" = snow ] && { ffmpeg -loglevel error -y -i /tmp/a2.wav -af "lowpass=f=600,lowpass=f=600,tremolo=f=0.15:d=0.5,volume=2.2" /tmp/a3.wav; mv /tmp/a3.wav /tmp/a2.wav; }
B=/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf
# shrink font so each line fits within 960 px (keeps default size when it already fits)
fit(){ python3 -c "import sys;from PIL import ImageFont as F;t,s=sys.argv[1],int(sys.argv[2]);w=F.truetype('$B',s).getlength(t);print(min(s,int(s*960/w)) if w else s)" "$1" "$2"; }
FS1=$(fit "$L1" 78); FS2=$(fit "$L2" 54)
esc(){ printf '%s' "$1" | sed "s/'/’/g; s/:/\\\\:/g"; }
/tmp/scene_$SCENE | ffmpeg -loglevel error -y -f rawvideo -pix_fmt rgb24 -s 1080x1920 -r 30 -i - -i /tmp/a2.wav \
 -vf "${FL}eq=contrast=1.12:saturation=1.2,drawtext=fontfile=$B:text='$(esc "$L1")':fontsize=$FS1:fontcolor=white:borderw=4:bordercolor=black@0.6:x=(w-tw)/2:y=300,drawtext=fontfile=$B:text='$(esc "$L2")':fontsize=$FS2:fontcolor=white:borderw=3:bordercolor=black@0.6:x=(w-tw)/2:y=400" \
 -c:v libx264 -preset veryfast -crf 23 -pix_fmt yuv420p -g 60 -c:a aac -b:a 160k -shortest -movflags +faststart "$OUT.tmp.mp4"
mv "$OUT.tmp.mp4" "$OUT"; ls -la "$OUT"
