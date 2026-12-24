#!/usr/bin/env bash
# Zoom Short, largest structure to quark: VOICE=<folder with zo0..10.wav> make_zoom_short.sh <out.mp4>   (about 45 min on 2 cores)
# RAW=raw.mp4 LV=lv.txt reuses a finished picture. Picture: zoom_web.py + zoom.c. Captions + size counter: zoom_text.py. Sound: zoom_audio.py.
set -euo pipefail
cd "$(dirname "$0")"; HERE=$PWD; OUT=$(realpath -m "$1"); TD=$(mktemp -d); SP=$HERE/../scenes/space
if [ -n "${RAW:-}" ]; then cp "$RAW" "$TD/raw.mp4"; cp "$LV" "$TD/lv.txt"; else
  gcc -O3 -march=native -ffast-math zoom.c -o "$TD/zoom" -fopenmp -lm; python3 zoom_web.py "$TD/web.bin"
  ffmpeg -v error -y -i "$SP/earth_day.jpg" -vf scale=4096:2048 -f rawvideo -pix_fmt rgb24 "$TD/earth_day.rgb"; ffmpeg -v error -y -i "$SP/earth_clouds.jpg" -vf scale=4096:2048 -f rawvideo -pix_fmt gray "$TD/earth_clouds.g"
  (cd "$TD" && ./zoom 0 1386 1 lv.txt | ffmpeg -v error -y -f rawvideo -pix_fmt rgb24 -s 1080x1920 -r 30 -i - -c:v libx264 -preset ultrafast -crf 11 -pix_fmt yuv420p raw.mp4); fi
VD=$(realpath "$VOICE"); python3 zoom_audio.py "$TD/a.wav" "$VD" "$TD/lv.txt"
python3 zoom_text.py "$TD/lv.txt" | ffmpeg -v error -y -i "$TD/raw.mp4" -f rawvideo -pix_fmt rgba -s 1080x420 -r 30 -i - -i "$TD/a.wav" -filter_complex "[0:v][1:v]overlay=0:150:shortest=1[v]" -map "[v]" -map 2:a -af "loudnorm=I=-15:TP=-2.5" -ar 44100 -c:v libx264 -preset veryfast -crf 22 -pix_fmt yuv420p -g 60 -c:a aac -b:a 160k -t 46.2 -movflags +faststart "$OUT"
rm -rf "$TD"; ls -la "$OUT"
