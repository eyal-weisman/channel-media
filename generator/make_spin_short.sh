#!/usr/bin/env bash
# "Earth stops spinning" Short: VOICE=<folder with sp0..7.wav> make_spin_short.sh <out.mp4>. Picture: one clip by Eyal (scenes/spin_clip/spin_v3.mp4), 24 fps.
set -euo pipefail
cd "$(dirname "$0")"; OUT=$(realpath -m "$1"); TD=$(mktemp -d)
python3 spin_audio.py "$TD/a.wav" "$VOICE"; python3 spin_comp.py ../scenes/spin_clip/spin_v3.mp4 "$TD/c.mp4"
python3 spin_text.py | ffmpeg -v error -y -i "$TD/c.mp4" -f rawvideo -pix_fmt rgba -s 1080x420 -r 24 -i - -i "$TD/a.wav" -filter_complex "[0:v][1:v]overlay=0:150[v]" -map "[v]" -map 2:a -af "loudnorm=I=-15:TP=-2" -ar 44100 -r 24 -c:v libx264 -preset veryfast -crf 18 -pix_fmt yuv420p -g 48 -c:a aac -b:a 160k -t 31.4 -movflags +faststart "$OUT"
rm -rf "$TD"; ls -la "$OUT"
