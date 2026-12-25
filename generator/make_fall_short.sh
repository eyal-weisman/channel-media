#!/usr/bin/env bash
# "Fall into a black hole" Short: VOICE=<folder with fa0..6.wav> make_fall_short.sh <out.mp4>. Picture: two Muse clips (Eyal) joined in fall_comp.py, 24 fps.
set -euo pipefail
cd "$(dirname "$0")"; OUT=$(realpath -m "$1"); TD=$(mktemp -d)
python3 fall_audio.py "$TD/a.wav" "$VOICE"; python3 fall_comp.py ../scenes/fall_clip "$TD/c.mp4"
python3 fall_text.py | ffmpeg -v error -y -i "$TD/c.mp4" -f rawvideo -pix_fmt rgba -s 1080x420 -r 24 -i - -i "$TD/a.wav" -filter_complex "[0:v][1:v]overlay=0:150[v]" -map "[v]" -map 2:a -af "loudnorm=I=-15:TP=-2" -ar 44100 -r 24 -c:v libx264 -preset veryfast -crf 18 -pix_fmt yuv420p -g 48 -c:a aac -b:a 160k -t 30.7 -movflags +faststart "$OUT"
rm -rf "$TD"; ls -la "$OUT"
